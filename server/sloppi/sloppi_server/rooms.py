"""Server-owned Friend Code rooms. Slot order is insertion order until the next departure."""
from __future__ import annotations

import secrets
import time
import uuid
from dataclasses import dataclass, field
from typing import TYPE_CHECKING

if TYPE_CHECKING:
    from .app import MatchHub, QueueEntry

# Quick Play lobbies: Ranked is Dream Land only; Unranked players each pick one of these.
QUICK_STAGES = (6, 49, 16)


def integer(msg: dict, name: str, low: int, high: int) -> int:
    value = msg.get(name)
    if type(value) is not int or not low <= value <= high:
        raise ValueError(f"Invalid {name}.")
    return value


# A game is launched, connects, is measured (6 s at most) and asks for 15 s: no question is open longer than this.
DECLINE_SECONDS = 40.0


@dataclass
class Room:
    code: str
    capacity: int
    build_id: int
    exact_id: int  # the host's; Quick Play: the one who waited
    id: str = field(default_factory=lambda: str(uuid.uuid4()))
    picks: dict[str, dict] = field(default_factory=dict)
    stage: int = 6
    stocks: int = 4
    minutes: int = 8
    match_id: str | None = None
    token: int = 0
    revision: int = 0
    last_result: str | None = None
    # "friendly" for Friend Code rooms; "ranked"/"unranked" for a private two-player Quick Play lobby.
    mode: str = "friendly"
    region: str = "global"  # the Quick Play queue the lobby came from; picks the rating ladder
    started: float = 0.0  # when the last game was launched (time.monotonic)

    def snapshot(self) -> dict:
        return dict(room_id=self.id, code=self.code, max_players=self.capacity,
                    slots=[dict(user_id=uid, slot=i, **pick) for i, (uid, pick) in enumerate(self.picks.items())],
                    stage_kind=self.stage, stocks=self.stocks, minutes=self.minutes,
                    open=self.match_id is None, started=self.match_id is not None, last_result=self.last_result,
                    mode=self.mode)


class Rooms:
    def __init__(self, hub: MatchHub):
        self.hub = hub
        self.by_code: dict[str, Room] = {}
        self.members: dict[str, Room] = {}
        self.refused_hosts: set[str] = set()  # outdated players who asked to host, until their connection ends
        self.by_match: dict[str, Room] = {}  # Quick Play lobby matches, which use the two-player result path

    async def open_quick(self, mode: str, entries: list[QueueEntry]) -> None:
        """Seat a freshly paired Quick Play couple in a private lobby, keeping their queue picks."""
        room = Room("", 2, entries[0].build_id, entries[0].exact_id, mode=mode, region=entries[0].region)
        for e in entries:
            user = self.hub.online[e.user_id].user
            pick = dict(tag=user["tag"], ready=False, fkind=e.fkind, costume=e.costume,
                        tap_jump_disabled=e.tap_jump_disabled)
            if mode == "unranked":
                pick["stage_pick"] = e.stage_id if e.stage_id in QUICK_STAGES else QUICK_STAGES[0]
            self.hub.leave_queues(e.user_id)
            room.picks[e.user_id] = pick
            self.members[e.user_id] = room
        await self.broadcast(room)

    async def message(self, uid: str, msg: dict) -> None:
        client = self.hub.online[uid]
        action = msg["type"]
        room = self.members.get(uid)
        try:
            if action in ("room_host", "room_join"):
                if room:
                    raise ValueError("Already in a room.")
                if self.hub.sets.busy(uid) or uid in self.hub.sets.joined:
                    raise ValueError("Leave the set first.")
                code = str(msg.get("code", "")).strip().upper()  # room_join's
                if self.hub.outdated(client.build_id):
                    if action == "room_join":
                        await self.tell_host_outdated(code, client)
                    else:
                        self.refused_hosts.add(uid)
                    raise ValueError(self.hub.outdated_message())
                if action == "room_host":
                    code = client.user["friend_code"].upper()
                    room = Room(code, integer(msg, "max_players", 2, 4), client.build_id, client.exact_id)
                    self.by_code[code] = room
                else:
                    room = self.by_code.get(code)
                    owner = self.hub.by_code.get(code, "")
                    if owner in self.refused_hosts:
                        # An outdated friend was refused the room, so there is none: say why instead.
                        raise ValueError(self.hub.mismatch_message(client.build_id, self.hub.online[owner].build_id))
                    if not room or room.match_id:
                        raise ValueError("Room is not open.")
                    if room.build_id != client.build_id:
                        raise ValueError(self.hub.mismatch_message(client.build_id, room.build_id,
                                                                   "Room build version mismatch."))
                    if not self.hub.can_meet(room, client):
                        raise ValueError("Your Sloppi64 and this room's can't be matched right now.")
                    if len(room.picks) >= room.capacity:
                        raise ValueError("Room is full.")
                self.hub.leave_queues(uid)
                room.picks[uid] = dict(tag=client.user["tag"], ready=False, fkind=0, costume=0, tap_jump_disabled=0)
                self.members[uid] = room
            elif not room:
                raise ValueError("Not in a room.")
            elif action == "room_leave":
                if room.mode != "friendly" and room.match_id and msg.get("declined") == room.match_id:
                    await self.decline(uid, room)
                else:
                    await self.leave(uid)
                return
            elif room.match_id:
                raise ValueError("Match already started.")
            elif action == "room_pick":
                if type(msg.get("ready")) is not bool:
                    raise ValueError("Invalid ready flag.")
                tap = integer(msg, "tap_jump_disabled", 0, 1) if "tap_jump_disabled" in msg else 0
                stage = None
                if room.mode == "unranked" and "stage_kind" in msg:
                    stage = integer(msg, "stage_kind", 0, 255)
                    if stage not in QUICK_STAGES:
                        raise ValueError("Invalid Quick Play stage.")
                room.picks[uid].update(fkind=integer(msg, "fkind", 0, 255),
                                       costume=integer(msg, "costume", 0, 255),
                                       ready=msg["ready"], tap_jump_disabled=tap)
                if stage is not None:
                    room.picks[uid]["stage_pick"] = stage
                if room.mode != "friendly" and len(room.picks) == 2 and all(p["ready"] for p in room.picks.values()):
                    await self.start(room, [])  # Quick Play has no host: both ready starts the game.
                    return
            elif room.mode != "friendly":
                raise ValueError("Quick Play starts when both players are ready.")
            elif uid != next(iter(room.picks)):
                raise ValueError("Only the host can do that.")
            elif action == "room_rules":
                # Match the game's netplay stage selector, independently of the ranked stage list.
                stage = integer(msg, "stage_kind", 0, 255)
                if stage not in (6, 49, 16):
                    raise ValueError("Invalid room stage.")
                room.stage, room.stocks, room.minutes = (
                    stage, integer(msg, "stocks", 1, 9), integer(msg, "minutes", 1, 8))
            elif action == "room_start":
                if len(room.picks) < 2 or not all(p["ready"] for p in room.picks.values()):
                    raise ValueError("Waiting for players to ready.")
                settings = msg.get("shared_settings", [])
                if (not isinstance(settings, list) or len(settings) > 4096
                        or any(type(b) is not int or not 0 <= b <= 255 for b in settings)):
                    raise ValueError("Invalid shared settings.")
                await self.start(room, settings)
                return
            else:
                raise ValueError("Unknown room command.")
            await self.broadcast(room)
        except ValueError as exc:
            await self.hub.send(client, dict(type="error", request=action, message=str(exc)))

    async def tell_host_outdated(self, code: str, client) -> None:
        """A host with a free slot waits for this friend, who is about to be refused."""
        room = self.by_code.get(code)
        if not room or room.match_id or len(room.picks) >= room.capacity:
            return
        host = self.hub.online.get(next(iter(room.picks)))
        if host:
            await self.hub.send(host, dict(type="error",
                                           message=self.hub.mismatch_message(host.build_id, client.build_id)))

    async def broadcast(self, room: Room, launch: dict | None = None, keys: tuple[int, ...] = (),
                        pairs: dict[tuple[int, int], int] | None = None) -> None:
        room.revision += 1
        revision = room.revision
        state = room.snapshot()
        for i, player in enumerate(state["slots"]):
            # A failed send can synchronously disconnect a member and publish a newer snapshot.
            if room.revision != revision:
                return
            peer = self.hub.online.get(player["user_id"])
            if peer:
                await self.hub.send(peer, dict(type="room_state", slot=i, **state))
                if launch and room.revision == revision:
                    own = {}
                    if pairs:  # only the two of a pair are told its secret; "0" stands at the player's own place
                        own["pair_keys"] = [str(pairs.get((min(i, j), max(i, j)), 0)) for j in range(len(keys))]
                    await self.hub.send(peer, dict(type="room_launch", slot=i, slot_key=str(keys[i]),
                                                   peers=[j for j in range(len(keys)) if j != i], **launch, **state, **own))

    async def start(self, room: Room, settings: list[int]) -> None:
        players = list(room.picks)
        exact_ids = [self.hub.online[uid].exact_id for uid in players]
        if room.mode == "friendly":
            room.match_id = self.hub.db.create_match("friendly", players[0], players[1], room.build_id,
                                                     room.stage, room_id=room.id, players=players, exact_ids=exact_ids)
        else:
            # A plain two-player row, so Ranked rating and the result checks work as for any Quick Play match.
            room.stage = QUICK_STAGES[0] if room.mode == "ranked" else secrets.choice(
                [p["stage_pick"] for p in room.picks.values()])
            room.match_id = self.hub.db.create_match(room.mode, players[0], players[1], room.build_id, room.stage,
                                                     region=room.region, exact_ids=exact_ids)
            self.by_match[room.match_id] = room
        self.hub.udp.unregister_session(room.token)  # the last game's relay, kept by quick_finished
        room.token = secrets.randbits(63) or 1
        keys = tuple(secrets.randbits(64) or 1 for _ in players)
        # In a room of more than two everybody has the session token, so each pair also gets a secret for its own punches
        # and direct data.
        count = len(players)
        pairs = {(a, b): secrets.randbits(64) or 1 for a in range(count) for b in range(a + 1, count)} if count > 2 else {}
        self.hub.udp.register_session(room.token, keys)
        # The room state carries the mode.
        launch = dict(match_id=room.match_id, session_token=str(room.token),
                      rng_seed=secrets.randbits(31) or 1, delay=2, rollback_frames=7, shared_settings=settings,
                      udp_host=self.hub.settings.public_udp_host, udp_port=self.hub.settings.udp_port)
        self.hub.spectate.open(room.match_id, players, room.build_id, {
            "mode": room.mode, "stage_kind": room.stage, "rng_seed": launch["rng_seed"], "shared_settings": settings,
            "players": [p["tag"] for p in room.picks.values()],
            "picks": [{k: p.get(k) for k in ("fkind", "costume", "tap_jump_disabled")} for p in room.picks.values()]},
            always=False)
        room.started = time.monotonic()
        await self.broadcast(room, launch, keys, pairs)

    def reset(self, room: Room, status: str, *, keep_relay: bool = False) -> None:
        if not keep_relay:
            self.hub.udp.unregister_session(room.token)
            room.token = 0
        self.by_match.pop(room.match_id or "", None)
        room.match_id = None
        room.last_result = status
        for pick in room.picks.values():
            pick["ready"] = False

    async def finished(self, uid: str, mid: str, status: str) -> None:
        room = self.members.get(uid)
        if room and room.match_id == mid:
            self.reset(room, status)
            await self.broadcast(room)

    async def quick_finished(self, mid: str, status: str) -> None:
        """Back to the lobby once a Quick Play lobby match is decided, keeping picks and clearing ready.

        The games stay connected through the results, the character select and rematches, so a relayed pair still
        needs this game's relay. It closes when the lobby starts another game or a player leaves.
        """
        room = self.by_match.get(mid)
        if room and room.match_id == mid and status != "pending_opponent":
            self.reset(room, "desync" if status == "disputed" else status, keep_relay=True)
            await self.broadcast(room)

    async def decline(self, uid: str, room: Room) -> None:
        """A Quick Play player passes on a slow connection: the lobby closes, nothing counts, and the two are not
        paired again for a while. Once the game has sent anything, or later than the question can be open, it is a
        player leaving a match like any other."""
        if time.monotonic() - room.started > DECLINE_SECONDS or self.hub.spectate.has_data(room.match_id):
            await self.leave(uid)
            return
        self.hub.keep_apart(*room.picks)
        self.hub.db.decline_match(room.match_id)
        await self.hub.spectate.end(room.match_id, "disconnected")
        self.reset(room, "declined")
        await self.leave(uid, reason="declined")

    async def leave(self, uid: str, reason: str = "") -> None:
        room = self.members.get(uid)
        if not room:
            return
        quick = room.mode != "friendly"
        if room.match_id:
            # A Quick Play row settles through the remaining player's own result (a disconnect win).
            if not quick:
                self.hub.db.abort_room_match(room.match_id)
            await self.hub.spectate.end(room.match_id, "disconnected")
            self.reset(room, "disconnected")
        elif room.token:
            self.hub.udp.unregister_session(room.token)
            room.token = 0
        host = quick or uid == next(iter(room.picks))
        departing = list(room.picks) if host else [uid]
        room.revision += 1
        if host and not quick:
            del self.by_code[room.code]
        for member in departing:
            del self.members[member]
            del room.picks[member]
        for member in departing:
            peer = self.hub.online.get(member)
            if peer:
                await self.hub.send(peer, dict(type="room_closed", room_id=room.id,
                                               reason=("left" if member == uid else reason or "opponent_left") if quick
                                               else "host_left" if host else "left"))
        if not host and room.picks:
            await self.broadcast(room)
