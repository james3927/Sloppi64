"""Sloppi telemetry migration, result isolation, consent, export and retention."""
from __future__ import annotations

import asyncio
import hashlib
import json
import os
import secrets
import socket
import sqlite3
import subprocess
import sys
import threading
import time
import uuid
from contextlib import closing
from dataclasses import replace
from datetime import datetime, timezone
from pathlib import Path
from types import SimpleNamespace

import pytest

from sloppi_server import telemetry
from sloppi_server.config import Settings
from sloppi_server.db import Database

ADMIN = telemetry.PREFIX
PULL = Path(__file__).resolve().parents[1] / "tools/sloppi_pull.py"
RESULT = dict(winner_slot=0, end_reason="stocks", stocks_p1=1, stocks_p2=0,
              final_tick=3600, final_full_hash="1234abcd")
REPORT = dict(build_id=1001, mode="ranked", player_count=2, local_slot=0, delay=2,
              rollback_window=7, relayed=0, frames_played=3610, avg_fps=59.9, rollbacks=13,
              rollback_avg=2.3, rollback_max=5, stalls=10, desyncs=1, sim_sent=50, sim_dropped=3,
              checkpoint_frame=3600, checkpoint_hash="1234abcd")


@pytest.fixture
def cfg(tmp_path, monkeypatch):
    for key in list(os.environ):
        if key.startswith("SLOPPI_"):
            monkeypatch.delenv(key)
    monkeypatch.setenv("SLOPPI_DATA_DIR", str(tmp_path / "server"))
    monkeypatch.setenv("SLOPPI_ADMIN_TOKEN", secrets.token_urlsafe())
    return Settings.from_env()


def choose(db, uid, replays, debug):
    """The player sees the settings as they are, and changes them."""
    user = db.get_user_by_id(uid)
    assert db.update_privacy(uid, replays, debug, user["opt_in_replays_id"], user["opt_in_debug_id"])


def headers(token):
    return {"Authorization": "Bearer " + token}


def allowed(db, uid, kind):
    """What the game sends with an upload of a match that is played under the permission that counts now."""
    return headers(db.issue_token(uid, 60)) | {"X-Sloppi-Permission": db.get_user_by_id(uid)[db.upload_consent(kind) + "_id"]}


def game(db):
    ids = [db.create_user(tag, "test-password")["id"] for tag in ("AAA", "BBB")]
    return db.create_match("ranked", *ids, 1001, 6), ids


def attachment(db, cfg, uid, mid, data=b"sample"):
    """An upload as they were stored before beta5: files with the same contents are the same file."""
    sha = hashlib.sha256(data).hexdigest()
    key, name = f"debug/{sha}.bin", str(uuid.uuid4())
    path = cfg.upload_dir / key
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(data)
    choose(db, uid, None, True)
    permission = db.get_user_by_id(uid)["opt_in_debug_id"]
    return db.record_upload(name, uid, db.issue_token(uid, 60), permission, mid, "debug", key, len(data), sha), path


def test_upgrade_includes_old_uploads_once(cfg):
    cfg.db_path.parent.mkdir()
    with closing(sqlite3.connect(cfg.db_path)) as old:
        old.executescript("""
            CREATE TABLE uploads (id TEXT PRIMARY KEY, match_id TEXT, user_id TEXT, kind TEXT,
                                  storage_key TEXT, size_bytes INTEGER, sha256 TEXT, created_at REAL);
            INSERT INTO uploads VALUES ('old', NULL, 'a', 'debug', 'debug/old.bin', 3, 'hash', 1);
        """)
    for _ in range(2):
        with closing(Database(cfg.db_path)) as db:
            items = telemetry.page(db.conn, 0, 100)["items"]
            assert [i["id"] for i in items] == ["old"]
            assert items[0]["slot"] is None


def test_size_limit_includes_wire_whitespace():
    prefix = b'{"stocks":[1,0], "netcode":'
    data = json.dumps(REPORT).encode()
    padded = b"{" + b" " * (8192 - len(data)) + data[1:]
    telemetry.check_wire_size(prefix + padded + b"}")
    with pytest.raises(ValueError):
        telemetry.check_wire_size(prefix + padded[:-1] + b" }}")


def test_queue_and_retention(cfg):
    assert cfg.telemetry_keep_days == 30 and cfg.admin_token not in repr(cfg)
    with closing(Database(cfg.db_path)) as db:
        mid, (a, b) = game(db)
        db.submit_result(mid, a, **RESULT)
        telemetry.store_report(db.conn, mid, a, REPORT)
        db.submit_result(mid, a, **RESULT)
        telemetry.store_report(db.conn, mid, a, dict(REPORT, avg_fps=11))
        old, shared = attachment(db, cfg, a, mid)
        recent, _ = attachment(db, cfg, b, mid)
        expired, single = attachment(db, cfg, b, mid, b"expired")
        first = telemetry.page(db.conn, 0, 1)
        assert first["items"][0]["netcode"] == REPORT
        assert [i["id"] for i in telemetry.page(db.conn, first["cursor"], 2)["items"]] == [old, recent]
        with db.conn:
            db.conn.execute("UPDATE match_reports SET reported_at=0")
            db.conn.execute("UPDATE uploads SET created_at=0 WHERE id IN (?,?)", (old, expired))
        telemetry.prune(db.conn, cfg)
        assert shared.exists() and not single.exists()
        page = telemetry.page(db.conn, 0, 10)
        assert [i["id"] for i in page["items"]] == [recent]
        telemetry.delete_upload(db.conn, cfg, recent)
        assert not shared.exists()
        assert not telemetry.page(db.conn, 0, 1)["items"]
        # The first player's ordinary result remains usable when the other player arrives.
        assert db.submit_result(mid, b, **RESULT)["status"] == "verified"
        telemetry.store_report(db.conn, mid, b, dict(REPORT, local_slot=1, ping_avg=31, ping_max=36))
    with closing(Database(cfg.db_path)) as db:
        assert telemetry.page(db.conn, page["cursor"], 1)["items"][0]["slot"] == 1
        assert len(telemetry.page(db.conn, 0, 100)["items"]) == 1


def test_daily_retention(cfg, monkeypatch):
    with closing(Database(cfg.db_path)) as db:
        mid, (a, _) = game(db)
        _, path = attachment(db, cfg, a, mid)
        with db.conn:
            db.conn.execute("UPDATE uploads SET created_at=?", (time.time() - 2 * 86400,))
        telemetry.prune(db.conn, cfg)
        assert path.is_file()
        calls = []

        async def sleep(seconds):
            calls.append(seconds)
            if len(calls) == 2:
                raise asyncio.CancelledError

        monkeypatch.setattr(asyncio, "sleep", sleep)
        with pytest.raises(asyncio.CancelledError):
            asyncio.run(telemetry.daily_prune(db.conn, replace(cfg, telemetry_keep_days=1)))
        assert calls == [86400, 86400] and not path.exists()


def test_room_slot_and_schema(cfg):
    with closing(Database(cfg.db_path)) as db:
        ids = ["a", "b", "c", "d"]
        mid = db.create_match("friendly", *ids[:2], 1001, 6, room_id="room", players=ids)
        db.submit_result(mid, "d", **RESULT, stocks=[1, 0, 0, 0])
        sample = dict(REPORT, mode="room", player_count=4, local_slot=3, own_fps=54.8, ahead_avg=-4.25)
        for updates in ({"own_fps": -1}, {"ahead_avg": 65}, {"ahead_avg": "4"}, {"local_slot": 2}, {"build_id": 0}, {"relayed": True}, {"stalls": -1},
                        {"mode": "unknown"}, {"ping_max": "12"}, {"checkpoint_hash": "userpath"},
                        {"ip": "127.0.0.1"}, {"extra": "x" * 8193}, {"avg_fps": float("nan")}):
            with pytest.raises(ValueError):
                telemetry.store_report(db.conn, mid, "d", dict(sample, **updates))
        assert not telemetry.page(db.conn, 0, 10)["items"]
        telemetry.store_report(db.conn, mid, "d", sample)
        assert telemetry.page(db.conn, 0, 1)["items"][0]["netcode"] == sample
        db.abort_room_match(mid)
        late = dict(RESULT, stocks=[1, 0, 0, 0])
        assert db.submit_result(mid, "c", **late)["status"] == "disconnected"
        telemetry.store_report(db.conn, mid, "c", dict(sample, local_slot=2), SimpleNamespace(**late))
        assert [i["slot"] for i in telemetry.page(db.conn, 0, 10)["items"]] == [3, 2]


def test_result_and_consent(cfg):
    from fastapi.testclient import TestClient
    from sloppi_server.app import create_app

    app = create_app(replace(cfg, daily_upload_quota_bytes=cfg.max_logtail_bytes), start_udp=False)
    db = app.state.db
    mid, (a, b) = game(db)
    url = f"/v1/matches/{mid}/result"
    with TestClient(app) as client:
        ha, hb = (headers(db.issue_token(uid, 60)) for uid in (a, b))
        for bad in [None, [], dict(REPORT, name="private"), dict(REPORT, mode="x" * 8193)]:
            r = client.post(url, headers=ha, json=dict(RESULT, netcode=bad))
            assert r.status_code == 400 and r.json()["detail"]["result"]["status"] == "pending_opponent"
            assert db.conn.execute("SELECT netcode_json FROM match_reports").fetchone()[0] is None
        assert client.post(url, headers=ha, json=dict(RESULT, netcode=REPORT)).status_code == 200
        r = client.post(url, headers=hb, json=dict(RESULT, netcode=dict(REPORT, local_slot=0)))
        assert r.status_code == 400 and r.json()["detail"]["result"]["status"] == "verified"
        assert db.get_leaderboard()[0]["wins"] == 1
        assert client.post(url, headers=hb, json=dict(RESULT, netcode=dict(REPORT, local_slot=1))).status_code == 200
        items = client.get(ADMIN, headers=headers(cfg.admin_token)).json()["items"]
        assert [i["slot"] for i in items] == [0, 1]
        assert all(a not in json.dumps(i) and b not in json.dumps(i) for i in items)

        def send(kind="logtail", size=1):
            return client.post(f"/v1/uploads/{kind}", headers=allowed(db, a, kind), data={"match_id": mid},
                               files={"file": ("file", b"t" * size)})

        assert send().status_code == 403
        choose(db, a, True, False)
        assert send().status_code == 403
        choose(db, a, False, True)
        assert send("replay").status_code == 403
        assert send(size=cfg.max_logtail_bytes + 1).status_code == 413
        assert send(size=cfg.max_logtail_bytes).status_code == 200
        assert send().status_code == send("debug").status_code == 429
        choose(db, a, False, False)  # withdrawn: refused before anything else is looked at
        assert send().status_code == send("debug").status_code == 403


@pytest.mark.parametrize("kind", ["debug", "logtail", "replay"])
def test_consent_withdrawn_during_an_upload(cfg, monkeypatch, kind):
    from fastapi.testclient import TestClient
    from starlette.datastructures import UploadFile
    from sloppi_server.app import create_app

    app = create_app(cfg, start_udp=False)
    db = app.state.db
    mid, (a, _) = game(db)
    choose(db, a, True, True)
    read = UploadFile.read

    async def read_then_withdraw(self, size=-1):
        data = await read(self, size)
        choose(db, a, False, False)
        return data

    monkeypatch.setattr(UploadFile, "read", read_then_withdraw)
    with TestClient(app) as client:
        r = client.post(f"/v1/uploads/{kind}", headers=allowed(db, a, kind), data={"match_id": mid}, files={"file": ("f", b"x")})
        assert r.status_code == 403
        assert not db.conn.execute("SELECT 1 FROM uploads").fetchone()
    assert not [p for p in cfg.upload_dir.rglob("*") if p.is_file()]


@pytest.mark.parametrize("shared", [False, True])
@pytest.mark.parametrize("kind", ["debug", "logtail", "replay"])
def test_consent_withdrawn_while_an_upload_is_stored(cfg, monkeypatch, kind, shared):
    """The setting changes after the last check and before the row is written."""
    from fastapi.testclient import TestClient
    from sloppi_server.app import create_app

    app = create_app(cfg, start_udp=False)
    db = app.state.db
    mid, (a, b) = game(db)
    for uid in (a, b):
        choose(db, uid, True, True)

    def send(client, uid):
        return client.post(f"/v1/uploads/{kind}", headers=allowed(db, uid, kind), data={"match_id": mid}, files={"file": ("f", b"x")})

    quota = db.daily_upload_bytes

    def ask_then_withdraw(uid):
        if uid == a:
            choose(db, a, kind != "replay", kind == "replay")  # only the other setting stays on
        return quota(uid)

    monkeypatch.setattr(db, "daily_upload_bytes", ask_then_withdraw)
    with TestClient(app) as client:
        if shared:  # another player sent the same bytes, and theirs stay
            assert send(client, b).status_code == 200
        assert send(client, a).status_code == 403
        assert [r[0] for r in db.conn.execute("SELECT user_id FROM uploads")] == ([b] if shared else [])
    assert len([p for p in cfg.upload_dir.rglob("*") if p.is_file()]) == shared


def test_admin_routes(cfg):
    from fastapi.testclient import TestClient
    from sloppi_server.app import create_app

    auth = headers(cfg.admin_token)
    with TestClient(create_app(replace(cfg, admin_token=""), start_udp=False)) as client:
        assert client.get(ADMIN, headers=auth).status_code == 404
        assert client.delete(ADMIN + "/uploads/1", headers=auth).status_code == 404
    app = create_app(cfg, start_udp=False)
    db = app.state.db
    mid, (a, b) = game(db)
    expired, path = attachment(db, cfg, a, mid, b"expire at startup")
    with db.conn:
        db.conn.execute("UPDATE uploads SET created_at=0 WHERE id=?", (expired,))
    with TestClient(app) as client:
        assert not path.exists()
        uid, path = attachment(db, cfg, b, mid)
        url = f"{ADMIN}/uploads/{uid}"
        for h in ({}, headers(secrets.token_urlsafe()), headers(db.issue_token(a, 60))):
            assert client.get(ADMIN, headers=h).status_code == 401
            assert client.get(url, headers=h).status_code == 401
            assert client.delete(url, headers=h).status_code == 401
            assert client.delete(ADMIN + "/reports/1", headers=h).status_code == 401
        assert client.get(url, headers=auth).content == b"sample"
        assert client.delete(url, headers=auth).status_code == 204
        assert not path.exists()
        assert client.get(url, headers=auth).status_code == 404


def test_pull_live_server(cfg, tmp_path):
    import uvicorn
    from sloppi_server.app import create_app

    app = create_app(cfg, start_udp=False)
    db = app.state.db
    mid, (a, b) = game(db)
    db.submit_result(mid, a, **RESULT)
    telemetry.store_report(db.conn, mid, a, REPORT)
    uid, path = attachment(db, cfg, a, mid)
    day = datetime.fromtimestamp(telemetry.page(db.conn, 0, 1)["items"][0]["created_at"], timezone.utc)
    dest = tmp_path / "local"
    folder = dest / day.date().isoformat()
    server = uvicorn.Server(uvicorn.Config(app, log_config=None, access_log=False))
    with socket.socket() as sock:
        sock.bind(("127.0.0.1", 0))
        thread = threading.Thread(target=server.run, kwargs={"sockets": [sock]}, daemon=True)
        thread.start()
        try:
            for _ in range(200):
                if server.started:
                    break
                time.sleep(0.025)
            assert server.started
            url = f"http://127.0.0.1:{sock.getsockname()[1]}"
            cmd = [sys.executable, str(PULL), "--server", url, "--dest", str(dest)]

            def run(*args):
                return subprocess.run(cmd + list(args), capture_output=True, timeout=20)

            path.write_bytes(b"broken")
            assert run("--prune").returncode != 0
            assert not (dest / "cursor.json").exists()
            assert len(telemetry.page(db.conn, 0, 10)["items"]) == 2
            path.write_bytes(b"sample")
            assert run().returncode == run().returncode == 0
            local = folder / mid / f"debug-{uid}.bin"
            assert local.read_bytes() == path.read_bytes()
            local.write_bytes(b"broken")
            assert run("--prune").returncode == 0
            assert not path.exists() and local.read_bytes() == b"sample"
            assert not telemetry.page(db.conn, 0, 10)["items"]
            assert db.submit_result(mid, b, **RESULT)["status"] == "verified"
            telemetry.store_report(db.conn, mid, b, dict(REPORT, local_slot=1))
            assert run("--prune").returncode == run("--prune").returncode == 0
            lines = (folder / "reports.jsonl").read_text().splitlines()
            assert [json.loads(line)["slot"] for line in lines] == [0, 1]
            assert not telemetry.page(db.conn, 0, 10)["items"]
        finally:
            server.should_exit = True
            thread.join(timeout=10)
