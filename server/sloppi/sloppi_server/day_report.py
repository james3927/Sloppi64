"""Read-only daily report from the Sloppi64 server SQLite database: counts, and up to ten match ids per problem."""
from __future__ import annotations

import argparse
import json
import shutil
import sqlite3
import statistics
import sys
import time
from pathlib import Path
from typing import Any

STUCK_AGE_SECONDS = 30 * 60
MAX_MATCH_IDS = 10
MIN_FREE_DISK_RATIO = 0.10


def _connect_ro(db_path: Path) -> sqlite3.Connection:
    if not db_path.is_file():
        raise FileNotFoundError(f"Database file not found: {db_path}")
    uri = f"{db_path.resolve().as_uri()}?mode=ro"
    conn = sqlite3.connect(uri, uri=True, timeout=5.0)
    conn.row_factory = sqlite3.Row
    conn.execute("PRAGMA query_only = ON;")
    return conn


def _grouped_counts(
    conn: sqlite3.Connection, column: str, cutoff: float
) -> dict[str, int]:
    rows = conn.execute(
        f"SELECT {column} AS k, COUNT(*) AS n FROM matches "
        "WHERE created_at >= ? GROUP BY k ORDER BY k",
        (cutoff,),
    ).fetchall()
    return {str(r["k"]): int(r["n"]) for r in rows}


def _by_programs(conn: sqlite3.Connection, cutoff: float) -> list[dict[str, Any]] | None:
    """Out of step or disputed matches by the programs that played them (exact ids, order ignored), each next to all
    matches of the same programs. Listed: those with a mismatch, and those of two different programs. None: the database
    is from before the server stored exact ids. A match from before then has none and is left out."""
    columns = {table: {r["name"] for r in conn.execute(f"PRAGMA table_info({table})")} for table in ("matches", "match_players")}
    if not {"p1_exact_id", "p2_exact_id"} <= columns["matches"]:
        return None
    rooms: dict[str, list[int | None]] = {}  # friend rooms: up to 4 players, of which the match row holds only two
    if "exact_id" in columns["match_players"]:
        for r in conn.execute("SELECT p.match_id, p.exact_id FROM match_players p JOIN matches m ON m.id = p.match_id "
                              "WHERE m.created_at >= ?", (cutoff,)):
            rooms.setdefault(r["match_id"], []).append(r["exact_id"])
    counts: dict[tuple[int, ...], list[int]] = {}
    for r in conn.execute("SELECT id, status, p1_exact_id, p2_exact_id FROM matches WHERE created_at >= ?", (cutoff,)):
        ids = rooms.get(r["id"]) or [r["p1_exact_id"], r["p2_exact_id"]]
        if None in ids:
            continue
        programs = tuple(sorted(set(ids)))
        count = counts.setdefault(programs * 2 if len(programs) == 1 else programs, [0, 0])
        count[0] += 1
        count[1] += r["status"] in ("desync", "disputed")
    return [{"programs": list(programs), "matches": total, "out_of_step": bad}
            for programs, (total, bad) in sorted(counts.items()) if bad or len(set(programs)) > 1]


def collect_report(
    db_path: Path, since_hours: float = 24.0, now: float | None = None
) -> dict[str, Any]:
    """Query aggregate counts from the database without any personal fields."""
    if since_hours < 0:
        raise ValueError("--since must be non-negative")
    now_ts = time.time() if now is None else float(now)
    cutoff = now_ts - since_hours * 3600.0
    stuck_cutoff = now_ts - STUCK_AGE_SECONDS

    conn = _connect_ro(db_path)
    try:
        active_accounts = int(
            conn.execute("SELECT COUNT(*) FROM users WHERE deleted_at IS NULL").fetchone()[0]
        )
        deleted_accounts = int(
            conn.execute("SELECT COUNT(*) FROM users WHERE deleted_at IS NOT NULL").fetchone()[0]
        )
        new_accounts = int(
            conn.execute(
                "SELECT COUNT(*) FROM users WHERE created_at >= ? AND deleted_at IS NULL",
                (cutoff,),
            ).fetchone()[0]
        )

        match_total = int(
            conn.execute(
                "SELECT COUNT(*) FROM matches WHERE created_at >= ?", (cutoff,)
            ).fetchone()[0]
        )
        by_mode = _grouped_counts(conn, "mode", cutoff)
        by_status = _grouped_counts(conn, "status", cutoff)
        by_build_id = _grouped_counts(conn, "build_id", cutoff)

        stuck_count = int(
            conn.execute(
                "SELECT COUNT(*) FROM matches WHERE status = 'active' AND created_at < ?",
                (stuck_cutoff,),
            ).fetchone()[0]
        )
        # A match that nobody finished stays 'active' for good. Only those that passed the limit since the last report call for
        # attention, so that one old match does not raise the alarm every day.
        new_stuck = (stuck_cutoff - since_hours * 3600.0, stuck_cutoff)
        stuck_new_count = int(
            conn.execute(
                "SELECT COUNT(*) FROM matches WHERE status = 'active' AND created_at >= ? AND created_at < ?",
                new_stuck,
            ).fetchone()[0]
        )
        stuck_ids = [
            str(r["id"])
            for r in conn.execute(
                "SELECT id FROM matches WHERE status = 'active' AND created_at >= ? AND created_at < ? "
                "ORDER BY created_at DESC, id ASC LIMIT ?",
                (*new_stuck, MAX_MATCH_IDS),
            ).fetchall()
        ]

        out_of_step = "created_at >= ? AND status IN ('desync', 'disputed')"
        out_of_step_count = int(
            conn.execute(f"SELECT COUNT(*) FROM matches WHERE {out_of_step}", (cutoff,)).fetchone()[0]
        )
        out_of_step_ids = [
            str(r["id"])
            for r in conn.execute(
                f"SELECT id FROM matches WHERE {out_of_step} ORDER BY created_at DESC, id ASC LIMIT ?",
                (cutoff, MAX_MATCH_IDS),
            ).fetchall()
        ]

        by_programs = _by_programs(conn, cutoff)

        no_winner_count = int(
            conn.execute(
                "SELECT COUNT(*) FROM matches "
                "WHERE created_at >= ? AND status NOT IN ('active', 'verified', 'declined') AND winner_user_id IS NULL",
                (cutoff,),
            ).fetchone()[0]
        )
        no_winner_ids = [
            str(r["id"])
            for r in conn.execute(
                "SELECT id FROM matches "
                "WHERE created_at >= ? AND status NOT IN ('active', 'verified', 'declined') AND winner_user_id IS NULL "
                "ORDER BY created_at DESC, id ASC LIMIT ?",
                (cutoff, MAX_MATCH_IDS),
            ).fetchall()
        ]

        durations = [
            float(r["duration"])
            for r in conn.execute(
                "SELECT (ended_at - created_at) AS duration FROM matches "
                "WHERE created_at >= ? AND ended_at IS NOT NULL AND ended_at >= created_at",
                (cutoff,),
            ).fetchall()
        ]
        median_length = round(statistics.median(durations), 3) if durations else None
        longest_length = round(max(durations), 3) if durations else None

        upload_rows = conn.execute(
            "SELECT kind, COUNT(*) AS count, COALESCE(SUM(size_bytes), 0) AS size_bytes "
            "FROM uploads GROUP BY kind ORDER BY kind"
        ).fetchall()
        uploads_by_kind = {
            str(r["kind"]): {
                "count": int(r["count"]),
                "size_bytes": int(r["size_bytes"]),
            }
            for r in upload_rows
        }
        uploads_total_count = sum(v["count"] for v in uploads_by_kind.values())
        uploads_total_bytes = sum(v["size_bytes"] for v in uploads_by_kind.values())

        tournament_sets_played = int(
            conn.execute(
                "SELECT COUNT(DISTINCT set_id) FROM matches "
                "WHERE set_id IS NOT NULL AND created_at >= ?",
                (cutoff,),
            ).fetchone()[0]
        )
    finally:
        conn.close()

    disk = shutil.disk_usage(db_path.resolve())
    free_ratio = (disk.free / disk.total) if disk.total > 0 else 0.0
    free_percent = round(free_ratio * 100.0, 2)

    attention: list[str] = []
    if stuck_new_count > 0:
        attention.append(f"{stuck_new_count} match(es) newly stuck without a result")
    if out_of_step_count > 0:
        attention.append(f"{out_of_step_count} match(es) ended out of step or disputed")
    if disk.total == 0 or free_ratio < MIN_FREE_DISK_RATIO:
        attention.append(f"free disk space below 10% ({free_percent:.2f}%)")

    return {
        "since_hours": since_hours,
        "accounts": {
            "active": active_accounts,
            "deleted": deleted_accounts,
            "new": new_accounts,
        },
        "matches": {
            "total": match_total,
            "by_mode": by_mode,
            "by_status": by_status,
            "by_build_id": by_build_id,
            "stuck_active": {
                "count": stuck_count,
                "new": stuck_new_count,
                "ids": stuck_ids,
            },
            "out_of_step": {
                "count": out_of_step_count,
                "ids": out_of_step_ids,
            },
            "by_programs": by_programs,
            "without_winner": {
                "count": no_winner_count,
                "ids": no_winner_ids,
            },
            "length_seconds": {
                "completed_count": len(durations),
                "median": median_length,
                "longest": longest_length,
            },
        },
        "uploads": {
            "total_count": uploads_total_count,
            "total_bytes": uploads_total_bytes,
            "by_kind": uploads_by_kind,
        },
        "tournament_sets_played": tournament_sets_played,
        "disk": {
            "total_bytes": int(disk.total),
            "free_bytes": int(disk.free),
            "free_percent": free_percent,
        },
        "needs_attention": bool(attention),
        "attention": attention,
    }


def _fmt_mapping(items: dict[str, int]) -> str:
    if not items:
        return "none"
    return ", ".join(f"{k}={v}" for k, v in items.items())


def _fmt_uploads(by_kind: dict[str, dict[str, int]]) -> str:
    if not by_kind:
        return "none"
    return ", ".join(
        f"{k}: {v['count']} ({v['size_bytes']} bytes)" for k, v in by_kind.items()
    )


def format_text(report: dict[str, Any]) -> str:
    acc = report["accounts"]
    m = report["matches"]
    stuck = m["stuck_active"]
    no_win = m["without_winner"]
    length = m["length_seconds"]
    uploads = report["uploads"]
    disk = report["disk"]

    if length["completed_count"] > 0:
        length_str = (
            f"median={length['median']}s, longest={length['longest']}s "
            f"(n={length['completed_count']})"
        )
    else:
        length_str = "n/a (n=0)"

    lines = [
        f"Sloppi64 Daily DB Report (last {report['since_hours']:g}h)",
        f"Accounts: {acc['active']} (new={acc['new']}), deleted={acc['deleted']}",
        f"Matches: total={m['total']}",
        f"  by mode: {_fmt_mapping(m['by_mode'])}",
        f"  by status: {_fmt_mapping(m['by_status'])}",
        f"  by build_id: {_fmt_mapping(m['by_build_id'])}",
        f"  length: {length_str}",
        f"Stuck active matches (>30m): {stuck['count']}, new={stuck['new']}"
        + (f" (ids: {', '.join(stuck['ids'])})" if stuck["ids"] else ""),
        f"Out of step or disputed: {m['out_of_step']['count']}"
        + (f" (ids: {', '.join(m['out_of_step']['ids'])})" if m["out_of_step"]["ids"] else ""),
        *([f"  by programs (out of step of all): "
           + ", ".join(f"{'+'.join(map(str, p['programs']))}: {p['out_of_step']} of {p['matches']}" for p in m["by_programs"])]
          if m["by_programs"] else []),
        f"Matches without winner: {no_win['count']}"
        + (f" (ids: {', '.join(no_win['ids'])})" if no_win["ids"] else ""),
        f"Uploads kept: total={uploads['total_count']} ({uploads['total_bytes']} bytes); "
        f"by kind: {_fmt_uploads(uploads['by_kind'])}",
        f"Tournament sets played: {report['tournament_sets_played']}",
        f"Disk free: {disk['free_bytes']} / {disk['total_bytes']} bytes ({disk['free_percent']:.2f}%)",
    ]
    for reason in report["attention"]:
        lines.append(f"ATTENTION: {reason}")
    return "\n".join(lines)


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        prog="sloppi_server.day_report",
        description="Read-only daily statistics from the Sloppi64 SQLite database.",
    )
    parser.add_argument("--db", required=True, help="Path to SQLite database file.")
    parser.add_argument(
        "--since",
        type=float,
        default=24.0,
        metavar="HOURS",
        help="Lookback window in hours (default: 24).",
    )
    parser.add_argument(
        "--json",
        action="store_true",
        dest="as_json",
        help="Output JSON instead of plain text.",
    )
    args = parser.parse_args(argv)

    try:
        report = collect_report(Path(args.db), since_hours=args.since)
    except (FileNotFoundError, ValueError, sqlite3.Error) as exc:
        print(f"ERROR: {exc}", file=sys.stderr)
        return 2

    if args.as_json:
        print(json.dumps(report, indent=2, sort_keys=True))
        for reason in report["attention"]:
            print(f"ATTENTION: {reason}", file=sys.stderr)
    else:
        print(format_text(report))

    return 1 if report["needs_attention"] else 0


if __name__ == "__main__":
    raise SystemExit(main())
