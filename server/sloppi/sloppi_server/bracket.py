"""Bracket view for tournament admins: a read-only snapshot of every set in an imported event.

`startgg_sets` is the play queue (only playable sets between linked players). This module keeps a separate snapshot
of every set start.gg returns, with its phase, pool and round, so the admin portal can draw pools and brackets.
Sloppi's own live state (games in progress, verified scores) is laid over it when the page is drawn.
"""
from __future__ import annotations

import sqlite3
import time
from typing import Any

from fastapi import Depends, FastAPI

SCHEMA = """
CREATE TABLE IF NOT EXISTS bracket_sets (
    event_id TEXT NOT NULL REFERENCES startgg_events(id) ON DELETE CASCADE,
    set_id TEXT NOT NULL,
    phase_id TEXT NOT NULL, phase_name TEXT NOT NULL, phase_order INTEGER NOT NULL,
    pool_id TEXT NOT NULL, pool TEXT NOT NULL,
    round INTEGER NOT NULL, round_text TEXT NOT NULL, identifier TEXT NOT NULL,
    tag1 TEXT, tag2 TEXT, score1 INTEGER, score2 INTEGER, winner_slot INTEGER,
    state INTEGER NOT NULL,
    PRIMARY KEY (event_id, set_id)
);
CREATE INDEX IF NOT EXISTS bracket_by_pool ON bracket_sets(event_id, pool_id);
"""

# start.gg set states: 1 not started, 2 in progress, 3 completed, 6 called, 7 queued.
STATE_TEXT = {1: "Waiting", 2: "Live", 3: "Done", 6: "Called", 7: "Queued"}


def parse_bracket_node(node: dict) -> dict | None:
    """Every set with an id and a pool; empty slots stay empty (TBD). Never raises on odd shapes."""
    try:
        group = node.get("phaseGroup") or {}
        phase = group.get("phase") or {}
        if not node.get("id") or not group.get("id"):
            return None
        data = dict(set_id=str(node["id"]), state=int(node.get("state") or 1),
                    round_text=node.get("fullRoundText") or "", round=int(node.get("round") or 0),
                    identifier=str(node.get("identifier") or ""),
                    phase_id=str(phase.get("id") or group["id"]), phase_name=phase.get("name") or "Bracket",
                    phase_order=int(phase.get("phaseOrder") or 0),
                    pool_id=str(group["id"]), pool=str(group.get("displayIdentifier") or ""),
                    winner_slot=None)
        slots = (node.get("slots") or [None, None])[:2]
        slots += [None] * (2 - len(slots))
        winner = node.get("winnerId")
        for i, slot in enumerate(slots, 1):
            slot = slot or {}
            entrant = slot.get("entrant") or {}
            people = entrant.get("participants") or []
            player = ((people[0] or {}).get("player") or {}) if people else {}
            data[f"tag{i}"] = entrant.get("name") or player.get("gamerTag")
            score = (((slot.get("standing") or {}).get("stats") or {}).get("score") or {}).get("value")
            data[f"score{i}"] = int(score) if isinstance(score, (int, float)) and score >= 0 else None
            if winner is not None and entrant.get("id") is not None and str(entrant["id"]) == str(winner):
                data["winner_slot"] = i - 1
        return data
    except (TypeError, ValueError, AttributeError, IndexError):
        return None


def save_bracket(conn: sqlite3.Connection, event_id: str, sets: list[dict]) -> None:
    """Replace the event's snapshot. Call inside the sync transaction, only with a complete snapshot."""
    conn.execute("DELETE FROM bracket_sets WHERE event_id=?", (event_id,))
    conn.executemany("""
        INSERT OR REPLACE INTO bracket_sets (event_id, set_id, phase_id, phase_name, phase_order, pool_id, pool, round,
            round_text, identifier, tag1, tag2, score1, score2, winner_slot, state)
        VALUES (:event_id, :set_id, :phase_id, :phase_name, :phase_order, :pool_id, :pool, :round, :round_text,
            :identifier, :tag1, :tag2, :score1, :score2, :winner_slot, :state)
    """, [dict(s, event_id=event_id) for s in sets])


def pools(conn: sqlite3.Connection, event_id: str) -> list[dict[str, Any]]:
    """Phases and pools in bracket order, with how many sets each has and how many are live."""
    return [dict(r) for r in conn.execute("""
        SELECT b.phase_name, b.pool_id, b.pool, COUNT(*) AS sets,
               SUM(b.state = 2 OR s.status = 'in_progress') AS live, SUM(b.state = 3 OR s.status = 'complete') AS done
        FROM bracket_sets b LEFT JOIN startgg_sets s ON s.set_id = b.set_id AND s.event_id = b.event_id
        WHERE b.event_id = ? GROUP BY b.pool_id ORDER BY MIN(b.phase_order), b.phase_name, b.pool
    """, (event_id,))]


def _overlay(row: sqlite3.Row) -> dict[str, Any]:
    """Prefer Sloppi's own live state for sets played here: it is ahead of start.gg until the report lands."""
    d = dict(row)
    local, scores = d.pop("local"), (d.pop("local1"), d.pop("local2"))
    if local in ("in_progress", "complete", "needs_to"):
        d["score1"], d["score2"] = scores
    if d["live"] or local == "in_progress":
        d["status"] = "Live"
    elif local == "needs_to":
        d["status"] = "Needs TO"
    elif local == "complete":
        d["status"] = "Done"
    else:
        d["status"] = STATE_TEXT.get(d["state"], "Waiting")
    return d


_SETS = """
    SELECT b.*, s.status AS local, s.score1 AS local1, s.score2 AS local2,
           EXISTS (SELECT 1 FROM matches m WHERE m.set_id = b.set_id AND m.status = 'active') AS live,
           (SELECT COUNT(*) FROM matches m WHERE m.set_id = b.set_id) AS games
    FROM bracket_sets b LEFT JOIN startgg_sets s ON s.set_id = b.set_id AND s.event_id = b.event_id
    WHERE b.event_id = ?
"""


def pool_rounds(conn: sqlite3.Connection, event_id: str, pool_id: str) -> dict[str, list[tuple[str, list[dict]]]]:
    """{"winners": [(round_text, sets)], "losers": [...]} for one pool, rounds in play order."""
    rows = [_overlay(r) for r in conn.execute(_SETS + " AND b.pool_id = ? ORDER BY b.round, b.identifier", (event_id, pool_id))]
    sides: dict[str, dict[int, list[dict]]] = {"winners": {}, "losers": {}}
    for r in rows:
        sides["losers" if r["round"] < 0 else "winners"].setdefault(abs(r["round"]), []).append(r)
    out = {}
    for side, rounds in sides.items():
        out[side] = [(sets[0]["round_text"] or f"Round {n}", sorted(sets, key=lambda s: (len(s["identifier"]), s["identifier"])))
                     for n, sets in sorted(rounds.items())]
    return out


def set_detail(conn: sqlite3.Connection, event_id: str, set_id: str) -> tuple[dict, list[dict]] | None:
    row = conn.execute(_SETS + " AND b.set_id = ?", (event_id, set_id)).fetchone()
    if not row:
        return None
    games = [dict(g) for g in conn.execute("""
        SELECT m.id, m.game_number, m.status, m.stage_kind, m.created_at, m.ended_at,
               CASE WHEN m.winner_user_id IS NULL THEN NULL WHEN m.winner_user_id = m.p1_user_id THEN 0 ELSE 1 END
                   AS winner_slot
        FROM matches m WHERE m.set_id = ? ORDER BY m.game_number, m.created_at
    """, (set_id,))]
    return _overlay(row), games


def install_routes(app: FastAPI, require_user) -> None:
    db, api = app.state.db, app.state.startgg

    @app.get("/v1/startgg/events/{event_id}/bracket")
    def bracket_api(event_id: str, user=Depends(require_user)) -> dict[str, Any]:
        api.owned(event_id, user["id"])  # 404 unless this user imported the event
        out = []
        for p in pools(db.conn, event_id):
            out.append(dict(p, rounds=pool_rounds(db.conn, event_id, p["pool_id"])))
        return {"pools": out, "as_of": time.time()}
