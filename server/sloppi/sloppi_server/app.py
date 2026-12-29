"""Sloppi FastAPI HTTP/WebSocket + asyncio UDP rendezvous/relay server."""
from __future__ import annotations

import asyncio
import json
import logging
import re
import secrets
import time
from collections import Counter, deque
from contextlib import asynccontextmanager
from dataclasses import dataclass
from typing import Annotated, Any

from fastapi import Depends, FastAPI, Header, HTTPException, Query, Request, WebSocket, WebSocketDisconnect
from pydantic import BaseModel, Field, ValidationError
from starlette.datastructures import UploadFile

from . import bracket, replays, telemetry
from .config import Settings
from . import discord_digest
from .discord_ping import QueuePing
from .spectate import SpectateHub
from .db import PAIR_TTL_SECONDS, Database, normalize_region, verify_password
from .rooms import Room, Rooms
from .startgg import StartGG
from .startgg_play import SetPlay
from .startgg_routes import install_routes
from .startgg_sets import BracketSet, needs_to
from .tournaments import TournamentManager
from .udp_rendezvous import SloppiUDPProtocol, open_udp_socket
from .web import LoginAttempts, install_web, network


MAX_FRIEND_CODE = 12  # TAG#NNN with a tag of at most 8 characters


class StartLimiter:
    """Rolling minute for /v1/device/start: per client IP and in total, so nobody can fill the pairing table."""

    def __init__(self, per_ip: int = 10, total: int = 300):
        self.per_ip, self.total = per_ip, total
        self.recent: deque[tuple[float, str]] = deque()
        self.by_ip: Counter[str] = Counter()

    def allow(self, ip: str) -> bool:
        now = time.monotonic()
        while self.recent and self.recent[0][0] <= now - 60:
            _, old = self.recent.popleft()
            self.by_ip[old] -= 1
            if not self.by_ip[old]:
                del self.by_ip[old]
        if len(self.recent) >= self.total or self.by_ip[ip] >= self.per_ip:
            return False
        self.recent.append((now, ip))
        self.by_ip[ip] += 1
        return True


_SECRET_IN_URL = re.compile(r"\b(token|code)=[^&\s\"]+")


class _RedactTokens(logging.Filter):
    """The game passes its access token in the WebSocket URL, and the page for signing in a game has its code in the address:
    keep both out of uvicorn's access log."""

    def filter(self, record: logging.LogRecord) -> bool:
        if record.args:
            record.args = tuple(_SECRET_IN_URL.sub(r"\1=<redacted>", a) if isinstance(a, str) else a
                                for a in record.args)
        if isinstance(record.msg, str):
            record.msg = _SECRET_IN_URL.sub(r"\1=<redacted>", record.msg)
        return True


for _name in ("uvicorn.access", "uvicorn.error"):
    logging.getLogger(_name).addFilter(_RedactTokens())

RANKED_STAGES = [6]  # Dream Land
UNRANKED_STAGES = [6, 49, 16]  # Dream Land, Battlefield, Final Destination


class RegisterReq(BaseModel):
    tag: str = Field(..., min_length=2, max_length=8)
    password: str = Field(..., min_length=8, max_length=128)
    email: str | None = Field(default=None, max_length=120)


class LoginReq(BaseModel):
    friend_code: str
    password: str


class RecoverReq(BaseModel):
    friend_code: str = Field(..., min_length=4, max_length=MAX_FRIEND_CODE)
    recovery_code: str = Field(..., min_length=12, max_length=32)
    new_password: str = Field(..., min_length=8, max_length=128)


class PairPollReq(BaseModel):
    device_code: str = Field(..., min_length=16, max_length=128)


class WatchingReq(BaseModel):
    allow_watching: bool = Field(..., strict=True)


class PrivacyReq(BaseModel):
    opt_in_replays: bool | None = Field(default=None, strict=True)
    opt_in_debug: bool | None = Field(default=None, strict=True)
    # The id that /v1/me gave with the setting, for turning it on (db.py, update_privacy).
    opt_in_replays_id: str | None = Field(default=None, strict=True, pattern="^[0-9a-f]{32}$")
    opt_in_debug_id: str | None = Field(default=None, strict=True, pattern="^[0-9a-f]{32}$")


async def privacy_req(request: Request) -> PrivacyReq:
    """The body, read strictly: with a name in it twice nobody can say which value the player meant, and json would take the last one."""
    def once(pairs: list[tuple[str, Any]]) -> dict[str, Any]:
        if len({name for name, _ in pairs}) != len(pairs):
            raise ValueError("The same name twice.")
        return dict(pairs)

    try:
        return PrivacyReq.model_validate(json.loads(await request.body(), object_pairs_hook=once))
    except ValidationError as exc:
        raise HTTPException(status_code=422, detail=[e["msg"] for e in exc.errors()]) from exc
    except (ValueError, RecursionError) as exc:
        raise HTTPException(status_code=422, detail="Not a clear request.") from exc


class ResultReq(BaseModel):
    netcode: Any = None  # Validate separately, after committing the result.
    winner_slot: int = Field(..., ge=-1, le=3)
    stocks: list[int] | None = Field(default=None, min_length=2, max_length=4)
    end_reason: str = Field(..., pattern="^(stocks|time|disconnect|desync)$")
    final_tick: int = Field(..., ge=0)
    final_full_hash: str = Field(..., min_length=8, max_length=16)
    stocks_p1: int = Field(default=0, ge=0, le=99)
    stocks_p2: int = Field(default=0, ge=0, le=99)
    fkind: int | None = Field(default=None, ge=0, le=255)  # the reporter's own fighter (leaderboard "main")


class TournamentCreateReq(BaseModel):
    name: str = Field(..., min_length=2, max_length=40)
    max_players: int = Field(default=8, ge=2, le=32)


class TournamentReportReq(BaseModel):
    match_id: str
    winner_code: str


@dataclass
class OnlineClient:
    user: dict[str, Any]
    ws: WebSocket
    build_id: int  # which fight the program calculates (its play id): this decides who can play together
    exact_id: int  # which program it is
    region: str = "global"  # last region the game sent (queue join or presence request)


# Two programs with the same build id that the setting separate_exact_ids keeps apart.
KEPT_APART = "Your Sloppi64 and your opponent's can't be matched right now."
PRESENCE_MAX = 50
APART_SECONDS = 600.0  # after "no" to a slow connection, Quick Play doesn't pair the same two again
PRESENCE_ORDER = {"playing": 0, "queue": 1, "lobby": 2, "idle": 3}


@dataclass
class QueueEntry:
    user_id: str
    build_id: int
    exact_id: int
    region: str
    fkind: int
    costume: int
    tap_jump_disabled: int = 0
    stage_id: int | None = None
    lobby: bool = False  # The game can stay in a Quick Play lobby between games.


PAIRING_FAILED = "Something went wrong on the server. Please search again."


class MatchHub:
    """In-memory presence, Quick Play queues, and Friend-Code Direct pairing."""

    def __init__(self, db: Database, udp: SloppiUDPProtocol, settings: Settings, startgg: StartGG,
                 queue_ping: QueuePing | None = None) -> None:
        self.db = db
        self.queue_ping = queue_ping
        self.udp = udp
        self.settings = settings
        self.online: dict[str, OnlineClient] = {}  # user_id -> OnlineClient
        self.by_code: dict[str, str] = {}          # UPPER(friend_code) -> user_id
        self.queues: dict[str, list[QueueEntry]] = {"ranked": [], "unranked": []}
        self.direct_wait: dict[tuple[str, str], dict[str, Any]] = {}  # (from_uid, target_code_upper) -> info
        self.direct_refused: set[tuple[str, str]] = set()  # the same key, for outdated players who asked
        self.apart: dict[frozenset[str], float] = {}  # Quick Play couples who passed on a slow connection -> until
        self.sets = SetPlay(self, startgg)
        self.rooms = Rooms(self)
        self.spectate = SpectateHub(self.send_to, self._allows_watching)

    def _allows_watching(self, uid: str) -> bool:
        user = self.db.get_user_by_id(uid)
        return user is not None and user["allow_watching"]  # a deleted account can't say yes any more

    async def set_allow_watching(self, uid: str, allowed: bool) -> None:
        """The one place where the switch changes: off also ends it for those who are watching this player now."""
        self.db.set_allow_watching(uid, allowed)
        if not allowed:
            await self.spectate.drop_viewers(uid)

    async def send_to(self, uid: str, msg: dict[str, Any]) -> None:
        c = self.online.get(uid)
        if c is not None:
            await self.send(c, msg)

    def connect(self, user: dict[str, Any], ws: WebSocket, build_id: int, exact_id: int = 0) -> None:
        """A game that sends no exact id is from before there were two: its build id says both."""
        uid = user["id"]
        self.online[uid] = OnlineClient(user=user, ws=ws, build_id=build_id, exact_id=exact_id or build_id)
        self.by_code[user["friend_code"].upper()] = uid

    async def delete_account(self, uid: str) -> None:
        await self.disconnect(uid)
        for event in self.sets.api.events(uid):
            await self.sets.remove_event(event["id"])
        self.db.delete_user(uid)

    def presence(self, me_uid: str) -> dict[str, Any]:
        """Who is online and what they are doing: everyone sees everyone."""
        active = self.db.active_matches()
        queued = {q.user_id: (mode, q) for mode, queue in self.queues.items() for q in queue}
        players = []
        for uid, c in self.online.items():
            row: dict[str, Any] = {"friend_code": c.user["friend_code"], "region": c.region, "state": "idle"}
            rematch = self.spectate.playing(uid)
            if rematch is not None:
                # An online-CSS rematch: no match row of its own, but it is live and can be watched.
                m = self.spectate.live[rematch]
                others = [p for p in m.players if p != uid]
                opp = self.online.get(others[0]) if others else None
                row.update(state="playing", mode=m.setup.get("mode", ""),
                           opponent=opp.user["friend_code"] if opp else "")
                if not self.spectate.is_hidden(rematch):
                    row["match_id"] = rematch
            elif uid in active:
                m = active[uid]
                opp = self.online.get(m["opponent"])
                row.update(state="playing", mode=m["mode"],
                           opponent=opp.user["friend_code"] if opp else "")
                # A row can outlive its stream (a restart, a player gone from the lobby): then there is nothing to watch.
                if m["match_id"] in self.spectate.live and not self.spectate.is_hidden(m["match_id"]):
                    row["match_id"] = m["match_id"]
            elif uid in queued:
                mode, q = queued[uid]
                row.update(state="queue", mode=mode, region=q.region)
            elif uid in self.rooms.members:
                row.update(state="lobby", mode=self.rooms.members[uid].mode)
            if uid == me_uid:
                row["me"] = True
            players.append(row)
        players.sort(key=lambda r: (PRESENCE_ORDER[r["state"]], r["friend_code"]))
        counts = {"online": len(players), "queue": sum(r["state"] == "queue" for r in players),
                  "playing": sum(r["state"] == "playing" for r in players)}
        return {"type": "presence", "players": players[:PRESENCE_MAX], "counts": counts}

    @property
    def queued_players(self) -> int:
        return sum(map(len, self.queues.values()))

    def leave_quick_play(self, user_id: str) -> None:
        for queue in self.queues.values():
            queue[:] = [q for q in queue if q.user_id != user_id]

    def leave_queues(self, user_id: str) -> None:
        self.leave_quick_play(user_id)
        self.forget_direct(user_id)

    def forget_direct(self, user_id: str) -> None:
        """Drop what this player asked for by friend code."""
        for k in [k for k in self.direct_wait if k[0] == user_id]:
            del self.direct_wait[k]
        self.direct_refused = {k for k in self.direct_refused if k[0] != user_id}

    async def disconnect(self, user_id: str, ws: WebSocket | None = None) -> None:
        c = self.online.get(user_id)
        if not c or (ws is not None and ws is not c.ws):
            return
        del self.online[user_id]
        self.by_code.pop(c.user["friend_code"].upper(), None)
        self.leave_queues(user_id)
        self.rooms.refused_hosts.discard(user_id)
        self.spectate.leave(user_id)
        await self.spectate.disconnected(user_id)
        await self.rooms.leave(user_id)
        await self.sets.disconnected(user_id)

    def can_meet(self, a: OnlineClient | QueueEntry | Room, b: OnlineClient | QueueEntry | Room) -> bool:
        """Whether two programs may be matched. Everybody who can meet the host of a room can meet everybody else in it."""
        apart = self.settings.separate_exact_ids
        return a.build_id == b.build_id and (a.exact_id == b.exact_id or not (a.exact_id in apart or b.exact_id in apart))

    def keep_apart(self, a: str, b: str) -> None:
        now = time.monotonic()
        self.apart = {couple: until for couple, until in self.apart.items() if until > now}
        self.apart[frozenset((a, b))] = now + APART_SECONDS

    def kept_apart(self, a: str, b: str) -> bool:
        return self.apart.get(frozenset((a, b)), 0.0) > time.monotonic()

    def outdated(self, build_id: int) -> bool:
        cfg = self.settings
        return bool(cfg.download_url and cfg.current_build_ids and build_id not in cfg.current_build_ids)

    def outdated_message(self) -> str:
        return ("This Sloppi64 is out of date and can't be matched. "
                f"Get the new one: {self.settings.download_url}")

    def mismatch_message(self, build_id: int, other_build_id: int,
                         base: str = "Build version mismatch with opponent.") -> str:
        """The mismatch error for the player on build_id, pointing whoever is behind at the download page."""
        url = self.settings.download_url
        if not url:
            return base
        if not self.settings.current_build_ids:
            return f"{base} Both players need the latest Sloppi64: {url}"
        if self.outdated(build_id):
            return f"{base} A newer Sloppi64 is out: {url}"
        if self.outdated(other_build_id):
            return f"{base} Your opponent needs the newer Sloppi64: {url}"
        return base

    async def build_mismatch(self, me: OnlineClient, other: OnlineClient) -> dict[str, Any]:
        """Error for the requester; a waiting opponent that is outdated or kept apart is told too, since it will never pair."""
        if me.build_id == other.build_id:
            answer = {"type": "error", "message": KEPT_APART}
            await self.send(other, answer)
            return answer
        if self.outdated(other.build_id):
            await self.send(other, {"type": "error", "message": self.mismatch_message(other.build_id, me.build_id)})
        return {"type": "error", "message": self.mismatch_message(me.build_id, other.build_id)}

    async def send(self, peer: OnlineClient, message: dict) -> None:
        try:
            await peer.ws.send_json(message)
        except (WebSocketDisconnect, OSError, RuntimeError):
            await self.disconnect(peer.user["id"], peer.ws)

    async def _pair(
        self,
        p1_uid: str,
        p2_uid: str,
        mode: str,
        build_id: int,
        p1_pick: tuple[int, int, int] = (0, 0, 0),
        p2_pick: tuple[int, int, int] = (1, 0, 0),
        preferred_stage: int | None = None,
        bracket: BracketSet | None = None,
        friendly: bool = False,
        region: str = "global",
    ) -> None:
        c1 = self.online.get(p1_uid)
        c2 = self.online.get(p2_uid)
        if c1 is None or c2 is None:
            return
        if friendly:
            # SetPlay already selected from the event list, which can differ from Quick Play.
            if bracket or mode != "direct" or preferred_stage is None:
                raise ValueError("Invalid friendly pairing")
            stage_kind = preferred_stage
        elif bracket:
            if preferred_stage not in bracket.rules["stage_kinds"]:
                raise ValueError("Invalid tournament stage")
            stage_kind = preferred_stage
        elif mode == "unranked" and preferred_stage is not None:
            stage_kind = preferred_stage
        else:
            # Dream Land for Ranked, Friend Code and Unranked without a pick.
            stage_kind = RANKED_STAGES[0]
        # Keep the exemption on the match row, independent of sockets and subsequent games.
        # Legacy reciprocal friend codes use the same unrated storage as rooms.
        stored_mode = "friendly" if friendly or (mode == "direct" and not bracket) else mode
        match_id = self.db.create_match(stored_mode, p1_uid, p2_uid, build_id, stage_kind,
                                        bracket.set_id if bracket else None, bracket.game if bracket else None,
                                        region=region, exact_ids=[c1.exact_id, c2.exact_id])
        token = secrets.randbits(63) or 1
        rng_seed = secrets.randbits(31) or 1
        self.udp.register_session(token)
        self.spectate.open(match_id, [p1_uid, p2_uid], build_id, {
            "mode": mode, "stage_kind": stage_kind, "rng_seed": rng_seed,
            "players": [c1.user["friend_code"], c2.user["friend_code"]],
            "p1_fkind": p1_pick[0], "p1_costume": p1_pick[1], "p1_tap_jump": p1_pick[2],
            "p2_fkind": p2_pick[0], "p2_costume": p2_pick[1], "p2_tap_jump": p2_pick[2]},
            always=bool(bracket))

        for slot, (me, opp) in enumerate(((c1, c2), (c2, c1))):
            await self.send(
                me,
                {
                    "type": "match_paired",
                    "mode": mode,
                    "ranked": mode == "ranked",
                    "match_id": match_id,
                    "session_token": str(token),
                    "slot": slot,
                    "opponent": opp.user["friend_code"],
                    "stage_id": stage_kind,
                    "stage_kind": stage_kind,
                    "rng_seed": rng_seed,
                    "delay": 2,
                    "rollback_frames": 7,
                    "p1_fkind": p1_pick[0],
                    "p1_costume": p1_pick[1],
                    "p1_tap_jump": p1_pick[2],
                    "p2_fkind": p2_pick[0],
                    "p2_costume": p2_pick[1],
                    "p2_tap_jump": p2_pick[2],
                    "udp_host": self.settings.public_udp_host,
                    "udp_port": self.settings.udp_port,
                    **({"friendly": True} if friendly else {}),
                    **({"set": bracket.pairing(slot)} if bracket else {}),
                }
            )

    async def enqueue(
        self, user_id: str, ranked: bool, region: str, fkind: int, costume: int,
        tap_jump_disabled: int = 0, stage_id: int | None = None, lobby: bool = False,
    ) -> dict[str, Any]:
        me = self.online.get(user_id)
        if me is None:
            return {"type": "error", "message": "Not online"}
        if type(ranked) is not bool:
            return {"type": "error", "message": "ranked must be a boolean."}
        if ranked or type(stage_id) is not int or stage_id not in UNRANKED_STAGES:
            stage_id = None
        mode = "ranked" if ranked else "unranked"
        region = normalize_region(region)
        me.region = region
        self.leave_quick_play(user_id)
        if self.outdated(me.build_id):
            # Players on the current release can never pair with this build: say so instead of searching forever.
            return {"type": "error", "message": self.outdated_message()}
        queue = self.queues[mode]
        entry = QueueEntry(
            user_id=user_id,
            build_id=me.build_id,
            exact_id=me.exact_id,
            region=region,
            fkind=fkind,
            costume=costume,
            tap_jump_disabled=tap_jump_disabled,
            stage_id=stage_id,
            lobby=lobby is True,
        )

        # Regions are separate queues (US and AU players opt out of high ping): the oldest peer of my region and build.
        match_idx = None
        for i, q in enumerate(queue):
            if self.can_meet(q, me) and q.region == region and not self.kept_apart(q.user_id, user_id):
                match_idx = i
                break

        if match_idx is not None:
            await self._meet(mode, queue.pop(match_idx), entry)
            return {"type": "queue_matched"}

        queue.append(entry)
        if self.queue_ping is not None:
            # Same entry still queued after the wait: leaving, matching or re-joining replaces or removes it.
            self.queue_ping.watch(mode, me.user["tag"], lambda: any(q is entry for q in queue), region)
        return {"type": "queued", "position": sum(1 for q in queue if q.region == region)}

    async def _meet(self, mode: str, first: QueueEntry, second: QueueEntry) -> None:
        """Two who search meet (first has waited longer): a Quick Play lobby when both games have one, else a single match."""
        if first.lobby and second.lobby:
            await self.rooms.open_quick(mode, [first, second])
            return
        stage_id = second.stage_id
        if first.stage_id is not None:
            stage_id = first.stage_id if stage_id is None else secrets.choice((first.stage_id, stage_id))
        await self._pair(
            first.user_id,
            second.user_id,
            mode,
            second.build_id,
            p1_pick=(first.fkind, first.costume, first.tap_jump_disabled),
            p2_pick=(second.fkind, second.costume, second.tap_jump_disabled),
            preferred_stage=stage_id,
            region=second.region,
        )

    async def pair_waiting(self) -> None:
        """Two who were kept apart meet once that time is over, if both still search: else only a new search looks at the queue."""
        for mode, queue in self.queues.items():
            while True:
                found = next(((a, b) for i, a in enumerate(queue) for b in queue[i + 1:]
                              if a.region == b.region and self.can_meet(a, b) and not self.kept_apart(a.user_id, b.user_id)), None)
                if found is None:
                    break
                for entry in found:
                    queue.remove(entry)
                try:
                    await self._meet(mode, *found)
                except Exception:
                    # They are out of the queue now: tell both games, or they search for ever. Whoever got into a lobby all the same stays there.
                    for entry in found:
                        if entry.user_id not in self.rooms.members:
                            await self.send_to(entry.user_id, {"type": "error", "message": PAIRING_FAILED})
                    raise

    async def watch_queues(self) -> None:
        while True:
            await asyncio.sleep(1)
            try:
                await self.pair_waiting()
            except Exception:  # noqa: BLE001  the loop outlives one bad pairing
                logging.getLogger(__name__).exception("pairing the waiting players failed")

    async def direct_connect(
        self,
        user_id: str,
        target_code: str,
        fkind: int = 0,
        costume: int = 0,
        tap_jump_disabled: int = 0,
    ) -> dict[str, Any]:
        me = self.online.get(user_id)
        if me is None:
            return {"type": "error", "message": "Not online"}
        target_upper = target_code.strip().upper()
        my_upper = me.user["friend_code"].upper()
        if len(target_upper) > MAX_FRIEND_CODE:
            return {"type": "error", "message": "That is not a friend code."}
        # The game asks for one friend at a time. Keeping one request per player stops one from filling the memory.
        self.forget_direct(user_id)
        if self.outdated(me.build_id):
            self.direct_refused.add((user_id, target_upper))
            return {"type": "error", "message": self.outdated_message()}
        if target_upper == my_upper:
            return {"type": "error", "message": "Cannot connect to your own friend code."}

        target_uid = self.by_code.get(target_upper)
        if target_uid is not None and (target_uid, my_upper) in self.direct_refused:
            # The friend asked first and was told to update. Without this the player here would wait for good.
            other = self.online.get(target_uid)
            if other is not None and self.outdated(other.build_id):
                return {"type": "error", "message": self.mismatch_message(me.build_id, other.build_id)}

        if target_uid is not None and (target_uid, my_upper) in self.direct_wait:
            other = self.online.get(target_uid)
            if other is not None and not self.can_meet(other, me):
                if self.outdated(other.build_id) or other.build_id == me.build_id:
                    self.direct_wait.pop((target_uid, my_upper), None)
                return await self.build_mismatch(me, other)
            other_info = self.direct_wait.pop((target_uid, my_upper))
            await self._pair(
                target_uid,
                user_id,
                "direct",
                me.build_id,
                p1_pick=(other_info["fkind"], other_info["costume"], other_info["tap_jump"]),
                p2_pick=(fkind, costume, tap_jump_disabled),
            )
            return {"type": "direct_matched"}

        self.direct_wait[(user_id, target_upper)] = {
            "build_id": me.build_id,
            "fkind": fkind,
            "costume": costume,
            "tap_jump": tap_jump_disabled,
        }
        return {"type": "direct_waiting", "target": target_upper}


def create_app(
    settings: Settings | None = None, start_udp: bool = True, *, startgg_transport=None, discord_transport=None
) -> FastAPI:
    cfg = settings or Settings.from_env()
    db = Database(cfg.db_path)
    udp_proto = SloppiUDPProtocol()
    startgg = StartGG(db.conn, cfg, startgg_transport)
    queue_ping = QueuePing(cfg.discord_webhook, cfg.discord_queue_wait_seconds, cfg.discord_mention, discord_transport)
    hub = MatchHub(db, udp_proto, cfg, startgg, queue_ping)
    discord_digest.init_schema(db.conn)
    tourneys = TournamentManager()

    @asynccontextmanager
    async def lifespan(_app: FastAPI):
        transport = None
        telemetry.finish_uploads(db.conn, cfg)
        telemetry.prune(db.conn, cfg)
        # In-memory room membership and its UDP routes cannot survive a server restart.
        with db.conn:
            db.conn.execute("UPDATE matches SET status='disconnected', ended_at=? "
                            "WHERE room_id IS NOT NULL AND status='active'", (time.time(),))
        if start_udp:
            loop = asyncio.get_running_loop()
            transport, _ = await loop.create_datagram_endpoint(
                lambda: udp_proto, sock=open_udp_socket(cfg.udp_host, cfg.udp_port)
            )
        # A process restart loses both sockets. Never replay an interrupted mutation.
        with db.conn:
            for row in db.conn.execute(
                "SELECT set_id FROM startgg_sets WHERE status='in_progress' OR (status='complete' AND reported=0)"
            ).fetchall():
                needs_to(db.conn, row["set_id"], "Server restarted during play or reporting")
        tasks = [asyncio.create_task(hub.sets.poll()), asyncio.create_task(hub.sets.check_reports())]
        tasks.append(asyncio.create_task(telemetry.daily_prune(db.conn, cfg)))
        tasks.append(asyncio.create_task(hub.watch_queues()))
        if queue_ping.enabled and cfg.discord_digest_time:
            tasks.append(asyncio.create_task(
                discord_digest.daily(db.conn, queue_ping, cfg.discord_digest_time, cfg.discord_digest_tz)))
        try:
            yield
        finally:
            for task in tasks:
                task.cancel()
            await asyncio.gather(*tasks, return_exceptions=True)
            await startgg.http.aclose()
            await queue_ping.aclose()
            if transport is not None:
                transport.close()
            db.close()

    app = FastAPI(title="Sloppi Online Service", version="0.1.0", lifespan=lifespan)
    app.state.settings = cfg
    app.state.db = db
    app.state.udp = udp_proto
    app.state.hub = hub
    app.state.startgg = startgg
    app.state.tourneys = tourneys
    # Shared by the website and the API: sign-ups per IP, and password tries per IP and per account.
    app.state.signups = StartLimiter(per_ip=cfg.signups_per_minute, total=max(1, cfg.signups_per_minute) * 60)         if cfg.signups_per_minute > 0 else None
    app.state.login_attempts = LoginAttempts()
    app.state.pair_from = {}  # sign-in code -> (network of the game that asked for it, until when): see web.py, /pair

    def client_ip(request: Request) -> str:
        return request.client.host if request.client else ""

    def require_user(authorization: str | None = Header(default=None)) -> dict[str, Any]:
        if not authorization or not authorization.lower().startswith("bearer "):
            raise HTTPException(status_code=401, detail="Missing bearer token.")
        token = authorization.split(" ", 1)[1].strip()
        user = db.resolve_token(token)
        if user is None:
            raise HTTPException(status_code=401, detail="Invalid or expired token.")
        user["_token"] = token
        return user

    install_routes(app, require_user, hub.sets)
    replays.install_routes(app, require_user)
    bracket.install_routes(app, require_user)
    telemetry.install_routes(app)
    install_web(app)

    @app.get("/health")
    def health() -> dict[str, Any]:
        return {
            "status": "ok",
            "online_players": len(hub.online),
            "queued_players": hub.queued_players,
            "udp_sessions": len(udp_proto.sessions),
        }

    @app.post("/v1/auth/register")
    def register(req: RegisterReq, request: Request) -> dict[str, Any]:
        if app.state.signups is not None and not app.state.signups.allow(client_ip(request)):
            raise HTTPException(status_code=429, detail="Too many sign-ups. Try again in a minute.")
        try:
            user = db.create_user(req.tag, req.password)  # email is not collected (recovery codes replace it)
        except ValueError as exc:
            raise HTTPException(status_code=400, detail=str(exc)) from exc
        token = db.issue_token(user["id"], cfg.token_ttl_seconds)
        return {"user": user, "access_token": token, "recovery_code": db.new_recovery_code(user["id"])}

    @app.post("/v1/auth/login")
    def login(req: LoginReq, request: Request) -> dict[str, Any]:
        code = req.friend_code.strip()[:12]
        row = db.get_user_by_code(code)
        if not app.state.login_attempts.allow(client_ip(request), row["id"] if row else code.upper()):
            raise HTTPException(status_code=429, detail="Too many attempts. Try again in a minute.")
        if row is None or len(req.password) > 128 or not verify_password(req.password, row["password_hash"]):
            raise HTTPException(status_code=401, detail="Invalid friend code or password.")
        token = db.issue_token(row["id"], cfg.token_ttl_seconds)
        user = db.get_user_by_id(row["id"])
        return {"user": user, "access_token": token}

    @app.post("/v1/auth/recover")
    def recover(req: RecoverReq, request: Request) -> dict[str, Any]:
        """A lost password: friend code + recovery code set a new one, sign out everywhere, return the next code."""
        if not app.state.login_attempts.allow(client_ip(request), "recover:" + req.friend_code.strip().upper()[:12]):
            raise HTTPException(status_code=429, detail="Too many attempts. Try again in a minute.")
        try:
            done = db.recover_account(req.friend_code, req.recovery_code, req.new_password)
        except ValueError as exc:
            raise HTTPException(status_code=400, detail=str(exc)) from exc
        if done is None:
            raise HTTPException(status_code=401, detail="That friend code and recovery code don't match.")
        return {"ok": True, "recovery_code": done[1]}

    start_limiter = StartLimiter()

    @app.post("/v1/device/start")
    def device_start(request: Request) -> dict[str, Any]:
        """The game asks for a code; the player approves it on the website at /pair."""
        if not start_limiter.allow(request.client.host if request.client else ""):
            raise HTTPException(status_code=429, detail="Too many sign-in codes. Try again in a minute.")
        device, code = db.start_pairing()
        now = time.monotonic()
        for old in [c for c, (_, until) in list(app.state.pair_from.items()) if until <= now]:  # several requests can be here at once
            app.state.pair_from.pop(old, None)
        app.state.pair_from[code] = (network(client_ip(request)), now + PAIR_TTL_SECONDS)
        base = cfg.public_base_url or str(request.base_url).rstrip("/")
        return {"device_code": device, "user_code": f"{code[:3]}-{code[3:]}", "verify_url": f"{base}/pair",
                "expires_in": PAIR_TTL_SECONDS, "interval": 3}

    @app.post("/v1/device/poll")
    def device_poll(req: PairPollReq) -> dict[str, Any]:
        state, uid = db.poll_pairing(req.device_code)
        if state == "pending":
            raise HTTPException(status_code=428, detail="Waiting for the code to be entered on the website.")
        user = db.get_user_by_id(uid) if uid else None
        if user is None:
            raise HTTPException(status_code=410, detail="Code expired. Ask for a new one.")
        return {"user": user, "access_token": db.issue_token(user["id"], cfg.token_ttl_seconds)}

    @app.post("/v1/auth/logout")
    def logout(user: dict[str, Any] = Depends(require_user)) -> dict[str, str]:
        db.revoke_token(user["_token"])
        return {"status": "logged_out"}

    @app.get("/v1/me")
    def me(user: dict[str, Any] = Depends(require_user)) -> dict[str, Any]:
        out = dict(user)
        out.pop("_token", None)
        return out

    @app.patch("/v1/me/watching")
    async def update_watching(req: WatchingReq, user: dict[str, Any] = Depends(require_user)) -> dict[str, Any]:
        await app.state.hub.set_allow_watching(user["id"], req.allow_watching)
        return me({**user, "allow_watching": req.allow_watching})

    @app.patch("/v1/me/privacy")
    def update_privacy(req: PrivacyReq = Depends(privacy_req), user: dict[str, Any] = Depends(require_user)) -> dict[str, Any]:
        if not db.update_privacy(user["id"], req.opt_in_replays, req.opt_in_debug, req.opt_in_replays_id, req.opt_in_debug_id):
            raise HTTPException(status_code=409, detail="This setting has changed since, or the game is too old to turn it on.")
        return db.get_user_by_id(user["id"])  # type: ignore[return-value]

    @app.delete("/v1/account")
    async def delete_account(user: dict[str, Any] = Depends(require_user)) -> dict[str, str]:
        await hub.delete_account(user["id"])
        return {"status": "deleted"}

    @app.post("/v1/matches/{match_id}/result")
    async def submit_result(
        match_id: str, req: ResultReq, request: Request, user: dict[str, Any] = Depends(require_user)
    ) -> dict[str, Any]:
        try:
            result = db.submit_result(
                match_id=match_id,
                user_id=user["id"],
                winner_slot=req.winner_slot,
                end_reason=req.end_reason,
                final_tick=req.final_tick,
                final_full_hash=req.final_full_hash,
                stocks_p1=req.stocks_p1,
                stocks_p2=req.stocks_p2,
                stocks=req.stocks,
            )
        except ValueError as exc:
            raise HTTPException(status_code=422, detail=str(exc)) from exc
        except KeyError as exc:
            raise HTTPException(status_code=404, detail=str(exc)) from exc
        except PermissionError as exc:
            raise HTTPException(status_code=403, detail=str(exc)) from exc
        if req.fkind is not None:
            db.record_fighter(match_id, user["id"], req.fkind)
        if result["status"] in ("verified", "disputed"):
            await hub.spectate.end(match_id, "finished")
        if result.pop("room_id", None):
            await hub.rooms.finished(user["id"], match_id, result["status"])
        else:
            await hub.rooms.quick_finished(match_id, result["status"])
        sid = result.pop("set_id", None)
        if sid:
            await hub.sets.finished(sid)
        if "netcode" in req.model_fields_set:
            try:
                telemetry.check_wire_size(await request.body())
                telemetry.store_report(db.conn, match_id, user["id"], req.netcode, req)
            except (ValueError, RecursionError):
                raise HTTPException(400, detail={"netcode_rejected": True, "result": result}) from None
        return result

    @app.get("/v1/leaderboard")
    def leaderboard(mode: str = "unranked", limit: int = 50, region: str = "global") -> dict[str, Any]:
        limit = max(1, min(limit, 100))
        # Older game clients always request the rated Quick Play board as "unranked".
        board = "ranked" if mode == "unranked" else mode
        region = normalize_region(region)
        return {"mode": mode, "region": region, "entries": db.get_leaderboard(mode=board, limit=limit, region=region)}

    @app.post("/v1/uploads/{kind}")
    async def upload_file(kind: str, request: Request, user: dict[str, Any] = Depends(require_user)) -> dict[str, Any]:
        limits = {"replay": cfg.max_replay_bytes, "debug": cfg.max_debug_bytes, "logtail": cfg.max_logtail_bytes}
        if kind not in limits:
            raise HTTPException(status_code=400, detail="Unknown upload kind.")
        # The permission under which the match was played (db.py, update_privacy). Without it, or with one that has ended, nothing is taken:
        # that uploads are on now says nothing about a match from before. Games older than beta5 don't name one.
        named = request.headers.getlist("X-Sloppi-Permission")
        permission = named[0] if len(named) == 1 else ""
        refused = HTTPException(status_code=403, detail=f"The player has not allowed this {kind} upload, or not any more.")
        if not db.upload_permitted(user["id"], user["_token"], kind, permission):
            raise refused  # before the file is read
        async with request.form(max_files=1, max_fields=1) as form:
            file, match_id = form.get("file"), form.get("match_id")
            if not isinstance(file, UploadFile) or not isinstance(match_id, str | None) or len(form.multi_items()) != len(form):
                raise HTTPException(status_code=422, detail="One file, and at most one match id.")
            max_bytes = limits[kind]
            data = await file.read(max_bytes + 1)
        if kind == "logtail" and not match_id:
            raise HTTPException(status_code=400, detail="Missing match id.")
        # Asked again after the body has arrived: the player may have turned uploads off meanwhile.
        if not db.upload_permitted(user["id"], user["_token"], kind, permission):
            raise refused
        if len(data) == 0 or len(data) > max_bytes:
            raise HTTPException(status_code=413, detail=f"File must be 1..{max_bytes} bytes.")
        if db.daily_upload_bytes(user["id"]) + len(data) > cfg.daily_upload_quota_bytes:
            raise HTTPException(status_code=429, detail="Daily upload quota exceeded.")
        # And once more by the database as it stores the row, because the setting can change on another thread.
        stored = telemetry.store_upload(db, cfg, user["id"], user["_token"], permission, match_id or None, kind, data)
        if stored is None:
            raise refused
        return stored

    @app.get("/v1/tournaments")
    def list_tournaments() -> dict[str, Any]:
        return {"tournaments": tourneys.list_all()}

    @app.post("/v1/tournaments")
    def create_tournament(
        req: TournamentCreateReq, user: dict[str, Any] = Depends(require_user)
    ) -> dict[str, Any]:
        try:
            t = tourneys.create(req.name, user["friend_code"], req.max_players)
            return t.to_detail()
        except ValueError as exc:
            raise HTTPException(status_code=400, detail=str(exc)) from exc

    @app.get("/v1/tournaments/{tid}")
    def get_tournament(tid: str) -> dict[str, Any]:
        try:
            return tourneys.get(tid).to_detail()
        except KeyError as exc:
            raise HTTPException(status_code=404, detail=str(exc)) from exc

    @app.post("/v1/tournaments/{tid}/join")
    def join_tournament(tid: str, user: dict[str, Any] = Depends(require_user)) -> dict[str, Any]:
        try:
            return tourneys.join(tid, user["friend_code"]).to_detail()
        except KeyError as exc:
            raise HTTPException(status_code=404, detail=str(exc)) from exc
        except ValueError as exc:
            raise HTTPException(status_code=400, detail=str(exc)) from exc

    @app.post("/v1/tournaments/{tid}/start")
    def start_tournament(tid: str, user: dict[str, Any] = Depends(require_user)) -> dict[str, Any]:
        try:
            t = tourneys.get(tid)
            if t.creator_code != user["friend_code"]:
                raise HTTPException(status_code=403, detail="Only tournament creator can start.")
            return tourneys.start(tid).to_detail()
        except KeyError as exc:
            raise HTTPException(status_code=404, detail=str(exc)) from exc
        except ValueError as exc:
            raise HTTPException(status_code=400, detail=str(exc)) from exc

    @app.post("/v1/tournaments/{tid}/report")
    def report_tournament(
        tid: str, req: TournamentReportReq, user: dict[str, Any] = Depends(require_user)
    ) -> dict[str, Any]:
        try:
            return tourneys.report_winner(tid, req.match_id, req.winner_code).to_detail()
        except KeyError as exc:
            raise HTTPException(status_code=404, detail=str(exc)) from exc
        except ValueError as exc:
            raise HTTPException(status_code=400, detail=str(exc)) from exc

    @app.websocket("/v1/ws")
    async def ws_endpoint(ws: WebSocket, token: str, build_id: int = 0,
                          exact_id: Annotated[int, Query(ge=0, le=0xffffffff)] = 0) -> None:
        user = db.resolve_token(token)
        if user is None:
            await ws.close(code=4401)
            return
        await ws.accept()
        await hub.disconnect(user["id"])
        hub.connect(user, ws, build_id, exact_id)
        await ws.send_json({"type": "welcome", "friend_code": user["friend_code"], "online": len(hub.online)})
        try:
            while True:
                msg = await ws.receive_json()
                current = hub.online.get(user["id"])
                if current is None or current.ws is not ws:
                    await ws.close(code=4401)
                    return
                mtype = msg.get("type")
                if mtype == "ping":
                    await ws.send_json({"type": "pong"})
                elif isinstance(mtype, str) and mtype.startswith("room_"):
                    await hub.rooms.message(user["id"], msg)
                elif user["id"] in hub.rooms.members and mtype in ("queue_join", "direct_connect", "set_join", "set_ready"):
                    await ws.send_json({"type": "error", "message": "Leave the friend room first."})
                elif mtype in ("set_join", "set_mode", "set_ready", "set_cancel"):
                    response = await hub.sets.message(user["id"], msg)
                    if response:
                        await ws.send_json(response)
                elif mtype in ("queue_join", "direct_connect") and hub.sets.busy(user["id"]):
                    await ws.send_json({"type": "error", "message": "Already waiting for or playing a set."})
                elif mtype == "queue_join":
                    resp = await hub.enqueue(
                        user["id"],
                        msg.get("ranked", True),
                        str(msg.get("region", "default")),
                        int(msg.get("fkind", 0)),
                        int(msg.get("costume", 0)),
                        int(msg.get("tap_jump_disabled", 0)),
                        msg.get("stage_id"),
                        msg.get("lobby", False),
                    )
                    if resp.get("type") != "queue_matched":
                        await ws.send_json(resp)
                elif mtype == "spectate_data":
                    err = await hub.spectate.data(user["id"], msg)
                    if err:
                        await ws.send_json(err)
                elif mtype == "spectate_request":
                    await hub.spectate.watch(user["id"], msg.get("match_id"))
                elif mtype == "spectate_leave":
                    hub.spectate.leave(user["id"])
                elif mtype == "spectate_next":
                    err = await hub.spectate.open_next(user["id"], msg)
                    if err:
                        await ws.send_json(err)
                elif mtype == "spectate_game_end":
                    await hub.spectate.game_end(user["id"], msg.get("match_id"))
                elif mtype == "presence_get":
                    me = hub.online.get(user["id"])
                    if me is not None and "region" in msg:
                        me.region = normalize_region(msg.get("region"))
                    await ws.send_json(hub.presence(user["id"]))
                elif mtype == "queue_leave":
                    hub.leave_quick_play(user["id"])
                    await ws.send_json({"type": "queue_left"})
                elif mtype == "direct_connect":
                    resp = await hub.direct_connect(
                        user["id"],
                        str(msg.get("friend_code", "")),
                        int(msg.get("fkind", 0)),
                        int(msg.get("costume", 0)),
                        int(msg.get("tap_jump_disabled", 0)),
                    )
                    if resp.get("type") != "direct_matched":
                        await ws.send_json(resp)
                else:
                    await ws.send_json({"type": "error", "message": f"Unknown message type: {mtype}"})
        except WebSocketDisconnect:
            pass
        finally:
            await hub.disconnect(user["id"], ws)

    return app


app = create_app()
