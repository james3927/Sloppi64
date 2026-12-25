"""Daily Discord ranked summary."""
import asyncio
import json
from datetime import datetime
from zoneinfo import ZoneInfo

import httpx

from sloppi_server import discord_digest as dd
from sloppi_server.db import Database
from sloppi_server.discord_ping import QueuePing

DAY = 86400.0


def setup(tmp_path):
    db = Database(tmp_path / "sloppi.db")
    dd.init_schema(db.conn)
    return db


def rate(db, uid, rating, games=1):
    with db.conn:
        db.conn.execute("INSERT OR REPLACE INTO ratings (user_id, mode, rating, wins, losses, updated_at) "
                        "VALUES (?, 'ranked', ?, ?, 0, 0)", (uid, rating, games))


def match(db, a, b, ended_at, mode="ranked", status="verified"):
    with db.conn:
        db.conn.execute("INSERT INTO matches (id, mode, p1_user_id, p2_user_id, build_id, stage_kind, status, "
                        "winner_user_id, created_at, ended_at) VALUES (?, ?, ?, ?, 1, 6, ?, ?, ?, ?)",
                        (f"m{ended_at}{a}", mode, a, b, status, a, ended_at - 60, ended_at))


def fake_hook():
    posts = []

    def handler(request):
        posts.append(json.loads(request.read()))
        return httpx.Response(204)

    return QueuePing("https://discord.example/hook", transport=httpx.MockTransport(handler)), posts


def test_two_snapshots_give_the_expected_diff(tmp_path):
    db = setup(tmp_path)
    a, b, c = (db.create_user(t, "supersecret1")["id"] for t in ("ALPHA", "BRAVO", "CHARLIE"))
    rate(db, a, 1600)
    rate(db, b, 1550)
    day1 = dd.snapshot(db.conn)
    rate(db, b, 1650)  # BRAVO overtakes ALPHA
    rate(db, c, 1500)  # CHARLIE plays a first ranked game
    day2 = dd.snapshot(db.conn)
    d = dd.diff(day1, day2, matches=3)
    names = [p["name"].split("#")[0] for p in d["top"]]
    assert names == ["BRAVO", "ALPHA", "CHARLIE"]
    assert [p["move"] for p in d["top"]] == [1, -1, None]
    assert [n.split("#")[0] for n in d["new"]] == ["CHARLIE"] and d["matches"] == 3
    text = dd.message(d)
    assert "3 ranked matches today" in text and "▲1" in text and "▼1" in text and "(new)" in text


def test_empty_day_sends_no_post(tmp_path):
    db = setup(tmp_path)
    a, b = (db.create_user(t, "supersecret1")["id"] for t in ("ALPHA", "BRAVO"))
    rate(db, a, 1600)
    rate(db, b, 1400)
    ping, posts = fake_hook()
    t0 = 1_000_000.0
    match(db, a, b, t0 - 100)
    assert asyncio.run(dd.run_once(db.conn, ping, now=t0)) is True and len(posts) == 1
    # Next day: only an unranked game and an unverified ranked one: no post, snapshot still kept.
    match(db, a, b, t0 + 100, mode="unranked")
    match(db, b, a, t0 + 200, status="desync")
    assert asyncio.run(dd.run_once(db.conn, ping, now=t0 + DAY)) is False and len(posts) == 1
    assert dd.last_snapshot(db.conn)[0] == t0 + DAY
    # Day after: one ranked game counts once.
    match(db, a, b, t0 + DAY + 100)
    assert asyncio.run(dd.run_once(db.conn, ping, now=t0 + 2 * DAY)) is True
    assert "1 ranked match today" in posts[-1]["content"] and posts[-1]["allowed_mentions"] == {"parse": []}
    asyncio.run(ping.aclose())
    db.close()


def test_post_time_is_local_evening():
    london = ZoneInfo("Europe/London")
    before = datetime(2026, 7, 1, 12, 0, tzinfo=london)
    after = datetime(2026, 12, 21, 21, 0, tzinfo=london)
    assert dd.next_post(before, "20:00", london) == datetime(2026, 7, 1, 20, 0, tzinfo=london)
    assert dd.next_post(after, "20:00", london) == datetime(2026, 12, 22, 20, 0, tzinfo=london)
