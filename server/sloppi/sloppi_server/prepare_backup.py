"""Prepare a backup of the database before the server uses it again. README.md has all the steps around this one.

A backup is out of date: it says "on" for players who have turned uploads off since, its old sign-ins and start.gg links and accounts that were
deleted since are back, and a request from back then would fit again. So this, on a COPY of the backup, while the server is stopped:

    python -m sloppi_server.prepare_backup COPY --replaced OLD_DATABASE

- turns uploads off for every account and gives every setting a new id;
- ends every sign-in, and every sign-in or start.gg link that was not finished;
- removes every start.gg link, because it may have been removed or changed since: organisers have to link again;
- deletes every account again that OLD_DATABASE, the one that is replaced, knows as deleted. The copy keeps the ids of these accounts, also of
  those that it never had, so that they are known when the copy itself is replaced one day;
- turns "Let others watch my matches" off for every account that has it off in OLD_DATABASE.

Everything else is as in the backup, so other data can come back that was changed or removed since.

It changes only COPY, in one step, and moves no file. If it stops in between, or if you are not sure, run it again: that does no harm. Without
OLD_DATABASE, or if that can't be read, nobody can say who was deleted. Then it stops, unless you say --without-replaced. What OLD_DATABASE
knew about deleted accounts is lost then, for later backups too, and "Let others watch my matches" is as it was when the backup was made.
"""
from __future__ import annotations

import argparse
import sqlite3
import sys
from contextlib import closing
from pathlib import Path

from .db import Database


def deleted_in(replaced: Path) -> list[str]:
    """Every account that `replaced` knows as deleted, also from the databases that it has replaced itself."""
    with closing(sqlite3.connect(f"{replaced.resolve().as_uri()}?mode=ro", uri=True)) as old:
        deleted = {uid for uid, in old.execute("SELECT id FROM users WHERE deleted_at IS NOT NULL")}
        if old.execute("SELECT 1 FROM sqlite_master WHERE type = 'table' AND name = 'deleted_users'").fetchone():  # older servers have none
            deleted |= {uid for uid, in old.execute("SELECT id FROM deleted_users")}
    return sorted(deleted)


def not_watched_in(replaced: Path) -> list[str]:
    """Every account that has "Let others watch my matches" off in `replaced`."""
    with closing(sqlite3.connect(f"{replaced.resolve().as_uri()}?mode=ro", uri=True)) as old:
        if not any(column[1] == "allow_watching" for column in old.execute("PRAGMA table_info(users)")):  # older servers have no switch
            return []
        return sorted(uid for uid, in old.execute("SELECT id FROM users WHERE NOT allow_watching AND deleted_at IS NULL"))


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("copy", type=Path, metavar="COPY")
    ap.add_argument("--replaced", type=Path, metavar="OLD_DATABASE")
    ap.add_argument("--without-replaced", action="store_true", help="go on although deleted accounts will be back")
    args = ap.parse_args(argv)
    stop = lambda why: print(f"{why} The copy is NOT ready.", file=sys.stderr) or 1
    if bool(args.replaced) == args.without_replaced:
        return stop("Say either --replaced OLD_DATABASE or --without-replaced.")
    if not args.copy.is_file():
        return stop(f"There is no {args.copy}.")
    if args.replaced and args.replaced.is_file() and args.replaced.samefile(args.copy):
        return stop("COPY and OLD_DATABASE are the same file.")
    try:
        with closing(sqlite3.connect(args.copy)) as db:
            whole = db.execute("PRAGMA integrity_check").fetchone()[0] == "ok" and db.execute("SELECT COUNT(*) FROM users").fetchone()
    except sqlite3.DatabaseError:
        whole = None
    if not whole:
        return stop(f"{args.copy} is not a whole database of this server.")
    deleted, private = [], []
    if args.replaced:
        try:
            if not args.replaced.is_file():
                raise FileNotFoundError(f"there is no {args.replaced}")
            deleted, private = deleted_in(args.replaced), not_watched_in(args.replaced)
        except (OSError, sqlite3.DatabaseError) as exc:
            return stop(f"Who was deleted since the backup can't be read ({exc}). With --without-replaced they will all be back.")
    try:
        with closing(Database(args.copy)) as db:
            counted = db.after_a_backup(deleted, private)
        with closing(sqlite3.connect(args.copy)) as db:  # everything in the one file, so that it can be moved
            db.execute("PRAGMA journal_mode = DELETE").fetchone()
    except sqlite3.OperationalError as exc:
        return stop(f"{args.copy} is in use, or can't be written ({exc}).")
    print(f"Ready: uploads are off for every account ({counted['on']} had them on), {counted['sessions']} sign-ins ended, "
          f"{counted['links']} start.gg links removed, {counted['deleted']} accounts deleted again.")
    print(f"Watching stays off for {counted['private']} accounts that had it off." if args.replaced else
          "Who has turned watching off since the backup is not known: that switch is as it was then.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
