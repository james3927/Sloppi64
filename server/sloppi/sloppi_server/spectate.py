"""Live spectating relay.

Play is peer to peer, so the server never sees inputs: a player's game uploads its confirmed inputs over the
WebSocket and the server fans them out to viewers. A viewer replays from tick 0 (the sim is deterministic from the
seed, settings and inputs), so the whole log from tick 0 is kept until the match ends.

  player -> server  spectate_data  {match_id, from_tick, inputs: base64 (the .slrp body record layout),
                                    settings_hash?}
  viewer -> server  spectate_request {match_id}   |   spectate_leave {}
  player -> server  spectate_next {match_id, game}  (an online-CSS rematch has no match row of its own: game N >= 2 of
                    the session that started as match_id streams as "<match_id>.g<N>"; either player opens it)
                    spectate_game_end {match_id}   (that rematch is over; game 1 ends with its result)
  server -> viewer  spectate_start {match_id, build_id, settings_hash, delay_ms, ...match setup},
                    then every stored spectate_data from tick 0 and the live ones,
                    spectate_end {match_id, reason}
"""
from __future__ import annotations

import base64
import binascii
import time
from dataclasses import dataclass, field
from typing import Any, Awaitable, Callable

DELAY_MS = 3000                  # viewers play this far behind, to hide jitter
MAX_CHUNK_BYTES = 64 * 1024      # one upload (base64 text)
MAX_LOG_BYTES = 4 * 1024 * 1024  # a whole match (base64 text); about 30 minutes of two-player inputs
MAX_VIEWERS = 32
MAX_SESSIONS = 512               # remembered pairings that may still start rematches
MAX_GAMES = 99


@dataclass
class LiveMatch:
    players: tuple[str, ...]
    build_id: int
    setup: dict[str, Any]
    always: bool = False
    settings_hash: str | None = None
    chunks: list[dict[str, Any]] = field(default_factory=list)
    log_bytes: int = 0
    first_data: float = 0.0  # time.monotonic() of the first inputs
    last_data: float = 0.0  # and of the newest
    viewers: set[str] = field(default_factory=set)

    @property
    def last_from_tick(self) -> int:
        return self.chunks[-1]["from_tick"] if self.chunks else -1


class SpectateHub:
    def __init__(
        self,
        send: Callable[[str, dict[str, Any]], Awaitable[None]],
        allows_watching: Callable[[str], bool] = lambda _uid: True,
    ):
        self.send = send  # (user id, message): delivers to that player's socket if online
        self.allows_watching = allows_watching
        self.live: dict[str, LiveMatch] = {}
        self.watching: dict[str, str] = {}  # viewer user id -> match id
        self.sessions: dict[str, tuple[tuple[str, ...], int, dict[str, Any], bool]] = {}  # match id -> its pairing

    def open(
        self,
        match_id: str,
        players: list[str],
        build_id: int,
        setup: dict[str, Any],
        always: bool = False,
    ) -> None:
        """A match started: its players may upload, anyone may watch unless hidden."""
        self.live[match_id] = LiveMatch(tuple(players), build_id, dict(setup), always=always)
        self.sessions[match_id] = (tuple(players), build_id, dict(setup), always)
        while len(self.sessions) > MAX_SESSIONS:
            self.sessions.pop(next(iter(self.sessions)))

    async def open_next(self, uid: str, msg: dict[str, Any]) -> dict[str, Any] | None:
        """spectate_next: game N of an online-CSS session. Ends the session's other live game; returns an error."""
        base, game = msg.get("match_id"), msg.get("game")
        session = self.sessions.get(base) if isinstance(base, str) else None
        if session is None or uid not in session[0]:
            return {"type": "error", "message": "Not a player in that match."}
        if type(game) is not int or not 2 <= game <= MAX_GAMES:
            return {"type": "error", "message": "spectate_next needs a game number from 2."}
        match_id = f"{base}.g{game}"
        if match_id in self.live:
            return None  # the other player opened it
        # One live game a session, whatever number a player's program asks for.
        for other in [m for m in self.live if m == base or m.startswith(f"{base}.g")]:
            await self.end(other, "finished")
        players, build_id, setup, always = session
        self.live[match_id] = LiveMatch(players, build_id, dict(setup, game=game), always=always)
        return None

    async def game_end(self, uid: str, match_id: Any) -> None:
        """spectate_game_end: a rematch is over (game 1 ends when its result comes in)."""
        m = self.live.get(match_id) if isinstance(match_id, str) else None
        if m is not None and uid in m.players and ".g" in match_id:
            await self.end(match_id, "finished")

    def playing(self, uid: str) -> str | None:
        """The live rematch this player is in, if any (game 1 shows through its match row)."""
        for match_id, m in self.live.items():
            if uid in m.players and ".g" in match_id:
                return match_id
        return None

    async def disconnected(self, uid: str) -> None:
        """A player went offline: their rematch stream ends (game 1 ends with its match)."""
        for match_id, m in list(self.live.items()):
            if uid in m.players and ".g" in match_id:
                await self.end(match_id, "disconnected")

    def start_message(self, match_id: str) -> dict[str, Any]:
        m = self.live[match_id]
        return {"type": "spectate_start", "match_id": match_id, "build_id": m.build_id,
                "settings_hash": m.settings_hash, "delay_ms": DELAY_MS, "start_tick": 0, **m.setup}

    def has_data(self, match_id: str) -> bool:
        """Whether the game of this match has started: one of its players has sent some of it."""
        m = self.live.get(match_id)
        return m is not None and bool(m.first_data)

    async def data(self, uid: str, msg: dict[str, Any]) -> dict[str, Any] | None:
        """A player's upload; returns an error message for the uploader, or None."""
        match_id = msg.get("match_id")
        m = self.live.get(match_id) if isinstance(match_id, str) else None
        if m is None or uid not in m.players:
            return {"type": "error", "message": "Not a player in that live match."}
        from_tick, inputs = msg.get("from_tick"), msg.get("inputs")
        if type(from_tick) is not int or from_tick < 0 or not isinstance(inputs, str) or not inputs:
            return {"type": "error", "message": "spectate_data needs from_tick and inputs."}
        if len(inputs) > MAX_CHUNK_BYTES:
            return {"type": "error", "message": "spectate_data chunk too large."}
        try:
            base64.b64decode(inputs, validate=True)
        except (binascii.Error, ValueError):
            return {"type": "error", "message": "spectate_data inputs must be base64."}
        if from_tick <= m.last_from_tick:
            return None  # both players may upload; the first copy of a tick range wins
        if m.log_bytes + len(inputs) > MAX_LOG_BYTES:
            return {"type": "error", "message": "Spectate log full for this match."}
        if m.settings_hash is None and isinstance(msg.get("settings_hash"), str):
            m.settings_hash = msg["settings_hash"][:64]
        chunk = {"type": "spectate_data", "match_id": match_id, "from_tick": from_tick, "inputs": inputs}
        m.chunks.append(chunk)
        m.log_bytes += len(inputs)
        m.last_data = time.monotonic()
        m.first_data = m.first_data or m.last_data
        for viewer in list(m.viewers):
            if viewer in m.viewers:  # not cut off while an earlier one was sent to
                await self.send(viewer, chunk)
        return None

    def is_hidden(self, match_id: str) -> bool:
        """Whether a live match is hidden by any player's allow_watching setting (tournaments are never hidden)."""
        m = self.live.get(match_id)
        if m is None or m.always:
            return False
        return not all(self.allows_watching(uid) for uid in m.players)

    async def watch(self, uid: str, match_id: Any) -> None:
        m = self.live.get(match_id) if isinstance(match_id, str) else None
        if m is None:
            await self.send(uid, {"type": "spectate_end", "match_id": match_id, "reason": "not_live"})
            return
        if uid in m.players:
            await self.send(uid, {"type": "error", "message": "You are playing in that match."})
            return
        if self.is_hidden(match_id):
            await self.send(uid, {
                "type": "spectate_end",
                "match_id": match_id,
                "reason": "private",
                "message": "These players don't share this match.",
            })
            return
        if uid not in m.viewers and len(m.viewers) >= MAX_VIEWERS:
            await self.send(uid, {"type": "spectate_end", "match_id": match_id, "reason": "full"})
            return
        self.leave(uid)
        m.viewers.add(uid)
        self.watching[uid] = match_id
        await self.send(uid, self.start_message(match_id))
        for chunk in list(m.chunks):  # the backlog from tick 0; the viewer fast-forwards through it
            if uid not in m.viewers or self.live.get(match_id) is not m:
                return  # cut off, gone, or the match ended meanwhile
            await self.send(uid, chunk)

    def leave(self, uid: str) -> None:
        match_id = self.watching.pop(uid, None)
        if match_id in self.live:
            self.live[match_id].viewers.discard(uid)

    async def end(self, match_id: str | None, reason: str) -> None:
        m = self.live.pop(match_id or "", None)
        if m is None:
            return
        for viewer in m.viewers:
            self.watching.pop(viewer, None)
            await self.send(viewer, {"type": "spectate_end", "match_id": match_id, "reason": reason})

    async def drop_viewers(self, uid: str) -> None:
        """Disconnect viewers from non-tournament live matches of uid without disturbing the match."""
        for match_id, m in list(self.live.items()):
            if m.always or uid not in m.players:
                continue
            dropped, m.viewers = m.viewers, set()  # all are out before the first is told: nobody gets another input
            for viewer in dropped:
                self.watching.pop(viewer, None)
            for viewer in dropped:
                await self.send(viewer, {"type": "spectate_end", "match_id": match_id, "reason": "private"})

    def viewers(self, match_id: str) -> int:
        m = self.live.get(match_id)
        return len(m.viewers) if m else 0
