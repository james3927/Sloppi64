"""In-memory + serializable single-elimination tournament bracket manager."""
from __future__ import annotations

import math
import time
import uuid
from dataclasses import dataclass, field
from typing import Any


@dataclass
class BracketMatch:
    id: str
    round_num: int
    slot_index: int
    p1_code: str | None = None
    p2_code: str | None = None
    winner_code: str | None = None
    status: str = "pending"  # pending | ready | complete


@dataclass
class Tournament:
    id: str
    name: str
    creator_code: str
    max_players: int = 8
    status: str = "open"  # open | active | complete
    players: list[str] = field(default_factory=list)
    matches: list[BracketMatch] = field(default_factory=list)
    champion: str | None = None
    created_at: float = field(default_factory=time.time)

    def to_summary(self) -> dict[str, Any]:
        return {
            "id": self.id,
            "name": self.name,
            "creator": self.creator_code,
            "status": self.status,
            "player_count": len(self.players),
            "max_players": self.max_players,
            "champion": self.champion,
        }

    def to_detail(self) -> dict[str, Any]:
        out = self.to_summary()
        out["players"] = list(self.players)
        out["matches"] = [
            {
                "id": m.id,
                "round": m.round_num,
                "slot": m.slot_index,
                "p1": m.p1_code,
                "p2": m.p2_code,
                "winner": m.winner_code,
                "status": m.status,
            }
            for m in self.matches
        ]
        return out


class TournamentManager:
    def __init__(self) -> None:
        self.tournaments: dict[str, Tournament] = {}

    def create(self, name: str, creator_code: str, max_players: int = 8) -> Tournament:
        clean_name = name.strip()[:40]
        if len(clean_name) < 2:
            raise ValueError("Tournament name must be at least 2 characters.")
        size = max(2, min(32, max_players))
        tid = str(uuid.uuid4())[:8]
        t = Tournament(id=tid, name=clean_name, creator_code=creator_code, max_players=size)
        t.players.append(creator_code)
        self.tournaments[tid] = t
        return t

    def list_all(self) -> list[dict[str, Any]]:
        return [t.to_summary() for t in self.tournaments.values()]

    def get(self, tid: str) -> Tournament:
        t = self.tournaments.get(tid)
        if t is None:
            raise KeyError("Tournament not found.")
        return t

    def join(self, tid: str, player_code: str) -> Tournament:
        t = self.get(tid)
        if t.status != "open":
            raise ValueError("Tournament already started.")
        if player_code in t.players:
            return t
        if len(t.players) >= t.max_players:
            raise ValueError("Tournament is full.")
        t.players.append(player_code)
        return t

    def start(self, tid: str) -> Tournament:
        t = self.get(tid)
        if t.status != "open":
            raise ValueError("Tournament already started.")
        if len(t.players) < 2:
            raise ValueError("Need at least 2 players to start.")

        # Pad to next power of 2 with BYEs (None).
        bracket_size = 1 << math.ceil(math.log2(len(t.players)))
        rounds = int(math.log2(bracket_size))
        seeded: list[str | None] = list(t.players) + [None] * (bracket_size - len(t.players))

        t.matches.clear()
        for r in range(1, rounds + 1):
            count = bracket_size >> r
            for s in range(count):
                bm = BracketMatch(id=f"R{r}M{s + 1}", round_num=r, slot_index=s)
                if r == 1:
                    bm.p1_code = seeded[2 * s]
                    bm.p2_code = seeded[2 * s + 1]
                t.matches.append(bm)

        t.status = "active"
        self._resolve_byes_and_ready(t)
        return t

    def report_winner(self, tid: str, match_id: str, winner_code: str) -> Tournament:
        t = self.get(tid)
        if t.status != "active":
            raise ValueError("Tournament is not active.")
        bm = next((m for m in t.matches if m.id == match_id), None)
        if bm is None:
            raise KeyError("Bracket match not found.")
        if winner_code not in (bm.p1_code, bm.p2_code):
            raise ValueError("Winner must be one of the match participants.")

        bm.winner_code = winner_code
        bm.status = "complete"
        self._advance_winner(t, bm)
        self._resolve_byes_and_ready(t)
        return t

    def _advance_winner(self, t: Tournament, bm: BracketMatch) -> None:
        next_round = bm.round_num + 1
        next_slot = bm.slot_index // 2
        nxt = next((m for m in t.matches if m.round_num == next_round and m.slot_index == next_slot), None)
        if nxt is None:
            t.champion = bm.winner_code
            t.status = "complete"
            return
        if bm.slot_index % 2 == 0:
            nxt.p1_code = bm.winner_code
        else:
            nxt.p2_code = bm.winner_code

    def _resolve_byes_and_ready(self, t: Tournament) -> None:
        changed = True
        while changed:
            changed = False
            for m in t.matches:
                if m.status == "complete":
                    continue
                if m.round_num == 1 and m.p1_code is not None and m.p2_code is None:
                    m.winner_code = m.p1_code
                    m.status = "complete"
                    self._advance_winner(t, m)
                    changed = True
                elif m.round_num == 1 and m.p2_code is not None and m.p1_code is None:
                    m.winner_code = m.p2_code
                    m.status = "complete"
                    self._advance_winner(t, m)
                    changed = True
                elif m.p1_code is not None and m.p2_code is not None and m.status != "ready":
                    m.status = "ready"
                    changed = True
