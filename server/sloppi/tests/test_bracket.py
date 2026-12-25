"""Admin portal bracket: a snapshot of every set by pool and round, only for the event's importer."""
from __future__ import annotations

import time
from dataclasses import replace
from pathlib import Path

import httpx
import pytest
from cryptography.fernet import Fernet
from fastapi.testclient import TestClient

from mock_startgg import create_mock
from sloppi_server.app import create_app
from test_sloppi_server import make_settings
from test_startgg import EVENTS, RULES, auth, linked
from test_web import register

FIXTURE = Path(__file__).parent / "fixtures" / "startgg_bracket.json"


@pytest.fixture
def server(tmp_path):
    mock = create_mock(FIXTURE)
    settings = replace(make_settings(tmp_path), startgg_test_link=True, token_enc_key=Fernet.generate_key().decode(),
                       startgg_api_url="http://mock/gql/alpha", startgg_oauth_token_url="http://mock/oauth/access_token",
                       startgg_oauth_authorize_url="http://mock/oauth/authorize",
                       startgg_client_id="stub", startgg_client_secret="stub",
                       startgg_redirect_uri="http://testserver/v1/startgg/oauth/callback",
                       public_base_url="http://testserver")
    app = create_app(settings, start_udp=False, startgg_transport=httpx.ASGITransport(app=mock))
    with TestClient(app) as client:
        yield client, mock


def imported(client):
    organizer = linked(client, "Host", 1000, "mock-organizer")
    linked(client, "Alpha", 1001)
    linked(client, "Beta", 1002)
    res = client.post(EVENTS, json=RULES, headers=auth(organizer))
    assert res.status_code == 200, res.text
    assert res.json()["sets"] == 2  # only s1 and s5 are playable 1v1 sets; the bracket keeps all six
    return organizer, res.json()["id"]


def bracket(client, token, eid):
    return client.get(f"{EVENTS}/{eid}/bracket", headers=auth(token))


def test_snapshot_pools_rounds_and_access(server):
    client, _ = server
    organizer, eid = imported(client)
    body = bracket(client, organizer, eid).json()
    labels = [(p["phase_name"], p["pool"], p["sets"]) for p in body["pools"]]
    assert labels == [("Pools", "A1", 4), ("Pools", "A2", 1), ("Top 8", "1", 1)]
    a1 = body["pools"][0]["rounds"]
    assert [name for name, _ in a1["winners"]] == ["Winners Round 1", "Winners Final"]
    assert [name for name, _ in a1["losers"]] == ["Losers Round 1"]
    first = a1["winners"][0][1]
    assert [s["identifier"] for s in first] == ["A", "B"]
    done = first[0]
    assert (done["tag1"], done["score1"], done["score2"], done["winner_slot"], done["status"]) == ("Cosmo", 2, 1, 0, "Done")
    tbd = a1["winners"][1][1][0]
    assert tbd["tag1"] == "Cosmo" and tbd["tag2"] is None and tbd["status"] == "Waiting"
    assert body["pools"][1]["live"] == 1 and body["pools"][1]["rounds"]["winners"][0][1][0]["status"] == "Live"
    stranger = linked(client, "Nosy", 4000)
    assert bracket(client, stranger, eid).status_code == 404
    assert client.get(f"{EVENTS}/{eid}/bracket").status_code == 401


def test_resync_replaces_snapshot(server):
    client, mock = server
    organizer, eid = imported(client)
    nodes = mock.state.fixture["event"]["sets"]["nodes"]
    nodes[:] = [n for n in nodes if n["id"] != "s6"]
    nodes[0]["fullRoundText"] = "Winners Round 1 (renamed)"
    assert client.post(f"{EVENTS}/{eid}/sync", headers=auth(organizer)).status_code == 200
    names = [(p["phase_name"], p["pool"]) for p in bracket(client, organizer, eid).json()["pools"]]
    assert names == [("Pools", "A1"), ("Pools", "A2")]
    db = client.app.state.db.conn
    assert db.execute("SELECT round_text FROM bracket_sets WHERE set_id='s1'").fetchone()[0] == "Winners Round 1 (renamed)"


def test_live_overlay_pages_and_set_detail(server):
    client, _ = server
    organizer, eid = imported(client)
    db = client.app.state.db
    register(client, "Desk")
    desk = db.conn.execute("SELECT id FROM users WHERE UPPER(tag)='DESK'").fetchone()[0]
    assert client.get(f"/to/events/{eid}").status_code == 404  # not the importer yet
    alpha, beta = (db.conn.execute("SELECT user_id FROM startgg_links WHERE startgg_user_id=?", (n,)).fetchone()[0]
                   for n in (1001, 1002))
    with db.conn:
        db.conn.execute("UPDATE startgg_events SET importer_id=? WHERE id=?", (desk, eid))
        db.conn.execute("UPDATE startgg_sets SET status='in_progress', score1=1, score2=0 WHERE set_id='s1'")
        db.conn.execute("INSERT INTO matches (id, mode, p1_user_id, p2_user_id, build_id, stage_kind, status, created_at, "
                        "set_id, game_number, winner_user_id) VALUES ('g1','tournament',?,?,1,6,'verified',?, 's1', 1, ?)",
                        (alpha, beta, time.time() - 300, alpha))
        db.conn.execute("INSERT INTO matches (id, mode, p1_user_id, p2_user_id, build_id, stage_kind, status, created_at, "
                        "set_id, game_number) VALUES ('g2','tournament',?,?,1,6,'active',?, 's1', 2)",
                        (alpha, beta, time.time()))
        db.conn.execute("UPDATE users SET opt_in_replays=1 WHERE id=?", (alpha,))
    tok = db.issue_token(alpha, 3600)
    allowed = {"X-Sloppi-Permission": db.get_user_by_id(alpha)["opt_in_replays_id"]}
    up = client.post("/v1/uploads/replay", headers=auth(tok) | allowed, data={"match_id": "g1"}, files={"file": ("r.bin", b"G1")})
    assert up.status_code == 200, up.text
    html = client.get(f"/to/events/{eid}").text
    assert "Winners Round 1" in html and "Losers Round 1" in html and "Cosmo" in html and "TBD" in html
    assert f"/to/events/{eid}/sets/s1" in html and 'class="set live"' in html
    assert "Pools A2" in html and ">Top 8<" in html and "?pool=12" in html
    assert "Echo" in client.get(f"/to/events/{eid}", params={"pool": "12"}).text
    assert "Cosmo" in client.get(f"/to/events/{eid}", params={"pool": "bogus"}).text  # unknown pool: first one
    detail = client.get(f"/to/events/{eid}/sets/s1").text
    assert "Alpha vs Beta" in detail and "1–0" in detail and "Live view coming soon" in detail
    assert f'/to/replays/{up.json()["upload_id"]}' in detail and "Finished" in detail
    assert client.get(f"/to/events/{eid}/sets/nope").status_code == 404
    assert f'/to/events/{eid}"' in client.get("/to").text  # desk links to the bracket
    assert bracket(client, organizer, eid).status_code == 404  # the old importer lost access
    client.cookies.clear()
    assert client.get(f"/to/events/{eid}", follow_redirects=False).status_code == 303
