"""Bracket cache and verified game transitions. Slot zero is always entrant one."""
from __future__ import annotations

import json
import sqlite3
import time
from typing import Any

REPORT_GRACE = 90
# Closed beta: the game always plays 4 stocks and 8 minutes, and nothing sends an
# event's ruleset to it. Events keep their stored ruleset for later, but every
# game is timed as 8 minutes, even one imported earlier with other values.
BETA_STOCKS = 4
BETA_MINUTES = 8
GAME_SECONDS = BETA_MINUTES * 60
PLAYABLE_STATES = (1, 2, 6)

SET_QUERY = """
    SELECT s.*, e.name AS event_name, e.ruleset, e.importer_id,
           a.user_id AS p1, b.user_id AS p2,
           EXISTS(SELECT 1 FROM matches m WHERE m.set_id=s.set_id AND m.status='active') AS active
    FROM startgg_sets s JOIN startgg_events e ON e.id=s.event_id
    LEFT JOIN startgg_links a ON a.startgg_user_id=s.user1
    LEFT JOIN startgg_links b ON b.startgg_user_id=s.user2
"""


class BracketSet:
    def __init__(self, row: sqlite3.Row):
        self.row = row
        self.set_id = self.row["set_id"]
        self.rules = json.loads(self.row["ruleset"])
        self.players = (self.row["p1"], self.row["p2"])
        self.tags = (self.row["tag1"], self.row["tag2"])
        self.scores = [self.row["score1"], self.row["score2"]]
        self.game = sum(self.scores) + 1
        self.picker = self.row["stage_picker"]
        self.status = self.row["status"]

    def score(self, slot: int) -> list[int]:
        return self.scores if slot == 0 else self.scores[::-1]

    def stage_picker(self, slot: int) -> str | None:
        if self.picker is None:
            return None
        return "me" if self.picker == slot else "opponent"

    def pairing(self, slot: int) -> dict:
        return dict(set_id=self.set_id, game_number=self.game, best_of=self.rules["best_of"],
                    event_name=self.row["event_name"], round_text=self.row["round_text"],
                    score=self.score(slot), stage_kinds=self.rules["stage_kinds"],
                    stage_picker=self.stage_picker(slot))

    def update(self, slot: int, *, banner: bool = False) -> dict:
        msg = dict(type="set_update", set_id=self.set_id, score=self.score(slot),
                   next_game=self.game if self.status == "in_progress" else None,
                   stage_picker=self.stage_picker(slot), status=self.status, reported=bool(self.row["reported"]))
        if banner:
            msg.update(event_name=self.row["event_name"], round_text=self.row["round_text"])
        return msg


def get_set(conn: sqlite3.Connection, set_id: str) -> BracketSet | None:
    row = conn.execute(SET_QUERY + " WHERE s.set_id=?", (set_id,)).fetchone()
    return BracketSet(row) if row else None


def player_sets(conn: sqlite3.Connection, uid: str) -> list[BracketSet]:
    return [BracketSet(row) for row in conn.execute(
        SET_QUERY + " WHERE a.user_id=? OR b.user_id=? ORDER BY s.status='complete', s.rowid", (uid, uid)
    )]


def needs_to(conn: sqlite3.Connection, set_id: str, reason: str) -> None:
    """Called within the caller's transaction. Late reports cannot reopen a game."""
    conn.execute(
        "UPDATE startgg_sets SET status='needs_to', last_error=?, stage_picker=NULL WHERE set_id=? AND reported=0",
        (reason, set_id),
    )
    conn.execute(
        "UPDATE matches SET status='disputed', ended_at=? WHERE set_id=? AND status='active'",
        (time.time(), set_id),
    )


def overdue(conn: sqlite3.Connection, now: float) -> list[str]:
    # A single report starts a short grace period. With zero reports, allow
    # the beta game length (8 minutes) plus time to connect and submit results.
    rows = conn.execute("""
        SELECT m.set_id, m.created_at, MIN(r.reported_at) AS first_report
        FROM matches m JOIN startgg_sets s ON s.set_id=m.set_id
        LEFT JOIN match_reports r ON r.match_id=m.id
        WHERE m.status='active' GROUP BY m.id
    """)
    return [r["set_id"] for r in rows if now >= REPORT_GRACE + (
        r["first_report"] if r["first_report"] is not None
        else r["created_at"] + GAME_SECONDS
    )]


def finish_game(conn: sqlite3.Connection, match: sqlite3.Row, reports: list[sqlite3.Row],
                agree: bool, now: float) -> dict[str, Any]:
    set_id = match["set_id"]
    result = dict(match_id=match["id"], set_id=set_id)
    first = reports[0]
    slot = first["winner_slot"]
    bracket = get_set(conn, set_id)
    first_at = min(r["reported_at"] for r in reports)
    game_end = match["created_at"] + GAME_SECONDS
    reason = None
    if now >= first_at + REPORT_GRACE or first_at >= game_end + REPORT_GRACE:
        reason = "Missing game reports"
    elif any(r["end_reason"] == "disconnect" for r in reports):
        reason = "Player disconnected"
    elif any(r["end_reason"] == "desync" for r in reports):
        reason = "Game desynchronized"
    elif len(reports) < 2:
        return {"match_id": match["id"], "status": "pending_opponent"}
    elif not agree or any(first[k] != reports[1][k] for k in ("end_reason", "final_tick", "stocks_p1", "stocks_p2")):
        reason = "Game reports disagree"
    elif slot == -1:
        reason = "Game ended without a winner"

    if not reason and (bracket.game != match["game_number"] or bracket.status != "in_progress"
                       or bracket.players != (match["p1_user_id"], match["p2_user_id"])):
        reason = "Set or linked players changed"
    if reason:
        needs_to(conn, set_id, reason)
        return dict(result, status="disputed", winner_user_id=None)

    winner = bracket.players[slot]
    conn.execute("UPDATE matches SET status='verified', winner_user_id=?, ended_at=? WHERE id=?",
                 (winner, now, match["id"]))
    bracket.scores[slot] += 1
    won = bracket.scores[slot] >= (bracket.rules["best_of"] + 1) // 2
    conn.execute(
        "UPDATE startgg_sets SET score1=?, score2=?, stage_picker=?, status=? WHERE set_id=?",
        (*bracket.scores, None if won else 1 - slot, "complete" if won else "in_progress", set_id),
    )
    return dict(result, status="verified", winner_user_id=winner)


def game_data(conn: sqlite3.Connection, bracket: BracketSet) -> list[dict]:
    games = []
    for game in conn.execute("""
        SELECT m.game_number, r.winner_slot, r.stocks_p1, r.stocks_p2
        FROM matches m JOIN match_reports r ON m.id=r.match_id AND r.user_id=m.p1_user_id
        WHERE m.set_id=? AND m.status='verified' AND m.winner_user_id IS NOT NULL ORDER BY m.game_number
    """, (bracket.set_id,)):
        entrant = "entrant1" if game["winner_slot"] == 0 else "entrant2"
        games.append(dict(gameNum=game["game_number"], winnerId=bracket.row[entrant],
                          entrant1Score=game["stocks_p1"], entrant2Score=game["stocks_p2"]))
    return games


def parse_set(node: dict) -> dict | None:
    """Skip byes, teams, anonymous slots and rounds awaiting advancement."""
    slots = node.get("slots") or []
    if len(slots) != 2 or not node.get("id"):
        return None
    data = dict(set_id=str(node["id"]), state=int(node["state"]), round_text=node.get("fullRoundText") or "")
    for i, slot in enumerate(slots, 1):
        entrant = (slot or {}).get("entrant") or {}
        people = entrant.get("participants") or []
        if len(people) != 1 or not entrant.get("id"):
            return None
        person = people[0] or {}
        uid = (person.get("user") or {}).get("id")
        if not uid:
            return None
        data[f"entrant{i}"] = int(entrant["id"])
        data[f"user{i}"] = int(uid)
        data[f"tag{i}"] = (person.get("player") or {}).get("gamerTag") or str(uid)
    if data["user1"] == data["user2"] or data["entrant1"] == data["entrant2"]:
        return None
    return data


def cache_sets(conn: sqlite3.Connection, event_id: str, snapshot: dict[str, dict]) -> list[str]:
    """Reconcile only a full snapshot. Never replace a running game's slot identities."""
    changed = []
    for old in conn.execute("SELECT * FROM startgg_sets WHERE event_id=?", (event_id,)).fetchall():
        sid = old["set_id"]
        new = snapshot.pop(sid, None)
        same = new and all(old[k] == new[k] for k in ("entrant1", "entrant2", "user1", "user2"))
        if same:
            conn.execute("UPDATE startgg_sets SET state=:state, round_text=:round_text, tag1=:tag1, tag2=:tag2 "
                         "WHERE set_id=:set_id", new)
            if new["state"] in PLAYABLE_STATES:
                continue
        if old["status"] == "in_progress":
            needs_to(conn, sid, "Bracket changed during play")
            changed.append(sid)
        elif old["status"] == "callable":
            conn.execute("DELETE FROM startgg_sets WHERE set_id=?", (sid,))
            changed.append(sid)
            if new:
                snapshot[sid] = new

    for new in snapshot.values():
        if new["state"] in PLAYABLE_STATES:
            conn.execute("""
                INSERT INTO startgg_sets(set_id,event_id,entrant1,entrant2,user1,user2,tag1,tag2,round_text,state)
                VALUES(:set_id,:event_id,:entrant1,:entrant2,:user1,:user2,:tag1,:tag2,:round_text,:state)
            """, dict(new, event_id=event_id))
    return changed
