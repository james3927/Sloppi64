"""Independent tests for the request budget, persistence and background jobs."""
from __future__ import annotations

import asyncio
import json
import sqlite3
import time
from dataclasses import replace
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import AsyncMock
from urllib.parse import parse_qs, urlsplit

import httpx
import pytest
from cryptography.fernet import Fernet

from sloppi_server.config import Settings
from sloppi_server.db import Database
from sloppi_server.startgg import StartGG, StartGGError, TokenBucket, event_slug
from sloppi_server.startgg_play import SetPlay
from sloppi_server.startgg_sets import get_set, overdue


def test_rate_limiter():
    elapsed = 0

    async def sleep(seconds):
        nonlocal elapsed
        elapsed += seconds

    async def scenario():
        bucket = TokenBucket(2, lambda: elapsed, sleep)
        await bucket.acquire()
        await bucket.acquire()
        assert elapsed == 0
        await bucket.acquire()
        assert elapsed == 30
        bucket.backoff("5")
        with pytest.raises(StartGGError) as error:
            await bucket.acquire()
        assert error.value.status == 429
        await sleep(5)
        await bucket.acquire()
        assert elapsed == 60
        fast = TokenBucket(60, lambda: elapsed, sleep)
        for _ in range(81):
            await fast.acquire()
        assert elapsed >= 120

    asyncio.run(scenario())


def test_link_cancellation_and_opt_in(tmp_path, monkeypatch):
    monkeypatch.delenv("SLOPPI_STARTGG_TEST_LINK", raising=False)
    assert not Settings.from_env().startgg_test_link
    monkeypatch.setenv("SLOPPI_STARTGG_TEST_LINK", "1")
    cfg = replace(Settings.from_env(), startgg_api_url="http://mock/gql/alpha",
                  startgg_oauth_token_url="http://mock/oauth/access_token",
                  startgg_oauth_authorize_url="http://mock/oauth/authorize",
                  startgg_client_id="stub", startgg_client_secret="stub", token_enc_key=Fernet.generate_key().decode(),
                  public_base_url="http://mock", startgg_redirect_uri="http://mock/callback")
    assert cfg.startgg_test_link
    db = Database(tmp_path / "link.db")
    uid = db.create_user("AA", "test-only")["id"]

    async def scenario():
        def handle(request):
            if request.url.path == "/oauth/access_token":
                api.unlink(uid)
                return httpx.Response(200, json=dict(access_token="mock", expires_in=60))
            return httpx.Response(200, json={"data": {"currentUser": {"id": 1001, "player": {"gamerTag": "AA"}}}})

        api = StartGG(db.conn, cfg, httpx.MockTransport(handle))
        for expire in (True, False):
            code = api.start_link(uid)["code"]
            state = parse_qs(urlsplit(api.authorize(code)).query)["state"][0]
            with pytest.raises(StartGGError):
                api.authorize(code)
            if expire:
                with db.conn:
                    db.conn.execute("UPDATE startgg_link_codes SET expires_at=0")
            with pytest.raises(StartGGError) as error:
                await api.callback("stub", state)
            assert error.value.status == 400
            assert api.status(uid) == dict(linked=False, pending=False, startgg_user_id=None, gamer_tag=None)
        await api.http.aclose()

    try:
        asyncio.run(scenario())
    finally:
        db.close()


def test_web_state_session_and_inflight_cancellation(tmp_path):
    cfg = replace(Settings.from_env(), startgg_client_id="stub", startgg_client_secret="stub",
                  public_base_url="https://mock", startgg_redirect_uri="https://mock/callback",
                  startgg_oauth_token_url="https://mock/token", startgg_api_url="https://mock/gql",
                  token_enc_key=Fernet.generate_key().decode())
    db = Database(tmp_path / "web.db")
    uid = db.create_user("Web", "test-only")["id"]
    first, second = db.issue_token(uid, 3600), db.issue_token(uid, 3600)

    async def scenario():
        calls = []

        def handle(request):
            calls.append(request.url.path)
            if request.url.path == "/token":
                if len(calls) == 1:
                    db.revoke_token(first)
                return httpx.Response(200, json=dict(access_token="mock", expires_in=60))
            return httpx.Response(200, json={"data": {"currentUser": {"id": 11, "player": {"gamerTag": "Web"}}}})

        api = StartGG(db.conn, cfg, httpx.MockTransport(handle))

        def begin(session):
            return parse_qs(urlsplit(api.authorize_web(uid, session)).query)["state"][0]

        try:
            state = begin(first)
            for wrong in ("", second):
                with pytest.raises(StartGGError):
                    await api.callback("stub", state, session=wrong)
            assert not calls
            with pytest.raises(StartGGError, match="cancelled"):
                await api.callback("stub", state, session=first)
            assert not api.status(uid)["linked"]
            with pytest.raises(StartGGError):
                begin(first)
            state = begin(second)
            assert await api.callback("stub", state, session=second) == "Web"
            with pytest.raises(StartGGError):
                await api.callback("stub", state, session=second)
            assert api.status(uid)["linked"] and calls == ["/token", "/gql"] * 2
            begin(second)
            db.delete_user(uid)
            assert not db.conn.execute("SELECT 1 FROM startgg_web_states").fetchone()
            assert not api.status(uid)["linked"] and db.resolve_token(second) is None
        finally:
            await api.http.aclose()

    try:
        asyncio.run(scenario())
    finally:
        db.close()


def test_upgrade(tmp_path):
    path = tmp_path / "old.db"
    old = sqlite3.connect(path)
    old.execute("CREATE TABLE matches (id TEXT PRIMARY KEY, status TEXT)")
    old.execute("INSERT INTO matches VALUES('legacy', 'verified')")
    old.commit()
    old.close()
    for _ in range(2):
        db = Database(path)
        row = db.conn.execute("SELECT status,set_id,game_number FROM matches").fetchone()
        assert tuple(row) == ("verified", None, None)
        db.close()


@pytest.mark.parametrize("outcome", ["reported", "failure", "dispute", "disconnected", "draw", "late"])
def test_encrypted_import_and_game_transitions(tmp_path, outcome):
    db = Database(tmp_path / "sets.db")
    fixture = json.loads((Path(__file__).parent / "fixtures/startgg_event.json").read_text())
    fixture["event"]["sets"]["pageInfo"] = {"totalPages": 1}
    cfg = replace(Settings.from_env(), startgg_api_url="http://mock/gql/alpha",
                  startgg_oauth_token_url="http://mock/oauth/access_token",
                  startgg_oauth_authorize_url="http://mock/oauth/authorize",
                  startgg_client_id="stub", startgg_client_secret="stub", token_enc_key=Fernet.generate_key().decode(),
                  public_base_url="http://mock", startgg_redirect_uri="http://mock/callback")
    calls = []
    mutations = []

    def handle(request):
        calls.append(request.url.path)
        body = json.loads(request.content)
        if request.url.path.startswith("/oauth/"):
            refresh = request.url.path == "/oauth/refresh"
            if refresh:
                assert body["refresh_token"] == "mock-refresh"
            return httpx.Response(200, json=dict(access_token="mock-renewed" if refresh else "mock-initial",
                                                 refresh_token="mock-refresh", expires_in=3600))
        if "reportBracketSet" in body["query"]:
            assert request.headers["Authorization"] == "Bearer mock-renewed"
            mutations.append(body["variables"])
            if outcome == "failure":
                return httpx.Response(503)
            return httpx.Response(200, json={"data": {"reportBracketSet": [{"id": "s1", "state": 3}]}})
        return httpx.Response(200, json={"data": fixture})

    async def scenario():
        api = StartGG(db.conn, cfg, httpx.MockTransport(handle))
        a, b = [db.create_user(tag, "test-only")["id"] for tag in ("AA", "BB")]
        code = api.start_link(a)["code"]
        state = parse_qs(urlsplit(api.authorize(code)).query)["state"][0]
        with pytest.raises(StartGGError):
            await api.callback("stub", "other")
        assert not calls
        assert await api.callback("stub", state) == "Foxy"
        with pytest.raises(StartGGError):
            await api.callback("stub", state)
        assert api.status(a)["linked"] and not api.status(a)["pending"]
        blob = db.conn.execute("SELECT credentials FROM startgg_links").fetchone()[0]
        assert b"mock-initial" not in blob and b"mock-refresh" not in blob
        tokens = json.loads(api.cipher.decrypt(blob))
        api.save_link(a, 1001, "Foxy", dict(tokens, expires_at=0))
        api.save_link(b, 1002, "Falco", dict(access_token="mock-player", expires_at=time.time()+600))
        slug = fixture["event"]["slug"]
        rules = dict(best_of=3, stage_kinds=[6, 49, 16], time_minutes=8)
        with pytest.raises(StartGGError) as error:
            await api.sync(b, slug=slug, rules=rules)
        assert error.value.status == 403
        event, _ = await api.sync(a, slug=slug, rules=rules)
        assert calls.count("/oauth/refresh") == 1
        hub = SimpleNamespace(online={a: "first", b: "second"}, send=AsyncMock())
        play = SetPlay(hub, api)
        for game, winner in enumerate((1, 0, 1), start=1):
            bracket = get_set(db.conn, "s1")
            assert bracket.game == game
            assert bracket.pairing(0)["stage_picker"] == (None, "me", "opponent")[game-1]
            mid = db.create_match("direct", a, b, 123, 6, "s1", game)
            if outcome == "disconnected":
                await play.disconnected(a)
                break
            if outcome == "draw":
                winner = -1
            assert db.submit_result(mid, a, winner, "stocks", 99, "deadbeef", 1, 0)["status"] == "pending_opponent"
            if outcome == "late":
                with db.conn:
                    db.conn.execute("UPDATE match_reports SET reported_at=0")
                assert overdue(db.conn, time.time()) == ["s1"]
            hash_b = "cafebabe" if outcome == "dispute" else "DEADBEEF"
            result = db.submit_result(mid, b, winner, "stocks", 99, hash_b, 1, 0)
            await play.finished(result["set_id"])
            retry = db.submit_result(mid, b, 0, "stocks", 99, "12345678", 1, 0)
            assert "set_id" not in retry and retry["status"] == result["status"]
            assert hub.send.await_count == 2 * game
            await api.sync(a, event_id=event["id"])
            if outcome in ("dispute", "draw", "late"):
                assert result["winner_user_id"] is None
                break
            assert result["status"] == "verified"
        final = get_set(db.conn, "s1")
        assert final.status == ("complete" if outcome == "reported" else "needs_to")
        assert bool(final.row["reported"]) == (outcome == "reported")
        if outcome in ("reported", "failure"):
            assert play.my_sets(b)[0]["score"] == [2, 1]
            assert len(mutations) == 1 and mutations[0]["winnerId"] == 202
            assert [g["winnerId"] for g in mutations[0]["gameData"]] == [202, 201, 202]
        else:
            assert not mutations and final.scores == [0, 0]
        api.unlink(a)
        assert not api.status(a)["linked"]
        assert not db.conn.execute("SELECT 1 FROM startgg_links WHERE user_id=?", (a,)).fetchone()
        await api.http.aclose()

    try:
        asyncio.run(scenario())
    finally:
        db.close()


def test_polling_pagination_and_stale_snapshot(tmp_path):
    db = Database(tmp_path / "poll.db")
    fixture = json.loads((Path(__file__).parent / "fixtures/startgg_event.json").read_text())
    event = fixture["event"]
    node = event["sets"]["nodes"][0]
    pages = []
    completed = asyncio.Event()

    def handle(request):
        page = json.loads(request.content)["variables"]["page"]
        pages.append(page)
        if page == 2:
            completed.set()
        item = dict(node, id=f"s{page}")
        if len(pages) >= 3 and page == 2:
            return httpx.Response(429, headers={"Retry-After": "20"})
        sets = dict(nodes=[item], pageInfo={"totalPages": 2})
        return httpx.Response(200, json={"data": {"event": dict(event, sets=sets)}})

    async def scenario():
        cfg = replace(Settings.from_env(), token_enc_key=Fernet.generate_key().decode(), startgg_sync_seconds=0.01,
                      startgg_api_url="http://mock/gql/alpha")
        api = StartGG(db.conn, cfg, httpx.MockTransport(handle))
        me = db.create_user("TO", "test-only")["id"]
        api.save_link(me, 1000, "TO", dict(access_token="mock", expires_at=time.time()+60))
        rules = dict(best_of=3, stage_kinds=[6], time_minutes=8)
        summary, _ = await api.sync(me, slug=event_slug(event["slug"]), rules=rules)
        assert summary["sets"] == 2 and pages == [1, 2]
        completed.clear()
        node["fullRoundText"] = "Stale partial page"
        task = asyncio.create_task(SetPlay(None, api).poll())
        try:
            await asyncio.wait_for(completed.wait(), 2)
            await asyncio.sleep(0.04)
            assert pages == [1, 2, 1, 2]
            assert get_set(db.conn, "s1").row["round_text"] == "Winners Round 1"
            assert "rate limited" in api.events(me)[0]["last_error"]
        finally:
            task.cancel()
            await asyncio.gather(task, return_exceptions=True)
            await api.http.aclose()

    try:
        asyncio.run(scenario())
    finally:
        db.close()


def test_no_reports_and_late_results(tmp_path):
    db = Database(tmp_path / "late.db")
    cfg = replace(Settings.from_env(), token_enc_key=Fernet.generate_key().decode(), startgg_api_url="http://mock")
    fixture = json.loads((Path(__file__).parent / "fixtures/startgg_event.json").read_text())
    fixture["event"]["sets"]["pageInfo"] = {"totalPages": 1}

    async def scenario():
        api = StartGG(db.conn, cfg, httpx.MockTransport(lambda request: httpx.Response(200, json={"data": fixture})))
        a, b = [db.create_user(tag, "test-only")["id"] for tag in ("AA", "BB")]
        for uid, ext in ((a, 1001), (b, 1002)):
            api.save_link(uid, ext, "stub", dict(access_token="mock", expires_at=time.time()+60))
        await api.sync(a, slug=fixture["event"]["slug"], rules=dict(best_of=3, stage_kinds=[6], time_minutes=8))
        peer = SimpleNamespace(build_id=1, exact_id=1)
        hub = SimpleNamespace(can_meet=lambda a, b: True, online={a: peer, b: peer}, send=AsyncMock(), leave_queues=lambda uid: None, _pair=AsyncMock(),
                              outdated=lambda build_id: False)
        play = SetPlay(hub, api)
        msg = dict(type="set_ready", set_id="s1", game_number=1, fkind=0, costume=0)
        assert (await play.message(b, msg))["type"] == "set_waiting"
        assert (await play.message(a, dict(msg, stage_kind=6)))["type"] == "error"
        assert await play.message(a, msg) is None
        assert hub._pair.await_args.args[:2] == (a, b)
        assert hub._pair.await_args.kwargs["preferred_stage"] == 6
        mid = db.create_match("direct", a, b, 1, 6, "s1", 1)
        assert overdue(db.conn, time.time()+480) == []
        assert overdue(db.conn, time.time()+600) == ["s1"]
        await play.fail("s1", "Missing reports")
        for uid in (a, b):
            assert db.submit_result(mid, uid, 0, "stocks", 123, "deadbeef", 1, 0)["status"] == "disputed"
        assert get_set(db.conn, "s1").scores == [0, 0]
        assert play.my_sets(a)[0]["status"] == "needs_to"
        await api.http.aclose()

    try:
        asyncio.run(scenario())
    finally:
        db.close()


def test_warmup_disconnect_between_tournament_games(tmp_path):
    db = Database(tmp_path / "warmup.db")
    cfg = replace(Settings.from_env(), token_enc_key=Fernet.generate_key().decode(), startgg_api_url="http://mock")
    fixture = json.loads((Path(__file__).parent / "fixtures/startgg_event.json").read_text())
    fixture["event"]["sets"]["pageInfo"] = {"totalPages": 1}

    async def scenario():
        api = StartGG(db.conn, cfg, httpx.MockTransport(lambda request: httpx.Response(200, json={"data": fixture})))
        a, b = [db.create_user(tag, "test-only")["id"] for tag in ("AA", "BB")]
        for uid, ext in ((a, 1001), (b, 1002)):
            api.save_link(uid, ext, "stub", dict(access_token="mock", expires_at=time.time()+60))
        rules = dict(best_of=3, stage_kinds=[6, 49], time_minutes=8)
        await api.sync(a, slug=fixture["event"]["slug"], rules=rules)
        peer = SimpleNamespace(build_id=1, exact_id=1)
        hub = SimpleNamespace(can_meet=lambda a, b: True, online={a: peer, b: peer}, send=AsyncMock(), leave_queues=lambda uid: None, _pair=AsyncMock(),
                              outdated=lambda build_id: False)
        play = SetPlay(hub, api)
        mid = db.create_match("direct", a, b, 1, 6, "s1", 1)
        for uid in (a, b):
            db.submit_result(mid, uid, 0, "stocks", 99, "deadbeef", 1, 0)
        before = get_set(db.conn, "s1")
        assert before.status == "in_progress" and before.game == 2 and before.picker == 1
        ready = dict(type="set_ready", set_id="s1", game_number=2, friendly=True, fkind=1, costume=0)
        assert (await play.message(a, dict(ready, stage_kind=49)))["type"] == "set_waiting"
        await play.disconnected(a)
        assert a not in play.waiting
        assert (await play.message(b, ready))["type"] == "set_waiting"
        await play.message(a, dict(ready, stage_kind=49))
        assert hub._pair.await_args.kwargs["preferred_stage"] == 49
        assert hub._pair.await_args.kwargs["bracket"] is None
        await play.disconnected(b)
        assert get_set(db.conn, "s1").row == before.row
        hub.send.assert_not_awaited()
        await api.http.aclose()

    try:
        asyncio.run(scenario())
    finally:
        db.close()


def test_beta_rules_default_and_old_event_is_timed_as_eight_minutes(tmp_path):
    from sloppi_server.startgg_routes import ImportEvent
    rules = ImportEvent(event="tournament/x/event/y").model_dump(exclude={"event"})
    assert rules["stocks"] == 4 and rules["time_minutes"] == 8
    db = Database(tmp_path / "old.db")
    cfg = replace(Settings.from_env(), token_enc_key=Fernet.generate_key().decode(), startgg_api_url="http://mock")
    fixture = json.loads((Path(__file__).parent / "fixtures/startgg_event.json").read_text())
    fixture["event"]["sets"]["pageInfo"] = {"totalPages": 1}

    async def scenario():
        api = StartGG(db.conn, cfg, httpx.MockTransport(lambda request: httpx.Response(200, json={"data": fixture})))
        a, b = [db.create_user(tag, "test-only")["id"] for tag in ("AA", "BB")]
        for uid, ext in ((a, 1001), (b, 1002)):
            api.save_link(uid, ext, "stub", dict(access_token="mock", expires_at=time.time()+60))
        # Stored before the beta lock, with 3 minutes: the game still plays 8.
        await api.sync(a, slug=fixture["event"]["slug"], rules=dict(best_of=3, stocks=3, stage_kinds=[6], time_minutes=3))
        mid = db.create_match("direct", a, b, 1, 6, "s1", 1)
        with db.conn:
            db.conn.execute("UPDATE matches SET created_at=created_at-360 WHERE id=?", (mid,))
        now = time.time()
        assert overdue(db.conn, now) == []  # 6 minutes in: not late
        assert overdue(db.conn, now + 2*60 + 91) == ["s1"]  # past 8 minutes plus grace
        assert db.submit_result(mid, a, 0, "stocks", 99, "deadbeef", 2, 0)["status"] == "pending_opponent"
        result = db.submit_result(mid, b, 0, "stocks", 99, "deadbeef", 2, 0)
        assert result["status"] == "verified", result
        assert get_set(db.conn, "s1").scores == [1, 0]
        await api.http.aclose()

    try:
        asyncio.run(scenario())
    finally:
        db.close()
