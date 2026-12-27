"""Tests for sloppi_server.day_report (compatible with pytest and unittest)."""
from __future__ import annotations

import contextlib
import hashlib
import io
import json
import shutil
import sqlite3
import subprocess
import sys
import tempfile
import time
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest import mock

from sloppi_server import day_report

AT = "@"  # the made-up addresses are put together here: the public export refuses anything that reads as an address
SLOPPI_DIR = Path(__file__).resolve().parents[1]
DAY_REPORT_PATH = SLOPPI_DIR / "sloppi_server" / "day_report.py"

SCHEMA_SQL = """
CREATE TABLE users (
    id TEXT PRIMARY KEY,
    tag TEXT NOT NULL,
    discr INTEGER NOT NULL,
    friend_code TEXT NOT NULL UNIQUE,
    email TEXT,
    password_hash TEXT NOT NULL,
    opt_in_replays INTEGER NOT NULL DEFAULT 0,
    opt_in_debug INTEGER NOT NULL DEFAULT 0,
    opt_in_replays_id TEXT NOT NULL DEFAULT '',
    opt_in_debug_id TEXT NOT NULL DEFAULT '',
    created_at REAL NOT NULL,
    deleted_at REAL
);
CREATE TABLE matches (
    id TEXT PRIMARY KEY,
    mode TEXT NOT NULL,
    p1_user_id TEXT NOT NULL,
    p2_user_id TEXT NOT NULL,
    build_id INTEGER NOT NULL,
    stage_kind INTEGER NOT NULL,
    status TEXT NOT NULL DEFAULT 'active',
    winner_user_id TEXT,
    created_at REAL NOT NULL,
    ended_at REAL,
    set_id TEXT,
    game_number INTEGER,
    room_id TEXT,
    player_count INTEGER NOT NULL DEFAULT 2,
    region TEXT NOT NULL DEFAULT 'global',
    ranked INTEGER NOT NULL DEFAULT 0
);
CREATE TABLE uploads (
    id TEXT PRIMARY KEY,
    match_id TEXT,
    user_id TEXT NOT NULL REFERENCES users(id) ON DELETE CASCADE,
    kind TEXT NOT NULL,
    storage_key TEXT NOT NULL,
    size_bytes INTEGER NOT NULL,
    sha256 TEXT NOT NULL,
    created_at REAL NOT NULL
);
"""


def _sha256_file(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def _create_sample_db(db_path: Path, now: float) -> list[str]:
    """Build a database with made-up players and matches; return forbidden strings."""
    conn = sqlite3.connect(str(db_path))
    conn.execute("PRAGMA journal_mode=WAL;")
    conn.executescript(SCHEMA_SQL)

    players = [
        ("usr-1111", "ALICE", 101, "ALICE#101", f"alice{AT}example.com", now - 7200, None),
        ("usr-2222", "BOB", 202, "BOB#202", f"bob{AT}example.com", now - 100000, None),
        ("usr-3333", "CAROL", 303, "CAROL#303", f"carol{AT}example.com", now - 3600, None),
        ("usr-4444", "DELETED", 404040, "DEL#404040", None, now - 200000, now - 50000),
    ]
    for uid, tag, discr, fc, email, created_at, deleted_at in players:
        conn.execute(
            "INSERT INTO users (id, tag, discr, friend_code, email, password_hash, created_at, deleted_at) "
            "VALUES (?, ?, ?, ?, ?, 'scrypt:fake', ?, ?)",
            (uid, tag, discr, fc, email, created_at, deleted_at),
        )

    matches = [
        # Recent verified ranked match with winner (build 100), duration 180s
        ("match-ok-1", "ranked", "usr-1111", "usr-2222", 100, 1, "verified", "usr-1111", now - 1000, now - 820, "set-alpha"),
        # Second game in same tournament set, duration 120s
        ("match-ok-2", "ranked", "usr-1111", "usr-2222", 100, 2, "verified", "usr-2222", now - 950, now - 830, "set-alpha"),
        # Recent disputed friendly match without winner (build 101), duration 200s
        ("match-disp-1", "friendly", "usr-1111", "usr-3333", 101, 2, "disputed", None, now - 900, now - 700, "set-beta"),
        # Recent verified draw without winner (build 101), duration 300s
        ("match-draw-1", "ranked", "usr-2222", "usr-3333", 101, 3, "verified", None, now - 800, now - 500, None),
        # Recent active match (<30m old, not stuck)
        ("match-fresh-active", "friendly", "usr-1111", "usr-2222", 102, 1, "active", None, now - 600, None, None),
        # Old match outside 24h window (completed) in an old set
        ("match-old-1", "ranked", "usr-1111", "usr-2222", 99, 1, "verified", "usr-2222", now - 100000, now - 99800, "set-old"),
    ]
    for mid, mode, p1, p2, build_id, stage, status, winner, c_at, e_at, set_id in matches:
        conn.execute(
            "INSERT INTO matches (id, mode, p1_user_id, p2_user_id, build_id, stage_kind, status, winner_user_id, created_at, ended_at, set_id) "
            "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)",
            (mid, mode, p1, p2, build_id, stage, status, winner, c_at, e_at, set_id),
        )

    uploads = [
        ("upl-1", "match-ok-1", "usr-1111", "replay", "replays/alice_secret_name.s64rec", 1024, "deadbeef01", now - 800),
        ("upl-2", "match-ok-2", "usr-2222", "replay", "replays/bob_secret_name.s64rec", 2048, "deadbeef02", now - 790),
        ("upl-3", "match-disp-1", "usr-3333", "debug", "debug/carol_crash_dump.bin", 512, "deadbeef03", now - 650),
    ]
    for uid_row, mid, user_id, kind, storage_key, size_bytes, sha, c_at in uploads:
        conn.execute(
            "INSERT INTO uploads (id, match_id, user_id, kind, storage_key, size_bytes, sha256, created_at) "
            "VALUES (?, ?, ?, ?, ?, ?, ?, ?)",
            (uid_row, mid, user_id, kind, storage_key, size_bytes, sha, c_at),
        )

    conn.commit()
    conn.close()

    return [
        "usr-1111", "usr-2222", "usr-3333", "usr-4444",
        "ALICE", "BOB", "CAROL",
        "ALICE#101", "BOB#202", "CAROL#303", "DEL#404040",
        f"alice{AT}example.com", f"bob{AT}example.com", f"carol{AT}example.com",
        "203.0.113.10", "2001:db8::1",
        "match-ok-1", "match-ok-2", "match-draw-1", "match-fresh-active", "match-old-1",
        "set-alpha", "set-beta", "set-old",
        "upl-1", "upl-2", "upl-3",
        "alice_secret_name.s64rec", "bob_secret_name.s64rec", "carol_crash_dump.bin",
        "deadbeef01", "deadbeef02", "deadbeef03",
    ]


class DayReportTests(unittest.TestCase):
    def test_counts_part2_redaction_and_readonly_bytes(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            db_path = Path(tmp) / "sloppi.db"
            now = time.time()
            forbidden = _create_sample_db(db_path, now)
            before_hash = _sha256_file(db_path)

            with mock.patch(
                "sloppi_server.day_report.shutil.disk_usage",
                return_value=SimpleNamespace(total=1000, used=500, free=500),
            ):
                report = day_report.collect_report(db_path, since_hours=24.0, now=now)

            self.assertEqual(report["accounts"], {"active": 3, "deleted": 1, "new": 2})
            self.assertEqual(report["matches"]["total"], 5)
            self.assertEqual(report["matches"]["by_mode"], {"friendly": 2, "ranked": 3})
            self.assertEqual(
                report["matches"]["by_status"],
                {"active": 1, "disputed": 1, "verified": 3},
            )
            self.assertEqual(
                report["matches"]["by_build_id"],
                {"100": 2, "101": 2, "102": 1},
            )
            self.assertEqual(report["matches"]["stuck_active"], {"count": 0, "new": 0, "ids": []})
            self.assertEqual(report["matches"]["out_of_step"], {"count": 1, "ids": ["match-disp-1"]})
            # The verified draw has a result, so it is not listed.
            self.assertEqual(report["matches"]["without_winner"], {"count": 1, "ids": ["match-disp-1"]})
            # Durations: [120, 180, 200, 300] -> median 190.0, longest 300.0
            self.assertEqual(
                report["matches"]["length_seconds"],
                {"completed_count": 4, "median": 190.0, "longest": 300.0},
            )
            self.assertEqual(
                report["uploads"],
                {
                    "total_count": 3,
                    "total_bytes": 3584,
                    "by_kind": {
                        "debug": {"count": 1, "size_bytes": 512},
                        "replay": {"count": 2, "size_bytes": 3072},
                    },
                },
            )
            self.assertEqual(report["tournament_sets_played"], 2)
            self.assertEqual(
                report["disk"],
                {"total_bytes": 1000, "free_bytes": 500, "free_percent": 50.0},
            )
            self.assertEqual(report["attention"], ["1 match(es) ended out of step or disputed"])

            text_out = day_report.format_text(report)
            json_out = json.dumps(report)
            for secret in forbidden:
                self.assertNotIn(secret, text_out)
                self.assertNotIn(secret, json_out)

            # Verify CLI module invocation and byte-for-byte unchanged DB
            expected_rc = 1  # the sample holds one disputed match
            proc = subprocess.run(
                [sys.executable, "-m", "sloppi_server.day_report", "--db", str(db_path), "--json"],
                cwd=SLOPPI_DIR,
                capture_output=True,
                text=True,
                check=False,
            )
            self.assertEqual(proc.returncode, expected_rc, proc.stderr)
            parsed = json.loads(proc.stdout)
            self.assertEqual(parsed["accounts"], {"active": 3, "deleted": 1, "new": 2})
            self.assertEqual(parsed["tournament_sets_played"], 2)
            self.assertEqual(_sha256_file(db_path), before_hash)

    def test_stuck_and_without_winner_cap_ten_and_stdin(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            db_path = Path(tmp) / "stuck.db"
            now = time.time()
            _create_sample_db(db_path, now)
            conn = sqlite3.connect(str(db_path))
            for i in range(12):
                conn.execute(
                    "INSERT INTO matches (id, mode, p1_user_id, p2_user_id, build_id, stage_kind, status, winner_user_id, created_at) "
                    "VALUES (?, 'ranked', 'usr-1111', 'usr-2222', 100, 1, 'active', NULL, ?)",
                    (f"stuck-{i:02d}", now - 3600 - i),
                )
                conn.execute(
                    "INSERT INTO matches (id, mode, p1_user_id, p2_user_id, build_id, stage_kind, status, winner_user_id, created_at, ended_at) "
                    "VALUES (?, 'friendly', 'usr-1111', 'usr-3333', 100, 1, 'desync', NULL, ?, ?)",
                    (f"nowin-{i:02d}", now - 500 - i, now - 400 - i),
                )
            conn.commit()
            conn.close()
            before_hash = _sha256_file(db_path)

            script_src = DAY_REPORT_PATH.read_text(encoding="utf-8")
            proc = subprocess.run(
                [sys.executable, "-", "--db", str(db_path)],
                input=script_src,
                capture_output=True,
                text=True,
                check=False,
            )
            self.assertEqual(proc.returncode, 1)
            self.assertIn("Stuck active matches (>30m): 12", proc.stdout)
            self.assertIn("Matches without winner: 13", proc.stdout)
            self.assertIn("ATTENTION:", proc.stdout)

            proc_json = subprocess.run(
                [sys.executable, "-", "--db", str(db_path), "--json"],
                input=script_src,
                capture_output=True,
                text=True,
                check=False,
            )
            self.assertEqual(proc_json.returncode, 1)
            data = json.loads(proc_json.stdout)
            self.assertEqual(data["matches"]["stuck_active"]["count"], 12)
            self.assertEqual(data["matches"]["stuck_active"]["new"], 12)
            self.assertEqual(len(data["matches"]["stuck_active"]["ids"]), 10)
            self.assertEqual(data["matches"]["without_winner"]["count"], 13)
            self.assertEqual(len(data["matches"]["without_winner"]["ids"]), 10)
            self.assertIn("ATTENTION:", proc_json.stderr)
            self.assertEqual(_sha256_file(db_path), before_hash)

    def test_low_disk_space_triggers_exit_one_and_empty_completed(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            db_path = Path(tmp) / "empty_matches.db"
            conn = sqlite3.connect(str(db_path))
            conn.executescript(SCHEMA_SQL)
            conn.commit()
            conn.close()

            with mock.patch(
                "sloppi_server.day_report.shutil.disk_usage",
                return_value=SimpleNamespace(total=1000, used=910, free=90),
            ):
                out_buf = io.StringIO()
                err_buf = io.StringIO()
                with contextlib.redirect_stdout(out_buf), contextlib.redirect_stderr(err_buf):
                    rc = day_report.main(["--db", str(db_path), "--json"])
                self.assertEqual(rc, 1)
                self.assertIn("ATTENTION: free disk space below 10%", err_buf.getvalue())
                self.assertTrue(json.loads(out_buf.getvalue())["needs_attention"])

                report = day_report.collect_report(db_path, since_hours=24.0)
                self.assertEqual(
                    report["matches"]["length_seconds"],
                    {"completed_count": 0, "median": None, "longest": None},
                )
                self.assertEqual(report["disk"]["free_percent"], 9.0)
                self.assertTrue(report["needs_attention"])
                self.assertTrue(any("10%" in msg for msg in report["attention"]))
                self.assertIn("n/a (n=0)", day_report.format_text(report))
                self.assertIn("ATTENTION: free disk space below 10%", day_report.format_text(report))

    def test_an_old_stuck_match_raises_no_alarm_and_each_one_is_new_once(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            db_path = Path(tmp) / "old.db"
            now = time.time()
            conn = sqlite3.connect(str(db_path))
            conn.executescript(SCHEMA_SQL)
            # One three days old, one that was 10 minutes old at the last report and one that is 10 minutes old now.
            for mid, age in (("old", 72 * 3600), ("since", 24 * 3600 + 600), ("fresh", 600)):
                conn.execute(
                    "INSERT INTO matches (id, mode, p1_user_id, p2_user_id, build_id, stage_kind, created_at) "
                    "VALUES (?, 'casual', 'a', 'b', 1, 6, ?)", (mid, now - age))
            conn.commit()
            conn.close()
            with mock.patch("sloppi_server.day_report.shutil.disk_usage",
                            return_value=SimpleNamespace(total=1000, used=500, free=500)):
                stuck = day_report.collect_report(db_path, now=now)["matches"]["stuck_active"]
                self.assertEqual(stuck, {"count": 2, "new": 1, "ids": ["since"]})
                later = day_report.collect_report(db_path, now=now + 24 * 3600)["matches"]["stuck_active"]
                self.assertEqual(later["ids"], ["fresh"])

    def test_since_window_filters_accounts_and_matches(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            db_path = Path(tmp) / "since.db"
            now = time.time()
            _create_sample_db(db_path, now)
            with mock.patch(
                "sloppi_server.day_report.shutil.disk_usage",
                return_value=SimpleNamespace(total=1000, used=500, free=500),
            ):
                # 12 minutes = 720s: only match-fresh-active (now-600)
                report = day_report.collect_report(db_path, since_hours=0.2, now=now)
            self.assertEqual(report["accounts"], {"active": 3, "deleted": 1, "new": 0})
            self.assertEqual(report["matches"]["total"], 1)
            self.assertEqual(report["tournament_sets_played"], 0)

    def test_works_while_wal_writer_is_open(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            db_path = Path(tmp) / "live.db"
            now = time.time()
            _create_sample_db(db_path, now)
            live_conn = sqlite3.connect(str(db_path))
            live_conn.execute("PRAGMA journal_mode=WAL;")
            live_conn.execute(
                "INSERT INTO matches (id, mode, p1_user_id, p2_user_id, build_id, stage_kind, status, winner_user_id, created_at) "
                "VALUES ('live-m1', 'ranked', 'usr-1111', 'usr-2222', 103, 1, 'active', NULL, ?)",
                (now - 60,),
            )
            live_conn.commit()
            try:
                proc = subprocess.run(
                    [sys.executable, "-m", "sloppi_server.day_report", "--db", str(db_path), "--json"],
                    cwd=SLOPPI_DIR,
                    capture_output=True,
                    text=True,
                    check=False,
                )
                data = json.loads(proc.stdout)
                self.assertEqual(data["matches"]["total"], 6)
            finally:
                live_conn.close()

class TestByPrograms(unittest.TestCase):
    """Which programs an out of step match was played on (the server's exact ids)."""

    NOW = 1_800_000_000.0
    WINDOWS, LINUX = 1850358775, 222

    def report(self, matches, rooms=(), columns=True):
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "sloppi.db"
            with contextlib.closing(sqlite3.connect(path)) as db, db:
                db.executescript(SCHEMA_SQL)
                if columns:
                    db.executescript("""
                        ALTER TABLE matches ADD COLUMN p1_exact_id INTEGER;
                        ALTER TABLE matches ADD COLUMN p2_exact_id INTEGER;
                        DROP TABLE IF EXISTS match_players;
                        CREATE TABLE match_players (match_id TEXT, slot INTEGER, user_id TEXT, exact_id INTEGER);
                    """)
                for i, (status, *ids) in enumerate(matches):
                    db.execute("INSERT INTO matches (id, mode, p1_user_id, p2_user_id, build_id, stage_kind, status, created_at) "
                               "VALUES (?, 'ranked', 'a', 'b', ?, 6, ?, ?)", (f"m{i}", self.WINDOWS, status, self.NOW - 60))
                    if columns:
                        db.execute("UPDATE matches SET p1_exact_id = ?, p2_exact_id = ? WHERE id = ?", (*ids, f"m{i}"))
                for match, ids in rooms:
                    db.executemany("INSERT INTO match_players VALUES (?, ?, 'x', ?)",
                                   [(match, slot, exact) for slot, exact in enumerate(ids)])
            return day_report.collect_report(path, now=self.NOW)

    def test_a_mismatch_stands_next_to_all_matches_of_the_same_programs(self):
        w, l = self.WINDOWS, self.LINUX
        report = self.report([("desync", w, l), ("verified", l, w), ("verified", w, w), ("disputed", w, w),
                              ("verified", w, w), ("desync", None, None), ("verified", l, l)])
        self.assertEqual(report["matches"]["by_programs"], [
            {"programs": [l, w], "matches": 2, "out_of_step": 1},
            {"programs": [w, w], "matches": 3, "out_of_step": 1},
        ])
        self.assertIn(f"  by programs (out of step of all): {l}+{w}: 1 of 2, {w}+{w}: 1 of 3", day_report.format_text(report))

    def test_a_room_counts_every_player(self):
        w, l = self.WINDOWS, self.LINUX
        report = self.report([("desync", w, w)], rooms=[("m0", [w, w, l, w])])
        self.assertEqual(report["matches"]["by_programs"], [{"programs": [l, w], "matches": 1, "out_of_step": 1}])

    def test_one_program_and_no_mismatch_says_nothing(self):
        report = self.report([("verified", self.WINDOWS, self.WINDOWS)])
        self.assertEqual(report["matches"]["by_programs"], [])
        self.assertNotIn("by programs", day_report.format_text(report))

    def test_a_database_from_before_the_columns_does_not_fail(self):
        report = self.report([("desync",)], columns=False)
        self.assertIsNone(report["matches"]["by_programs"])
        self.assertEqual(report["matches"]["out_of_step"]["count"], 1)
        self.assertNotIn("by programs", day_report.format_text(report))


if __name__ == "__main__":
    unittest.main()
