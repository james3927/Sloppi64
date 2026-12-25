"""Daily Discord leaderboard summary: top 10 and what changed since the last post."""
from __future__ import annotations

import asyncio
import json
import logging
import sqlite3
import time
from datetime import datetime, timedelta
from typing import Any
from zoneinfo import ZoneInfo

from .discord_ping import QueuePing, escape

log = logging.getLogger("sloppi.discord")
TOP = 10


def init_schema(conn: sqlite3.Connection) -> None:
    conn.execute("CREATE TABLE IF NOT EXISTS leaderboard_snapshots (taken_at REAL PRIMARY KEY, data TEXT NOT NULL)")
    conn.commit()


def snapshot(conn: sqlite3.Connection) -> list[dict[str, Any]]:
    """Every ranked player, best first: {id, name, rating}."""
    rows = conn.execute(
        "SELECT u.id, u.tag || '#' || u.discr AS name, r.rating FROM ratings r JOIN users u ON u.id = r.user_id "
        "WHERE r.mode = 'ranked' AND u.deleted_at IS NULL AND r.wins + r.losses > 0 "
        "ORDER BY r.rating DESC, r.wins DESC"
    ).fetchall()
    return [{"id": r["id"], "name": r["name"], "rating": round(r["rating"])} for r in rows]


def last_snapshot(conn: sqlite3.Connection) -> tuple[float, list[dict[str, Any]]] | None:
    row = conn.execute("SELECT taken_at, data FROM leaderboard_snapshots ORDER BY taken_at DESC LIMIT 1").fetchone()
    return (row["taken_at"], json.loads(row["data"])) if row else None


def ranked_matches(conn: sqlite3.Connection, since: float, until: float) -> int:
    return conn.execute(
        "SELECT COUNT(*) FROM matches WHERE mode = 'ranked' AND status = 'verified' AND ended_at > ? AND ended_at <= ?",
        (since, until),
    ).fetchone()[0]


def diff(prev: list[dict[str, Any]] | None, cur: list[dict[str, Any]], matches: int) -> dict[str, Any] | None:
    """What the post says, or None on a day with no ranked matches."""
    if matches == 0 or not cur:
        return None
    before = {p["id"]: i + 1 for i, p in enumerate(prev or [])}
    top = []
    for i, p in enumerate(cur[:TOP]):
        was = before.get(p["id"])
        top.append({"rank": i + 1, "name": p["name"], "rating": p["rating"], "move": None if was is None else was - (i + 1)})
    new = [p["name"] for p in cur if p["id"] not in before] if prev is not None else []
    return {"top": top, "new": new, "matches": matches}


def message(d: dict[str, Any]) -> str:
    lines = [f"**Sloppi64 ranked: daily summary** ({d['matches']} ranked match{'es' if d['matches'] != 1 else ''} today)"]
    for p in d["top"]:
        m = p["move"]
        move = "new" if m is None else ("=" if m == 0 else (f"▲{m}" if m > 0 else f"▼{-m}"))
        lines.append(f"{p['rank']}. {escape(p['name'])} {p['rating']} ({move})")
    if d["new"]:
        lines.append("New players: " + ", ".join(escape(n) for n in d["new"]))
    return "\n".join(lines)


def next_post(now: datetime, at: str, tz: ZoneInfo) -> datetime:
    hh, mm = (int(x) for x in at.split(":"))
    local = now.astimezone(tz)
    target = local.replace(hour=hh, minute=mm, second=0, microsecond=0)
    return target if target > local else (target + timedelta(days=1)).replace(hour=hh, minute=mm)


async def run_once(conn: sqlite3.Connection, ping: QueuePing, now: float | None = None) -> bool:
    """Snapshot, post if there were ranked matches since the last snapshot, keep the snapshot. True if posted."""
    now = time.time() if now is None else now
    last = last_snapshot(conn)
    since = last[0] if last else now - 86400
    cur = snapshot(conn)
    d = diff(last[1] if last else None, cur, ranked_matches(conn, since, now))
    if d is not None:
        await ping.post({"content": message(d), "allowed_mentions": {"parse": []}})
    with conn:
        conn.execute("INSERT OR REPLACE INTO leaderboard_snapshots (taken_at, data) VALUES (?, ?)", (now, json.dumps(cur)))
        conn.execute("DELETE FROM leaderboard_snapshots WHERE taken_at < ?", (now - 30 * 86400,))
    return d is not None


async def daily(conn: sqlite3.Connection, ping: QueuePing, at: str, tz_name: str) -> None:
    tz = ZoneInfo(tz_name)
    while True:
        now = datetime.now(tz)
        await asyncio.sleep((next_post(now, at, tz) - now).total_seconds())
        try:
            await run_once(conn, ping)
        except Exception:  # A bad day must not stop tomorrow's post.
            log.exception("Discord leaderboard summary failed")
