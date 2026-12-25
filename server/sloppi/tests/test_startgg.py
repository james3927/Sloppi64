"""Offline R7 tests. Both upstream endpoints use the same in-process ASGI mock."""
from __future__ import annotations

import json
import time
from dataclasses import replace
from urllib.parse import parse_qs, urlsplit

import httpx
import pytest
from cryptography.fernet import Fernet
from fastapi.testclient import TestClient

from mock_startgg import create_mock
from test_sloppi_server import make_settings, register_user
from sloppi_server.app import create_app

BASE = "/v1/startgg"
EVENTS = BASE + "/events"
SLUG = "tournament/remix-weekly/event/singles"
RULES = dict(event=SLUG, best_of=3, stocks=4, time_minutes=8, stage_kinds=[6, 49, 16], region="default")
READY = dict(type="set_ready", set_id="s1", game_number=1, fkind=0, costume=1, tap_jump_disabled=0, stage_kind=None)
RESULT = dict(winner_slot=0, end_reason="stocks", final_tick=100, final_full_hash="deadbeef",
              stocks_p1=2, stocks_p2=0)


def auth(token):
    return {"Authorization": f"Bearer {token}"}


@pytest.fixture
def server(tmp_path):
    mock = create_mock()
    settings = replace(make_settings(tmp_path), startgg_test_link=True, token_enc_key=Fernet.generate_key().decode(),
                       startgg_api_url="http://mock/gql/alpha", startgg_oauth_token_url="http://mock/oauth/access_token",
                       startgg_oauth_authorize_url="http://mock/oauth/authorize",
                       startgg_client_id="stub", startgg_client_secret="stub",
                       startgg_redirect_uri="http://testserver/v1/startgg/oauth/callback",
                       public_base_url="http://testserver")
    app = create_app(settings, start_udp=False, startgg_transport=httpx.ASGITransport(app=mock))
    with TestClient(app) as client:
        yield client, mock


def linked(client, tag, external, access="mock"):
    _, tok = register_user(client, tag)
    body = dict(startgg_user_id=external, gamer_tag=tag, access_token=access)
    response = client.post(BASE + "/test/link", headers=auth(tok), json=body)
    assert response.status_code == 200 and response.json()["linked"]
    assert "access_token" not in response.text
    return tok


def imported(client, best_of=3):
    organizer = linked(client, "Host", 1000, "mock-organizer")
    a = linked(client, "Alpha", 1001)
    b = linked(client, "Beta", 1002)
    res = client.post(EVENTS, json=dict(RULES, best_of=best_of, event="https://www.start.gg/" + SLUG + "/brackets"),
                      headers=auth(organizer))
    assert res.status_code == 200, res.text
    assert res.json()["name"] == "Remix Weekly #1" and res.json()["sets"] == 1
    return organizer, a, b, EVENTS + "/" + res.json()["id"]


def mine(client, token):
    return client.get(BASE + "/my-sets", headers=auth(token)).json()["sets"]


def socket(client, token):
    return client.websocket_connect("/v1/ws?token=" + token + "&build_id=123")


def start_game(one, two, game=1, stage1=None, stage2=None):
    two.send_json(dict(READY, game_number=game, fkind=5, stage_kind=stage2))
    assert two.receive_json() == dict(type="set_waiting", set_id="s1", opponent_tag="Foxy")
    one.send_json(dict(READY, game_number=game, stage_kind=stage1))
    pa, pb = one.receive_json(), two.receive_json()
    assert pa["type"] == pb["type"] == "match_paired"
    assert pa["slot"] == 0 and pb["slot"] == 1
    assert pa["p2_fkind"] == 5 and pb["p1_costume"] == 1
    assert pa["match_id"] == pb["match_id"] and pa["session_token"] == pb["session_token"]
    assert pa["set"]["game_number"] == game and pa["set"]["set_id"] == "s1"
    assert pa["set"]["stage_kinds"] == [6, 49, 16]
    assert pa["stage_kind"] == pb["stage_kind"] == (stage1 or stage2 or 6)
    return pa, pb


def submit(client, match, player, **changes):
    response = client.post("/v1/matches/" + match["match_id"] + "/result", headers=auth(player),
                           json=dict(RESULT, **changes))
    assert response.status_code == 200
    return response.json()["status"]


def test_oauth_code_exchange_refresh_and_unlink(server):
    client, mock = server
    _, token = register_user(client, "Alpha")
    headers = auth(token)
    status = BASE + "/link/status"
    callback = BASE + "/oauth/callback"
    body = client.post(BASE + "/link/start", headers=headers).json()
    assert body["expires_in"] == 600 and len(body["code"]) == 6
    assert body["url"] == "http://testserver/link?code=" + body["code"]
    assert client.get(status, headers=headers).json()["pending"]
    redirect = client.get(body["url"], follow_redirects=False)
    params = parse_qs(urlsplit(redirect.headers["location"]).query)
    assert params["scope"] == ["user.identity tournament.manager tournament.reporter"]
    assert client.get(body["url"], follow_redirects=False).status_code == 400
    assert client.get(callback, params=dict(code="stub", state="wrong")).status_code == 400
    assert mock.state.calls == 0
    fields = dict(code="stub", state=params["state"][0])
    response = client.get(callback, params=fields)
    assert response.text == "Linked as Foxy. Go back to the game."
    assert client.get(callback, params=fields).status_code == 400
    assert client.get(status, headers=headers).json() == dict(
        linked=True, gamer_tag="Foxy", startgg_user_id=1001, pending=False)
    db = client.app.state.db.conn
    cipher = Fernet(client.app.state.settings.token_enc_key.encode())
    blob = db.execute("SELECT credentials FROM startgg_links").fetchone()[0]
    tokens = json.loads(cipher.decrypt(blob))
    for key in ("access_token", "refresh_token"):
        assert tokens[key].encode() not in blob and tokens[key] not in response.text
    tokens["expires_at"] = time.time() - 1
    with db:
        db.execute("UPDATE startgg_links SET credentials=?", (cipher.encrypt(json.dumps(tokens).encode()),))
    assert client.post(EVENTS, headers=headers, json=RULES).status_code == 200
    assert mock.state.refreshes == 1
    updated = json.loads(cipher.decrypt(db.execute("SELECT credentials FROM startgg_links").fetchone()[0]))
    assert updated["access_token"] != tokens["access_token"] and updated["expires_at"] > time.time()
    assert client.delete(BASE + "/link", headers=headers).json() == {"linked": False}
    assert db.execute("SELECT COUNT(*) FROM startgg_links").fetchone()[0] == 0
    assert not client.get(status, headers=headers).json()["linked"]


def test_expired_state_and_disabled_test_link(server, tmp_path):
    client, mock = server
    _, token = register_user(client, "Time")
    pending = client.post(BASE + "/link/start", headers=auth(token)).json()
    redirect = client.get(pending["url"], follow_redirects=False)
    state = parse_qs(urlsplit(redirect.headers["location"]).query)["state"][0]
    with client.app.state.db.conn as db:
        db.execute("UPDATE startgg_link_codes SET expires_at=0")
    assert client.get(BASE + "/oauth/callback", params=dict(state=state, code="stub")).status_code == 400
    assert not client.get(BASE + "/link/status", headers=auth(token)).json()["pending"]
    assert mock.state.calls == 0
    app = create_app(make_settings(tmp_path / "disabled"), False, startgg_transport=httpx.ASGITransport(app=mock))
    with TestClient(app) as disabled:
        assert disabled.post(BASE + "/test/link", json={}).status_code == 404


def test_import_permissions_sync_presence_and_delete(server):
    c, mock = server
    host, a, b, event = imported(c)
    assert c.post(EVENTS, json=RULES, headers=auth(b)).status_code == 403
    beta = "Matches are 4 stocks and 8 minutes during the beta."
    for odd in (dict(stocks=3), dict(time_minutes=3), dict(stocks=99, time_minutes=99)):
        res = c.post(EVENTS, json=dict(RULES, **odd), headers=auth(host))
        assert res.status_code == 422 and beta in res.text
    assert c.get(EVENTS, headers=auth(a)).json() == {"events": []}
    assert c.post(event + "/sync", headers=auth(b)).status_code == 404
    assert c.get(event + "/attention", headers=auth(a)).status_code == 404
    assert c.delete(event, headers=auth(a)).status_code == 404
    assert mine(c, a) == [dict(set_id="s1", event_name="Remix Weekly #1", round_text="Winners Round 1",
                               opponent_tag="Falco", opponent_online=False, best_of=3, score=[0, 0], status="callable")]
    mock.state.fixture["event"]["sets"]["nodes"][0]["fullRoundText"] = "Final"
    assert c.post(event + "/sync", headers=auth(host)).json()["sets"] == 1
    with socket(c, b) as ws:
        assert ws.receive_json()["type"] == "welcome"
        row = mine(c, a)[0]
        assert row["opponent_online"] and row["round_text"] == "Final"
    assert "My imports" in c.get("/to").text
    assert c.post("/v1/auth/login", json=dict(friend_code="Host", password="supersecret1")).status_code == 200
    assert c.delete(event, headers=auth(host)).status_code == 200
    assert mine(c, a) == []


def test_pair_cancel_and_best_of_three_report(server):
    c, mock = server
    host, a, b, event = imported(c)
    with socket(c, host) as outsider, socket(c, a) as one, socket(c, b) as two:
        for ws in (outsider, one, two):
            assert ws.receive_json()["type"] == "welcome"
        outsider.send_json(READY)
        assert outsider.receive_json()["type"] == "error"
        one.send_json(READY)
        assert one.receive_json()["type"] == "set_waiting"
        assert mine(c, a)[0]["status"] == "waiting"
        assert mine(c, b)[0]["status"] == "callable"
        one.send_json({"type": "set_cancel", "set_id": "s1"})
        assert one.receive_json() == dict(type="set_cancelled", set_id="s1")
        assert mine(c, a)[0]["status"] == "callable"
        for game, winner, stage1, stage2, score in (
            (1, 0, None, None, [1, 0]), (2, 1, None, 49, [1, 1]), (3, 1, 16, None, [1, 2])
        ):
            if game == 2:
                for ws, stage in ((one, 49), (two, None), (two, 255)):
                    ws.send_json(dict(READY, game_number=game, stage_kind=stage))
                    assert ws.receive_json()["type"] == "error"
            pa, pb = start_game(one, two, game, stage1, stage2)
            assert pa["set"]["best_of"] == 3 and pb["set"]["score"] == pa["set"]["score"][::-1]
            assert pa["set"]["stage_picker"] == (None, "opponent", "me")[game - 1]
            one.send_json(dict(READY, game_number=game))
            assert one.receive_json()["type"] == "error"
            report = dict(winner_slot=winner, stocks_p1=0 if winner else 2, stocks_p2=2 if winner else 0)
            assert submit(c, pa, a, **report) == "pending_opponent"
            assert submit(c, pa, b, **report) == "verified"
            assert submit(c, pa, b, winner_slot=1-winner) == "verified"
            for slot, ws in enumerate((one, two)):
                update = ws.receive_json()
                assert update == dict(type="set_update", set_id="s1", score=score if not slot else score[::-1],
                                      next_game=game+1 if game < 3 else None, reported=game == 3,
                                      stage_picker=None if game == 3 else ("opponent" if slot == winner else "me"),
                                      status="in_progress" if game < 3 else "complete")
            assert c.post(event + "/sync", headers=auth(host)).status_code == 200
            assert mine(c, b)[0]["score"] == score[::-1]
            assert len(mock.state.reported) == int(game == 3)
    assert mock.state.report_auth == "Bearer mock-organizer"
    with TestClient(mock) as upstream:
        assert upstream.get("/_mock/reported").json() == [dict(setId="s1", winnerId=202, gameData=[
            dict(gameNum=1, winnerId=201, entrant1Score=2, entrant2Score=0),
            dict(gameNum=2, winnerId=202, entrant1Score=0, entrant2Score=2),
            dict(gameNum=3, winnerId=202, entrant1Score=0, entrant2Score=2),
        ])]
    assert mine(c, a)[0]["status"] == "complete"


@pytest.mark.parametrize("case", ["disagree", "disconnect", "missing", "failure"])
def test_attention_without_false_winners(server, case):
    c, mock = server
    host, a, b, event = imported(c, best_of=1)
    with socket(c, a) as one, socket(c, b) as two:
        one.receive_json()
        two.receive_json()
        pa, _ = start_game(one, two)
        assert submit(c, pa, a) == "pending_opponent"
        if case == "disconnect":
            two.close()
        elif case == "missing":
            with c.app.state.db.conn as db:
                db.execute("UPDATE match_reports SET reported_at=1")
        elif case == "disagree":
            assert submit(c, pa, b, final_full_hash="cafebabe") == "disputed"
        else:
            mock.state.fail_report = True
            assert submit(c, pa, b) == "verified"
        msg = one.receive_json()
        assert msg["status"] == "needs_to" and not msg["reported"]
        assert msg["score"] == ([1, 0] if case == "failure" else [0, 0])
        assert not mock.state.reported
        assert c.post(event + "/sync", headers=auth(host)).status_code == 200
        row = c.get(event + "/attention", headers=auth(host)).json()["sets"][0]
        assert row["set_id"] == "s1" and row["last_error"]
        if case != "failure":
            assert submit(c, pa, b) == "disputed"
        assert not mock.state.reported


def test_backoff_is_shared(server):
    c, mock = server
    host, _, _, event = imported(c)
    mock.state.rate_limited = True
    assert c.post(event + "/sync", headers=auth(host)).status_code == 429
    calls = mock.state.calls
    mock.state.rate_limited = False
    assert c.post(EVENTS, headers=auth(host), json=RULES).status_code == 429
    assert mock.state.calls == calls
