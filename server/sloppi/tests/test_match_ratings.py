"""Rating eligibility survives database upgrades, late reports and retries."""
from contextlib import closing

import pytest

from sloppi_server.db import Database


def ratings(db):
    return db.conn.execute("SELECT * FROM ratings ORDER BY user_id, mode").fetchall()


def submit(db, mid, uid, slot, digest="abcd1234"):
    return db.submit_result(mid, uid, slot, "time", 7200, digest, 1, 1)["status"]


@pytest.mark.parametrize("mode", ["ranked", "unranked", "direct", "friendly"])
def test_pending_match_upgrade_and_late_result(tmp_path, mode):
    path = tmp_path / "legacy.db"
    with closing(Database(path)) as db:
        a, b = (db.create_user(tag, "password123")["id"] for tag in ("ONE", "TWO"))
        mid = db.create_match(mode, a, b, 1001, 6)
        assert submit(db, mid, a, 0) == "pending_opponent"
        # Reproduce pre-G3 data with an existing ranked record and a legacy-only player.
        with db.conn:
            db.conn.execute("UPDATE ratings SET wins=3, rating=1650 WHERE user_id=?", (a,))
            db.conn.execute("UPDATE ratings SET mode='unranked', wins=4 WHERE user_id=?", (b,))
            db.conn.execute("ALTER TABLE matches DROP COLUMN ranked")

    with closing(Database(path)) as db:
        row = db.conn.execute("SELECT ranked, status FROM matches WHERE id=?", (mid,)).fetchone()
        assert tuple(row) == (int(mode == "ranked"), "active")
        before = ratings(db)
        assert len(before) == 3
        assert [r["wins"] for r in before if r["mode"] == "unranked"] == [4]
        assert submit(db, mid, b, 0) == "verified"
        after = ratings(db)
        if mode == "ranked":
            board = db.get_leaderboard("ranked")
            assert board[0]["wins"] == 4 and board[0]["rating"] > 1650
            assert board[1]["losses"] == 1 and board[1]["rating"] < 1500
        else:
            assert after == before

    with closing(Database(path)) as db:
        assert submit(db, mid, b, 1) == "verified"
        assert ratings(db) == after
        assert db.conn.execute("SELECT COUNT(*) FROM match_reports").fetchone()[0] == 2


def test_draws_disputes_and_persisted_eligibility(tmp_path):
    with closing(Database(tmp_path / "matches.db")) as db:
        a, b = (db.create_user(tag, "password123")["id"] for tag in ("ONE", "TWO"))
        initial = ratings(db)
        for mode in ("direct", "unranked", "friendly"):
            mid = db.create_match(mode, a, b, 1, 6)
            assert submit(db, mid, a, -1) == "pending_opponent"
            assert submit(db, mid, b, -1) == "verified"
            assert ratings(db) == initial

        disputed = db.create_match("ranked", a, b, 1, 6)
        assert submit(db, disputed, a, 1) == "pending_opponent"
        assert submit(db, disputed, b, 1, "ffffffff") == "disputed"
        assert ratings(db) == initial

        # Even a ranked queue label cannot override a stored exemption.
        exempt = db.create_match("ranked", a, b, 1, 6)
        with db.conn:
            db.conn.execute("UPDATE matches SET ranked=0 WHERE id=?", (exempt,))
        assert submit(db, exempt, a, 1) == "pending_opponent"
        assert submit(db, exempt, b, 1) == "verified"
        assert ratings(db) == initial

        draw = db.create_match("ranked", a, b, 1, 6)
        assert submit(db, draw, a, -1) == "pending_opponent"
        assert submit(db, draw, b, -1) == "verified"
        for row in ratings(db):
            assert row["rd"] < 350 and row["wins"] == row["losses"] == 0
