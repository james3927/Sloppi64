"""Replay browsers.

Organizers list, filter and download replays from the events they imported; others' events look missing (404).
Players list and download replays of matches they played in ("My matches"), whoever in the match uploaded them.
Either way, only replays whose uploader is opted in to replay uploads *now* are listed or served (opting out hides
earlier ones), and debug uploads never appear.
The server owner (SLOPPI_OWNER_ID) lists and downloads replays of players who turned uploads on with a text that says so, from then on.
"""
from __future__ import annotations

import re
import sqlite3
import time
from pathlib import Path
from typing import Any

from fastapi import Depends, FastAPI, HTTPException, Query
from fastapi.responses import FileResponse

from .db import OWNER_MAY_WATCH

_SELECT = """
    SELECT up.id AS upload_id, up.size_bytes, up.created_at, up.storage_key,
           m.id AS match_id, m.game_number, m.stage_kind, m.status AS match_status,
           s.set_id, s.round_text, s.tag1, s.tag2, s.score1, s.score2,
           e.id AS event_id, e.name AS event_name,
           u.tag || '#' || u.discr AS uploader
    FROM uploads up
    JOIN users u ON u.id = up.user_id AND u.deleted_at IS NULL AND u.opt_in_replays = 1
    JOIN matches m ON m.id = up.match_id
    JOIN startgg_sets s ON s.set_id = m.set_id
    JOIN startgg_events e ON e.id = s.event_id AND e.importer_id = ?
    WHERE up.kind = 'replay'
"""


def event_replays(conn: sqlite3.Connection, organizer_id: str, event_id: str, player: str = "",
                  round_text: str = "", set_id: str = "") -> list[dict[str, Any]]:
    """Replays of one owned event, newest first. `player` matches either set tag or the uploader, case-insensitive."""
    sql, args = _SELECT + " AND e.id = ?", [organizer_id, event_id]
    if player.strip():
        like = f"%{player.strip().lower()}%"
        sql += " AND (LOWER(s.tag1) LIKE ? OR LOWER(s.tag2) LIKE ? OR LOWER(u.tag) LIKE ?)"
        args += [like, like, like]
    if round_text.strip():
        sql += " AND LOWER(s.round_text) LIKE ?"
        args.append(f"%{round_text.strip().lower()}%")
    if set_id.strip():
        sql += " AND s.set_id = ?"
        args.append(set_id.strip())
    rows = conn.execute(sql + " ORDER BY up.created_at DESC LIMIT 500", args).fetchall()
    return [{k: row[k] for k in row.keys() if k != "storage_key"} for row in rows]


def replay_file(conn: sqlite3.Connection, upload_dir: Path, organizer_id: str, upload_id: str) -> tuple[Path, str]:
    """(path, download name) of a replay this organizer may see, else 404."""
    row = conn.execute(_SELECT + " AND up.id = ?", (organizer_id, upload_id)).fetchone()
    parts = [row["event_name"], row["round_text"], f"game{row['game_number'] or 0}", row["uploader"]] if row else []
    return _serve(row, upload_dir, parts)


_MINE = """
    SELECT up.id AS upload_id, up.size_bytes, up.created_at, up.storage_key,
           m.id AS match_id, m.mode, m.game_number, m.stage_kind, m.status AS match_status,
           m.created_at AS played_at, m.winner_user_id,
           CASE WHEN m.winner_user_id IS NULL THEN NULL WHEN m.winner_user_id = :me THEN 1 ELSE 0 END AS won,
           s.round_text, e.name AS event_name,
           (SELECT GROUP_CONCAT(tag, ', ') FROM (
                SELECT o.tag || '#' || o.discr AS tag FROM users o
                WHERE o.id != :me AND (o.id IN (m.p1_user_id, m.p2_user_id)
                      OR o.id IN (SELECT user_id FROM match_players WHERE match_id = m.id))
                ORDER BY o.tag)) AS opponents,
           u.tag || '#' || u.discr AS uploader, (up.user_id = :me) AS uploaded_by_me
    FROM uploads up
    JOIN users u ON u.id = up.user_id AND u.deleted_at IS NULL AND u.opt_in_replays = 1
    JOIN matches m ON m.id = up.match_id
    LEFT JOIN startgg_sets s ON s.set_id = m.set_id
    LEFT JOIN startgg_events e ON e.id = s.event_id
    WHERE up.kind = 'replay'
      AND (:me IN (m.p1_user_id, m.p2_user_id)
           OR EXISTS (SELECT 1 FROM match_players mp WHERE mp.match_id = m.id AND mp.user_id = :me))
"""


def my_replays(conn: sqlite3.Connection, user_id: str, opponent: str = "") -> list[dict[str, Any]]:
    """Replays of matches this player played in, newest first. `opponent` filters by an opponent's tag."""
    sql, args = _MINE, {"me": user_id}
    if opponent.strip():
        sql += " AND opponents IS NOT NULL AND LOWER(opponents) LIKE :opp"
        args["opp"] = f"%{opponent.strip().lower()}%"
    rows = conn.execute(sql + " ORDER BY m.created_at DESC, up.created_at DESC LIMIT 500", args).fetchall()
    return [{k: row[k] for k in row.keys() if k != "storage_key"} for row in rows]


def _serve(row, upload_dir: Path, parts: list[str]) -> tuple[Path, str]:
    path = (upload_dir / row["storage_key"]).resolve() if row else None
    if row is None or not path.is_relative_to(upload_dir.resolve()) or not path.is_file():
        raise HTTPException(status_code=404, detail="Replay not found.")
    name = "-".join(re.sub(r"[^A-Za-z0-9]+", "_", p).strip("_") for p in parts if p) + ".bin"
    return path, name


def my_replay_file(conn: sqlite3.Connection, upload_dir: Path, user_id: str, upload_id: str) -> tuple[Path, str]:
    """(path, download name) of a replay of a match this player played in, else 404."""
    row = conn.execute(_MINE + " AND up.id = :id", {"me": user_id, "id": upload_id}).fetchone()
    when = time.strftime("%Y%m%d-%H%M", time.gmtime(row["played_at"])) if row else ""
    parts = [row["event_name"] or row["mode"], row["round_text"], when, row["uploader"]] if row else []
    return _serve(row, upload_dir, parts)


# Only the uploader has to agree for a match to be listed. Anybody else in it is named, and found by the filter, only if they agreed too: the
# same condition for the same upload. The order is that of what is shown, so that it says nothing about a hidden name.
# "Let others watch my matches" off promises that nobody can watch, so one player with it off hides the match here too, tournaments included.
# Deleting an account sets that switch back to on (Database.remove_user), so a match with a deleted account is left out as well.
_AGREED = f"{OWNER_MAY_WATCH} AND up.created_at >= u.owner_view_since"
_IN_MATCH = "(u.id IN (m.p1_user_id, m.p2_user_id) OR u.id IN (SELECT user_id FROM match_players WHERE match_id = m.id))"
_OWNER = f"""
    SELECT up.id AS upload_id, up.size_bytes, up.created_at, up.storage_key,
           m.id AS match_id, m.mode, m.game_number, m.stage_kind, m.status AS match_status, m.build_id, m.created_at AS played_at,
           s.round_text, e.name AS event_name,
           (SELECT GROUP_CONCAT(name, ', ') FROM (
                SELECT CASE WHEN {_AGREED} THEN u.tag || '#' || u.discr ELSE 'another player' END AS name
                FROM users u WHERE {_IN_MATCH} ORDER BY name = 'another player', name)) AS players,
           u.tag || '#' || u.discr AS uploader
    FROM uploads up
    JOIN users u ON u.id = up.user_id AND {_AGREED}
    JOIN matches m ON m.id = up.match_id
    LEFT JOIN startgg_sets s ON s.set_id = m.set_id
    LEFT JOIN startgg_events e ON e.id = s.event_id
    WHERE up.kind = 'replay'
      AND NOT EXISTS (SELECT 1 FROM users u WHERE {_IN_MATCH} AND (u.allow_watching = 0 OR u.deleted_at IS NOT NULL))
"""


def owner_replays(conn: sqlite3.Connection, player: str = "") -> list[dict[str, Any]]:
    """The replays that the server owner may watch, newest first. `player` filters by the tag of those who are named."""
    sql, args = _OWNER, {}
    if player.strip():
        sql += f" AND EXISTS (SELECT 1 FROM users u WHERE {_IN_MATCH} AND {_AGREED} AND LOWER(u.tag || '#' || u.discr) LIKE :player)"
        args["player"] = f"%{player.strip().lower()}%"
    rows = conn.execute(sql + " ORDER BY m.created_at DESC, up.created_at DESC LIMIT 500", args).fetchall()
    return [{k: row[k] for k in row.keys() if k != "storage_key"} for row in rows]


def owner_replay_file(conn: sqlite3.Connection, upload_dir: Path, upload_id: str) -> tuple[Path, str]:
    """(path, download name) of a replay that the server owner may watch, else 404."""
    row = conn.execute(_OWNER + " AND up.id = :id", {"id": upload_id}).fetchone()
    when = time.strftime("%Y%m%d-%H%M", time.gmtime(row["played_at"])) if row else ""
    return _serve(row, upload_dir, [row["event_name"] or row["mode"], row["round_text"], when, row["uploader"]] if row else [])


def install_routes(app: FastAPI, require_user) -> None:
    db, api, cfg = app.state.db, app.state.startgg, app.state.settings

    @app.get("/v1/startgg/events/{event_id}/replays")
    def list_replays(event_id: str, player: str = Query("", max_length=64), round: str = Query("", max_length=64),
                     set_id: str = Query("", max_length=64), user=Depends(require_user)) -> dict[str, Any]:
        api.owned(event_id, user["id"])  # 404 unless this user imported the event
        return {"replays": event_replays(db.conn, user["id"], event_id, player, round, set_id)}

    @app.get("/v1/startgg/replays/{upload_id}")
    def download_replay(upload_id: str, user=Depends(require_user)) -> FileResponse:
        path, name = replay_file(db.conn, cfg.upload_dir, user["id"], upload_id)
        return FileResponse(path, media_type="application/octet-stream", filename=name)

    @app.get("/v1/me/replays")
    def list_my_replays(opponent: str = Query("", max_length=64), user=Depends(require_user)) -> dict[str, Any]:
        return {"replays": my_replays(db.conn, user["id"], opponent)}

    @app.get("/v1/me/replays/{upload_id}")
    def download_my_replay(upload_id: str, user=Depends(require_user)) -> FileResponse:
        path, name = my_replay_file(db.conn, cfg.upload_dir, user["id"], upload_id)
        return FileResponse(path, media_type="application/octet-stream", filename=name)
