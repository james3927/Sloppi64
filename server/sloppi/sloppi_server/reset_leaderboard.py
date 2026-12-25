"""Leaderboard and account clean-up. It does only what the flags ask for.

--reset-ratings puts EVERY player's rating back to a fresh account's (1500 / 350 / 0.06, 0-0). Deleting accounts or match
history leaves the other players' ratings alone (before 22 Dec 2026 every --apply reset the whole ladder).

Dry run by default: prints what would change and writes nothing. ``--apply`` first takes an online SQLite backup into
``--backup-dir`` and checks it, then makes all changes in one transaction. Inside the server container:

    python -m sloppi_server.reset_leaderboard                       # dry run
    python -m sloppi_server.reset_leaderboard --reset-ratings --apply --backup-dir /var/lib/sloppi/backups
    ... --matches                     # also delete match history (matches, reports, players, netcode queue)
    ... --delete-account TEST#123     # also delete named accounts, as the account page does (repeatable)
    ... --list-test-accounts          # print accounts whose tag looks like a test account, then stop
    ... --delete-shared-password-accounts   # also delete every account made by an old game build (shared password)
    ... --delete-all-accounts         # also delete every account

The leaderboard and account pages read only the ratings table; match history is not shown anywhere, so ``--matches``
is optional.
"""
from __future__ import annotations

import argparse
import os
import re
import sqlite3
import sys
import time
from pathlib import Path

from .db import SHARED_GAME_PASSWORD, Database, verify_password

FRESH = {"rating": 1500.0, "rd": 350.0, "volatility": 0.06, "wins": 0, "losses": 0}
MATCH_TABLES = ("telemetry_queue", "match_reports", "match_players", "matches")
TEST_TAG = re.compile(r"TEST|E2E|^D7|^BOT|^QA", re.I)


def default_db() -> Path:
    data = Path(os.getenv("SLOPPI_DATA_DIR", "./data"))
    return Path(os.getenv("SLOPPI_DB_PATH", str(data / "sloppi.db")))


def _count(conn: sqlite3.Connection, table: str) -> int:
    try:
        return conn.execute(f"SELECT COUNT(*) FROM {table}").fetchone()[0]
    except sqlite3.OperationalError:  # table absent on an older schema
        return 0


def plan(db: Database, matches: bool, codes: list[str]) -> dict:
    conn = db.conn
    changed = conn.execute(
        "SELECT r.mode, COUNT(*) AS n FROM ratings r WHERE rating != ? OR rd != ? OR volatility != ? OR wins != 0 "
        "OR losses != 0 GROUP BY r.mode ORDER BY r.mode", (FRESH["rating"], FRESH["rd"], FRESH["volatility"])).fetchall()
    top = conn.execute(
        "SELECT u.friend_code, r.mode, r.rating, r.wins, r.losses FROM ratings r JOIN users u ON u.id = r.user_id "
        "WHERE u.deleted_at IS NULL ORDER BY r.mode, r.rating DESC LIMIT 10").fetchall()
    accounts, missing = [], []
    for code in codes:
        row = conn.execute("SELECT id, friend_code FROM users WHERE UPPER(friend_code) = ? AND deleted_at IS NULL",
                           (code.strip().upper(),)).fetchone()
        (accounts.append(dict(row)) if row else missing.append(code))
    return {
        "ratings_rows": _count(conn, "ratings"),
        "ratings_changed": {r["mode"]: r["n"] for r in changed},
        "top_before": [dict(r) for r in top],
        "match_rows": {t: _count(conn, t) for t in MATCH_TABLES} if matches else {},
        "accounts": accounts,
        "missing_accounts": missing,
    }


def shared_password_accounts(db: Database) -> list[dict]:
    """Accounts an old game build registered with the one shared password."""
    rows = db.conn.execute("SELECT id, friend_code, password_hash FROM users WHERE deleted_at IS NULL "
                           "ORDER BY created_at").fetchall()
    return [{"id": r["id"], "friend_code": r["friend_code"]} for r in rows
            if verify_password(SHARED_GAME_PASSWORD, r["password_hash"])]


def all_accounts(db: Database) -> list[dict]:
    return [dict(r) for r in db.conn.execute("SELECT id, friend_code FROM users WHERE deleted_at IS NULL "
                                             "ORDER BY created_at").fetchall()]


def backup(db_path: Path, backup_dir: Path) -> Path:
    backup_dir.mkdir(parents=True, exist_ok=True)
    dest = backup_dir / f"sloppi-pre-leaderboard-reset-{time.strftime('%Y%m%d-%H%M%S', time.gmtime())}.db"
    src = sqlite3.connect(str(db_path))
    out = sqlite3.connect(str(dest))
    try:
        src.backup(out)
        if out.execute("PRAGMA integrity_check").fetchone()[0] != "ok":
            raise RuntimeError(f"backup {dest} failed integrity_check")
        for table in ("users", "ratings", "matches"):
            if _count(src, table) != _count(out, table):
                raise RuntimeError(f"backup {dest}: {table} row count differs")
    finally:
        out.close()
        src.close()
    return dest


def apply(db: Database, matches: bool, accounts: list[dict], reset_ratings: bool = False) -> None:
    conn = db.conn
    now = time.time()
    with conn:  # one transaction; the lock keeps the live server's writes out until it commits
        if reset_ratings:
            # Regional ladders (ranked:us, ranked:au) gain a row on a player's first game there: drop them, so a reset
            # board lists nobody until they play. The Global rows stay, reset to fresh.
            conn.execute("DELETE FROM ratings WHERE mode LIKE '%:%'")
            conn.execute("UPDATE ratings SET rating = ?, rd = ?, volatility = ?, wins = 0, losses = 0, updated_at = ?",
                         (FRESH["rating"], FRESH["rd"], FRESH["volatility"], now))
        if matches:
            for table in MATCH_TABLES:
                if _count(conn, table):
                    conn.execute(f"DELETE FROM {table}")
    for account in accounts:  # same path as the account page's delete
        db.delete_user(account["id"])


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--db", type=Path, default=default_db())
    ap.add_argument("--apply", action="store_true", help="make the changes (default: dry run)")
    ap.add_argument("--backup-dir", type=Path, help="required with --apply")
    ap.add_argument("--reset-ratings", action="store_true", help="reset EVERY player's rating, wins and losses")
    ap.add_argument("--matches", action="store_true", help="also delete match history")
    ap.add_argument("--delete-account", action="append", default=[], metavar="FRIEND_CODE")
    ap.add_argument("--list-test-accounts", action="store_true")
    ap.add_argument("--delete-shared-password-accounts", action="store_true",
                    help="also delete every account registered with the old game's shared password")
    ap.add_argument("--delete-all-accounts", action="store_true", help="also delete every account")
    args = ap.parse_args(argv)

    if not args.db.is_file():
        print(f"no database at {args.db}", file=sys.stderr)
        return 2
    if args.apply and not args.backup_dir:
        print("--apply needs --backup-dir", file=sys.stderr)
        return 2
    if args.apply and not (args.reset_ratings or args.matches or args.delete_account or args.delete_all_accounts
                           or args.delete_shared_password_accounts or args.list_test_accounts):
        print("nothing to do: name what to change (--reset-ratings resets the whole ladder)", file=sys.stderr)
        return 2
    db = Database(args.db)
    try:
        if args.list_test_accounts:
            for r in db.conn.execute("SELECT friend_code, created_at FROM users WHERE deleted_at IS NULL "
                                     "ORDER BY created_at").fetchall():
                if TEST_TAG.search(r["friend_code"].split("#")[0]):
                    print(f"{r['friend_code']}\t{time.strftime('%Y-%m-%d', time.gmtime(r['created_at']))}")
            return 0
        p = plan(db, args.matches, args.delete_account)
        extra = (all_accounts(db) if args.delete_all_accounts
                 else shared_password_accounts(db) if args.delete_shared_password_accounts else [])
        named = {a["id"] for a in p["accounts"]}
        p["accounts"] += [a for a in extra if a["id"] not in named]
        print(f"{'APPLY' if args.apply else 'DRY RUN'}: {args.db}")
        changed = p["ratings_changed"] or "none differ"
        print(f"ratings: {p['ratings_rows']} rows; " + (f"RESETTING EVERY PLAYER to fresh: {changed}" if args.reset_ratings
              else f"other players' ratings are kept (differing from fresh: {changed})"))
        for r in p["top_before"]:
            print(f"  before: {r['mode']:<9} {r['friend_code']:<14} {r['rating']:7.1f} {r['wins']}-{r['losses']}")
        if args.matches:
            print(f"match history to delete: {p['match_rows']}")
        for a in p["accounts"]:
            print(f"account to delete: {a['friend_code']}")
        if p["missing_accounts"]:
            print(f"not found, stopping: {p['missing_accounts']}", file=sys.stderr)
            return 2
        if not args.apply:
            print("nothing written (dry run)")
            return 0
        print(f"backup: {backup(args.db, args.backup_dir)}")
        apply(db, args.matches, p["accounts"], args.reset_ratings)
        after = plan(db, args.matches, [])
        print(f"done: ratings differing from fresh now {after['ratings_changed'] or 'none'}"
              + (f"; match rows now {after['match_rows']}" if args.matches else ""))
        return 0
    finally:
        db.close()


if __name__ == "__main__":
    raise SystemExit(main())
