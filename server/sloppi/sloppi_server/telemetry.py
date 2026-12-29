"""Technical match reports and the private, ordered export of reports and attachments."""
from __future__ import annotations

import asyncio
import hashlib
import hmac
import json
import logging
import sqlite3
import time
import uuid
from typing import TYPE_CHECKING, Annotated, Literal

from pydantic import BaseModel, ConfigDict, Field

from .config import Settings

if TYPE_CHECKING:
    from .app import ResultReq

PREFIX = "/v1/admin/telemetry"
Counter = Annotated[int, Field(ge=0, le=2**63 - 1)]
Average = Annotated[float, Field(ge=0, le=2**32 - 1)]


class Netcode(BaseModel):
    # Only the enum and a fixed-width hex value can contain text.
    model_config = ConfigDict(extra="forbid", strict=True, allow_inf_nan=False)
    build_id: int = Field(ge=0, le=0xffffffff)
    mode: Literal["ranked", "unranked", "direct", "room", "friendly"]
    player_count: int = Field(ge=2, le=4)
    local_slot: int = Field(ge=0, le=3)
    delay: int = Field(ge=0, le=8)
    rollback_window: int = Field(ge=0, le=8)
    relayed: int = Field(ge=0, le=1)
    frames_played: Counter
    avg_fps: Average
    rollbacks: Counter
    rollback_avg: Average
    rollback_max: Counter
    stalls: Counter
    desyncs: Counter
    ping_avg: Average | None = None
    ping_max: Counter | None = None
    # From beta6.1 on, per side: the frames this PC itself managed per second, and how far it was ahead of the other (negative: behind).
    own_fps: Average | None = None
    ahead_avg: Annotated[float, Field(ge=-64, le=64)] | None = None
    sim_sent: Counter
    sim_dropped: Counter
    checkpoint_frame: Counter
    checkpoint_hash: str = Field(pattern="^[a-fA-F0-9]{8}$")


def check_wire_size(body: bytes) -> None:
    """Count even whitespace and escapes inside the report, excluding the enclosing result."""
    if len(body) <= 8192:
        return
    # FastAPI has already parsed this JSON object. Walk only its top-level values.
    text = body.decode("utf-8-sig")
    decoder = json.JSONDecoder()
    pos = text.index("{") + 1
    while True:
        key, pos = decoder.raw_decode(text, text.index('"', pos))
        start = text.index(":", pos) + 1
        while text[start].isspace():
            start += 1
        _, pos = decoder.raw_decode(text, start)
        if key == "netcode":
            if len(text[start:pos].encode()) > 8192:
                raise ValueError("Report too large")
            return


def store_report(conn: sqlite3.Connection, mid: str, uid: str, payload: object,
                 result: ResultReq | None = None) -> None:
    """Called only after result authorization and reconciliation have succeeded."""
    if len(json.dumps(payload, allow_nan=False).encode()) > 8192:
        raise ValueError("Report too large")
    report = Netcode.model_validate(payload)
    match = conn.execute(
        "SELECT m.*, COALESCE(p.slot, CASE WHEN m.p1_user_id=? THEN 0 WHEN m.p2_user_id=? THEN 1 END) AS slot "
        "FROM matches m LEFT JOIN match_players p ON p.match_id=m.id AND p.user_id=? WHERE m.id=?",
        (uid, uid, uid, mid),
    ).fetchone()
    mode = "room" if match["room_id"] else match["mode"]
    if (report.local_slot != match["slot"] or report.player_count != match["player_count"]
            or report.build_id != match["build_id"]
            or not (report.mode == mode or (mode == "friendly" and report.mode == "direct"))):
        raise ValueError("Report does not match session")
    # The first valid sample wins. Keep slot after pruning to make late retries harmless.
    with conn:
        # A room may already be disconnected or a game timed out before the first
        # result arrives. Preserve that participant's sample without reopening play.
        if match["status"] != "active" and result is not None:
            conn.execute(
                "INSERT OR IGNORE INTO match_reports (match_id, user_id, winner_slot, end_reason, final_tick, "
                "final_full_hash, stocks_p1, stocks_p2, reported_at, stocks_json) VALUES (?,?,?,?,?,?,?,?,?,?)",
                (mid, uid, result.winner_slot, result.end_reason, result.final_tick, result.final_full_hash.lower(),
                 result.stocks_p1, result.stocks_p2, time.time(), json.dumps(result.stocks) if result.stocks else None),
            )
        added = conn.execute(
            "UPDATE match_reports SET slot=?, netcode_json=? WHERE match_id=? AND user_id=? AND slot IS NULL",
            (report.local_slot, report.model_dump_json(exclude_none=True), mid, uid),
        )
        if added.rowcount:
            conn.execute("INSERT INTO telemetry_queue(match_id, slot) VALUES (?, ?)", (mid, report.local_slot))


def page(conn: sqlite3.Connection, cursor: int, limit: int) -> dict:
    rows = conn.execute("""
        SELECT q.id, q.upload_id, COALESCE(q.match_id, u.match_id) AS match_id,
               COALESCE(q.slot, p.slot, CASE WHEN m.p1_user_id=u.user_id THEN 0
                                              WHEN m.p2_user_id=u.user_id THEN 1 END) AS slot,
               COALESCE(r.reported_at, u.created_at) AS created_at, r.netcode_json,
               u.kind, u.sha256, u.size_bytes
        FROM telemetry_queue q
        LEFT JOIN match_reports r ON r.match_id=q.match_id AND r.slot=q.slot
        LEFT JOIN uploads u ON u.id=q.upload_id
        LEFT JOIN matches m ON m.id=u.match_id
        LEFT JOIN match_players p ON p.match_id=u.match_id AND p.user_id=u.user_id
        WHERE q.id > ? ORDER BY q.id LIMIT ?
    """, (cursor, limit))
    items = []
    for row in rows:
        cursor = row["id"]
        item = dict(match_id=row["match_id"], slot=row["slot"], created_at=row["created_at"])
        if row["upload_id"]:
            item.update(type="upload", id=row["upload_id"], kind=row["kind"],
                        sha256=row["sha256"], size_bytes=row["size_bytes"])
        else:
            item.update(type="report", id=cursor, netcode=json.loads(row["netcode_json"]))
        items.append(item)
    return {"items": items, "cursor": cursor}


def delete_report(conn: sqlite3.Connection, report_id: int) -> None:
    # The underlying row is also a player's result, possibly still awaiting its opponent.
    with conn:
        conn.execute("UPDATE match_reports SET netcode_json=NULL WHERE (match_id, slot) IN "
                     "(SELECT match_id, slot FROM telemetry_queue WHERE id=? AND upload_id IS NULL)", (report_id,))
        conn.execute("DELETE FROM telemetry_queue WHERE id=? AND upload_id IS NULL", (report_id,))


def store_upload(db, cfg: Settings, user_id: str, token: str, permission: str, match_id: str | None, kind: str,
                 data: bytes) -> dict | None:
    """Keeps the file only together with its row, and the row only if the player allows it at that moment. None if not.

    Every upload has a file of its own. It is written beside its place first, and gets its name once the row is stored: whatever goes wrong
    before that removes this file and no other one, and finish_uploads does the rest after a crash."""
    upload_id, digest = str(uuid.uuid4()), hashlib.sha256(data).hexdigest()
    key = f"{kind}/{upload_id}.bin"
    path = cfg.upload_dir / key
    part = path.with_suffix(".part")
    path.parent.mkdir(parents=True, exist_ok=True)
    try:
        part.write_bytes(data)
        stored = db.record_upload(upload_id, user_id, token, permission, match_id, kind, key, len(data), digest)
        if stored is None:
            return None
        if stored == upload_id:
            try:
                part.replace(path)
            except OSError:
                with db.conn:
                    db.conn.execute("DELETE FROM uploads WHERE id=?", (upload_id,))
                raise
        return {"upload_id": stored, "sha256": digest, "size_bytes": len(data)}
    finally:
        part.unlink(missing_ok=True)


def finish_uploads(conn: sqlite3.Connection, cfg: Settings) -> None:
    """At the start: what store_upload was doing when the server stopped. With a row the upload counts, without one it never did."""
    for part in cfg.upload_dir.glob("*/*.part"):
        try:
            if conn.execute("SELECT 1 FROM uploads WHERE id=?", (part.stem,)).fetchone():
                part.replace(part.with_suffix(".bin"))
            else:
                part.unlink()
        except OSError:
            logging.exception("Could not finish upload %s", part.stem)


def delete_upload(conn: sqlite3.Connection, cfg: Settings, upload_id: str) -> None:
    with conn:
        row = conn.execute("SELECT storage_key FROM uploads WHERE id=?", (upload_id,)).fetchone()
        if row:
            conn.execute("DELETE FROM uploads WHERE id=?", (upload_id,))
            # Uploads from before beta5 can share a file, if their contents are the same.
            if not conn.execute("SELECT 1 FROM uploads WHERE storage_key=?", (row[0],)).fetchone():
                (cfg.upload_dir / row[0]).unlink(missing_ok=True)


def prune(conn: sqlite3.Connection, cfg: Settings) -> None:
    cutoff = time.time() - cfg.telemetry_keep_days * 86400
    with conn:
        conn.execute("DELETE FROM telemetry_queue WHERE (match_id, slot) IN "
                     "(SELECT match_id, slot FROM match_reports WHERE netcode_json IS NOT NULL AND reported_at < ?)",
                     (cutoff,))
        conn.execute("UPDATE match_reports SET netcode_json=NULL WHERE netcode_json IS NOT NULL AND reported_at < ?",
                     (cutoff,))
    uploads = conn.execute("SELECT id FROM uploads WHERE created_at < ?", (cutoff,))
    for row in uploads.fetchall():
        try:
            delete_upload(conn, cfg, row[0])
        except OSError:
            logging.exception("Could not expire upload %s", row[0])
    # Files that no row names: a backup of the database from before them was put back. They go at the same age.
    for path in (p for kind in ("replay", "debug", "logtail") for p in (cfg.upload_dir / kind).glob("*")):
        try:
            if path.stat().st_mtime < cutoff and not conn.execute(
                    "SELECT 1 FROM uploads WHERE storage_key=?", (f"{path.parent.name}/{path.name}",)).fetchone():
                path.unlink()
        except OSError:
            logging.exception("Could not expire a file without a row")


async def daily_prune(conn: sqlite3.Connection, cfg: Settings) -> None:
    while True:
        await asyncio.sleep(86400)
        prune(conn, cfg)


def install_routes(app) -> None:
    from fastapi import APIRouter, Depends, Header, HTTPException, Query, Response

    cfg = app.state.settings
    conn = app.state.db.conn
    if not cfg.admin_token:
        return

    async def require_admin(authorization: str = Header(default="")):
        if not hmac.compare_digest(authorization.encode(), b"Bearer " + cfg.admin_token.encode()):
            raise HTTPException(401, "Invalid admin credentials")

    router = APIRouter(prefix=PREFIX, dependencies=[Depends(require_admin)])

    @router.get("")
    async def list_telemetry(cursor: int = Query(0, ge=0, le=2**63 - 1), limit: int = Query(100, ge=1, le=500)):
        return page(conn, cursor, limit)

    @router.get("/uploads/{upload_id}")
    async def download(upload_id: str):
        row = conn.execute("SELECT storage_key FROM uploads WHERE id=?", (upload_id,)).fetchone()
        if row:
            try:
                return Response((cfg.upload_dir / row[0]).read_bytes(), media_type="application/octet-stream")
            except FileNotFoundError:
                pass
        raise HTTPException(404, "Upload not found")

    @router.delete("/uploads/{upload_id}", status_code=204)
    async def remove_upload(upload_id: str):
        delete_upload(conn, cfg, upload_id)
        return Response(status_code=204)

    @router.delete("/reports/{report_id}", status_code=204)
    async def remove_report(report_id: int):
        delete_report(conn, report_id)
        return Response(status_code=204)

    app.include_router(router)
