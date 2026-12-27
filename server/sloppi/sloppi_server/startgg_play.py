"""Event-loop-owned readiness, pairing and per-player bracket notifications."""
from __future__ import annotations

import asyncio
import time
from typing import TYPE_CHECKING

from pydantic import BaseModel, ConfigDict, Field, ValidationError

from .startgg import StartGG, StartGGError
from .startgg_sets import get_set, needs_to, overdue, player_sets

if TYPE_CHECKING:
    from .app import MatchHub


class Ready(BaseModel):
    model_config = ConfigDict(strict=True)
    set_id: str = Field(min_length=1)
    game_number: int = Field(ge=1)
    fkind: int = Field(ge=0, le=255)
    costume: int = Field(ge=0, le=255)
    tap_jump_disabled: int = Field(default=0, ge=0, le=1)
    stage_kind: int | None = None
    friendly: bool = False

    def pick(self):
        return self.fkind, self.costume, self.tap_jump_disabled


class SetPlay:
    def __init__(self, hub: MatchHub, api: StartGG):
        self.hub = hub
        self.api = api
        self.conn = api.conn
        # Entering the pick screen must never imply consent to start a game.
        self.joined: dict[str, str] = {}
        self.waiting: dict[str, Ready] = {}

    def busy(self, uid: str) -> bool:
        return uid in self.waiting or any(b.row["active"] for b in player_sets(self.conn, uid))

    def my_sets(self, uid: str) -> list[dict]:
        sets = []
        # An opponent who is already ready must still be callable for this player.
        waiting = self.waiting.get(uid)
        for bracket in player_sets(self.conn, uid):
            slot = bracket.players.index(uid)
            sets.append(dict(
                set_id=bracket.set_id, event_name=bracket.row["event_name"], round_text=bracket.row["round_text"],
                opponent_tag=bracket.tags[1-slot], opponent_online=bracket.players[1-slot] in self.hub.online,
                best_of=bracket.rules["best_of"], score=bracket.score(slot),
                status="waiting" if waiting and bracket.set_id == waiting.set_id else bracket.status,
            ))
        return sets

    async def message(self, uid: str, msg: dict) -> dict | None:
        sid = msg.get("set_id")
        bracket = get_set(self.conn, sid) if isinstance(sid, str) else None
        if not bracket or uid not in bracket.players:
            return {"type": "error", "message": "Not a participant in this set."}
        slot = bracket.players.index(uid)
        opponent = bracket.players[1-slot]
        peer = self.hub.online.get(opponent)
        if msg["type"] == "set_mode":
            if not isinstance(msg.get("friendly"), bool):
                return {"type": "error", "message": "Invalid set_mode fields."}
            if peer:
                await self.hub.send(peer, dict(type="set_opponent_mode", set_id=sid, friendly=msg["friendly"]))
            return None
        if msg["type"] == "set_cancel":
            if uid in self.waiting and self.waiting[uid].set_id == sid:
                del self.waiting[uid]
            if msg.get("ready_only") is not True and self.joined.get(uid) == sid:
                del self.joined[uid]
            if bracket.row["active"]:
                await self.hub.send(self.hub.online[uid], dict(type="set_cancelled", set_id=sid))
                await self.fail(sid, "Player cancelled during a game")
                return None
            return {"type": "set_cancelled", "set_id": sid}
        if bracket.status not in ("callable", "in_progress") or bracket.row["active"]:
            return {"type": "error", "message": "Set is not ready for that game."}
        if any(b.row["active"] for b in player_sets(self.conn, uid)):
            return {"type": "error", "message": "Already playing a set."}

        me = self.hub.online[uid]
        if msg["type"] == "set_join":
            self.hub.leave_queues(uid)
            self.waiting.pop(uid, None)
            self.joined[uid] = sid
            if not peer or self.joined.get(opponent) != sid:
                return {"type": "set_waiting", "set_id": sid, "opponent_tag": bracket.tags[1-slot]}
            for client, pos in ((me, slot), (peer, 1-slot)):
                await self.hub.send(client, dict(type="set_joined", set=bracket.pairing(pos),
                                                 opponent_tag=bracket.tags[1-pos]))
            return None

        try:
            ready = Ready.model_validate(msg)
        except ValidationError:
            return {"type": "error", "message": "Invalid set_ready fields."}
        if ready.game_number != bracket.game:
            return {"type": "error", "message": "Set is not ready for that game."}
        stages = bracket.rules["stage_kinds"]
        if not ready.friendly:
            if slot == bracket.picker:
                if ready.stage_kind not in stages:
                    return {"type": "error", "message": "Pick a stage from the event list."}
            elif ready.stage_kind is not None:
                return {"type": "error", "message": "Only the previous loser may select a stage."}

        if self.hub.outdated(me.build_id):
            waiting = self.waiting.get(opponent)
            if peer and waiting and waiting.set_id == sid:
                del self.waiting[opponent]  # the message ends their wait
                await self.hub.send(peer, dict(type="error",
                                               message=self.hub.mismatch_message(peer.build_id, me.build_id)))
            return {"type": "error", "message": self.hub.outdated_message()}
        if peer and self.hub.outdated(peer.build_id):
            # The opponent is refused above and so never waits: without this the player here would not learn why.
            return {"type": "error", "message": self.hub.mismatch_message(me.build_id, peer.build_id)}

        other = self.waiting.get(opponent)
        self.hub.leave_queues(uid)
        if not peer or not other or other.set_id != sid or other.game_number != ready.game_number:
            self.waiting[uid] = ready
            return {"type": "set_waiting", "set_id": sid, "opponent_tag": bracket.tags[1-slot]}
        if ready.friendly != other.friendly:
            self.waiting[uid] = ready
            for client, pick in ((me, other), (peer, ready)):
                await self.hub.send(client, dict(type="set_mode_mismatch", set_id=sid,
                                                 opponent_friendly=pick.friendly))
            return None
        if not self.hub.can_meet(peer, me):
            if peer.build_id == me.build_id:  # kept apart: the message ends the opponent's wait too
                del self.waiting[opponent]
            return await self.hub.build_mismatch(me, peer)

        self.waiting.pop(uid, None)
        del self.waiting[opponent]
        picks = (ready, other) if slot == 0 else (other, ready)
        if ready.friendly:
            stage = picks[0].stage_kind if picks[0].stage_kind in stages else stages[0]
            self.joined[uid] = self.joined[opponent] = sid
        else:
            stage = stages[0] if bracket.picker is None else picks[bracket.picker].stage_kind
        await self.hub._pair(*bracket.players, "direct", me.build_id, picks[0].pick(), picks[1].pick(),
                             preferred_stage=stage, bracket=None if ready.friendly else bracket,
                             friendly=ready.friendly)
        return None

    async def notify(self, sid: str):
        bracket = get_set(self.conn, sid)
        if not bracket:
            return
        for slot, uid in enumerate(bracket.players):
            peer = self.hub.online.get(uid)
            if peer:
                await self.hub.send(peer, bracket.update(slot, banner=self.joined.get(uid) == sid))
            if bracket.status in ("complete", "needs_to") and self.joined.get(uid) == sid:
                del self.joined[uid]

    async def finished(self, sid: str):
        bracket = get_set(self.conn, sid)
        if bracket and bracket.status == "complete" and not bracket.row["reported"]:
            await self.api.report(bracket)
        await self.notify(sid)

    async def fail(self, sid: str, reason: str):
        with self.conn:
            needs_to(self.conn, sid, reason)
        await self.changed([sid])

    async def changed(self, ids: list[str]):
        for sid in ids:
            cancelled = {uid for uid, pick in self.waiting.items() if pick.set_id == sid}
            for uid in cancelled:
                del self.waiting[uid]
            bracket = get_set(self.conn, sid)
            if not bracket or bracket.status != "needs_to":
                for uid, selected in list(self.joined.items()):
                    if selected == sid:
                        del self.joined[uid]
                        cancelled.add(uid)
            for uid in cancelled:
                peer = self.hub.online.get(uid)
                if peer:
                    await self.hub.send(peer, dict(type="set_cancelled", set_id=sid))
            if bracket and bracket.status == "needs_to":
                await self.notify(sid)

    async def remove_event(self, event_id: str):
        rows = self.conn.execute("SELECT set_id,status FROM startgg_sets WHERE event_id=?", (event_id,)).fetchall()
        with self.conn:
            for row in rows:
                if row["status"] == "in_progress":
                    needs_to(self.conn, row["set_id"], "Import removed")
            self.conn.execute("DELETE FROM startgg_events WHERE id=?", (event_id,))
        await self.changed([r["set_id"] for r in rows])

    async def unlink(self, uid: str):
        await self.disconnected(uid)
        self.api.unlink(uid)

    async def disconnected(self, uid: str):
        pick = self.waiting.pop(uid, None)
        joined = self.joined.pop(uid, None)
        for bracket in player_sets(self.conn, uid):
            waiting = pick if pick and pick.set_id == bracket.set_id else None
            # A warm-up or an open pick screen is not an interrupted bracket game.
            interrupted = bracket.status == "in_progress" and not waiting and joined != bracket.set_id
            if bracket.row["active"] or (waiting and not waiting.friendly) or interrupted:
                await self.fail(bracket.set_id, "Player disconnected")

    async def check_reports(self):
        while True:
            expired = overdue(self.conn, time.time())
            if expired:
                with self.conn:
                    for sid in expired:
                        needs_to(self.conn, sid, "Missing game reports")
                await self.changed(expired)
            await asyncio.sleep(1)

    async def sync(self, uid: str, event_id: str) -> dict:
        summary, changed = await self.api.sync(uid, event_id=event_id)
        await self.changed(changed)
        return summary

    async def poll(self):
        while True:
            await asyncio.sleep(self.api.cfg.startgg_sync_seconds)
            imports = self.conn.execute("SELECT id,importer_id FROM startgg_events").fetchall()
            for event in imports:
                try:
                    await self.sync(event["importer_id"], event["id"])
                except StartGGError as exc:
                    # sync stores the sanitized failure for the organizer.
                    if exc.status == 429:
                        break
