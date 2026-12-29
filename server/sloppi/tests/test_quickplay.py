"""Quick Play and Friend Code over the public WebSocket and HTTP endpoints."""
import sqlite3
from contextlib import ExitStack

import pytest
from fastapi.testclient import TestClient

from sloppi_server.app import create_app
from test_sloppi_server import make_settings, register_user


@pytest.fixture
def client(tmp_path):
    with TestClient(create_app(make_settings(tmp_path), start_udp=False)) as client:
        yield client


def connect(stack, client, tag):
    code, token = register_user(client, tag)
    ws = stack.enter_context(client.websocket_connect(f"/v1/ws?token={token}&build_id=10"))
    assert ws.receive_json()["type"] == "welcome"
    return ws, code, token


def wait(ws, **fields):
    ws.send_json(dict(type="queue_join", **fields))
    assert ws.receive_json() == {"type": "queued", "position": 1}


def paired(client, first, second, mode, stage):
    # Read the joining socket first so an unexpected "queued" fails immediately.
    b = second.receive_json()
    assert b["type"] == "match_paired"
    a = first.receive_json()
    assert a["type"] == "match_paired" and a["match_id"] == b["match_id"]
    for slot, msg in enumerate((a, b)):
        assert msg["slot"] == slot and msg["mode"] == mode
        assert msg["ranked"] is (mode == "ranked")
        assert msg["stage_id"] == msg["stage_kind"] == stage
    row = client.app.state.db.conn.execute(
        "SELECT mode, ranked, stage_kind FROM matches WHERE id = ?", (a["match_id"],)
    ).fetchone()
    # Friend Code (direct) games are stored as unrated "friendly" rows, like Friend Code rooms.
    stored = "friendly" if mode == "direct" else mode
    assert tuple(row) == (stored, int(mode == "ranked"), stage)
    return a["match_id"]


def test_mixed_queue_positions_and_legacy_default(client):
    with ExitStack() as stack:
        a, _, _ = connect(stack, client, "ONE")
        b, _, _ = connect(stack, client, "TWO")
        c, _, _ = connect(stack, client, "THREE")
        d, _, _ = connect(stack, client, "FOUR")
        wait(a, ranked=True, region="us", stage_id=49)
        wait(b, ranked=False, region="au", stage_id=16)
        assert client.get("/health").json()["queued_players"] == 2
        assert "2 in queue" in client.get("/").text
        # The legacy "mode" field cannot pick the queue; "ranked" does (default True).
        c.send_json(dict(type="queue_join", mode="unranked", region="us", stage_id=16))
        paired(client, a, c, "ranked", 6)
        d.send_json(dict(type="queue_join", ranked=False, mode="ranked", region="au"))
        paired(client, b, d, "unranked", 16)
        assert client.get("/health").json()["queued_players"] == 0


def test_regions_are_separate_queues(client):
    """US and AU players opt out of high ping: a queue never pairs across regions (old clients count as Global)."""
    with ExitStack() as stack:
        us, _, _ = connect(stack, client, "USONE")
        au, _, _ = connect(stack, client, "AUONE")
        old, _, _ = connect(stack, client, "OLDONE")
        glb, _, _ = connect(stack, client, "GLBONE")
        wait(us, ranked=True, region="us")
        wait(au, ranked=True, region="au")
        wait(old, ranked=True, region="default")
        assert client.get("/health").json()["queued_players"] == 3
        glb.send_json(dict(type="queue_join", ranked=True, region="GLOBAL"))
        paired(client, old, glb, "ranked", 6)
        assert client.get("/health").json()["queued_players"] == 2


def test_rejoin_replaces_previous_mode_and_preference(client):
    with ExitStack() as stack:
        a, _, _ = connect(stack, client, "ONE")
        b, _, _ = connect(stack, client, "TWO")
        wait(a, ranked=False, stage_id=49)
        wait(a, ranked=True)
        wait(b, ranked=False)
        for invalid in (0, 1, None, "false"):
            a.send_json(dict(type="queue_join", ranked=invalid))
            assert a.receive_json()["type"] == "error"
        assert client.get("/health").json()["queued_players"] == 2
        a.send_json(dict(type="queue_leave"))
        assert a.receive_json() == {"type": "queue_left"}
        assert client.get("/health").json()["queued_players"] == 1
        a.send_json(dict(type="queue_join", ranked=False))
        paired(client, b, a, "unranked", 6)


def test_stage_preferences(client, monkeypatch):
    with ExitStack() as stack:
        a, _, _ = connect(stack, client, "ONE")
        b, _, _ = connect(stack, client, "TWO")
        for first, second, stage in [
            ({}, {}, 6),
            ({"stage_id": 16}, {}, 16),
            ({}, {"stage_id": 49}, 49),
            ({"stage_id": 49}, {"stage_id": 49}, 49),
            ({"stage_id": 99}, {"stage_id": 16}, 16),
            ({"stage_id": "16"}, {"stage_id": 49.0}, 6),
            ({"stage_id": []}, {"stage_id": None}, 6),
        ]:
            wait(a, ranked=False, **first)
            b.send_json(dict(type="queue_join", ranked=False, **second))
            paired(client, a, b, "unranked", stage)

        # Check both possible draws deterministically, with one vote per player.
        for index, stage in enumerate((49, 16)):
            def choose(picks):
                assert list(picks) == [49, 16]
                return picks[index]

            monkeypatch.setattr("sloppi_server.app.secrets.choice", choose)
            wait(a, ranked=False, stage_id=49)
            b.send_json(dict(type="queue_join", ranked=False, stage_id=16))
            paired(client, a, b, "unranked", stage)


def test_only_ranked_reports_change_ratings(client):
    db = client.app.state.db.conn

    def ratings():
        return db.execute("SELECT * FROM ratings ORDER BY user_id, mode").fetchall()

    def report(mid, token, ranked):
        result = client.post(
            f"/v1/matches/{mid}/result", headers={"Authorization": f"Bearer {token}"},
            json=dict(winner_slot=1, end_reason="stocks", final_tick=900, final_full_hash="1234abcd",
                      ranked=ranked),
        )
        assert result.status_code == 200
        return result.json()["status"]

    with ExitStack() as stack:
        a, code_a, token_a = connect(stack, client, "ONE")
        b, code_b, token_b = connect(stack, client, "TWO")
        wait(a, ranked=True, stage_id=49)
        b.send_json(dict(type="queue_join", ranked=True, stage_id=16))
        ranked_id = paired(client, a, b, "ranked", 6)
        wait(a, ranked=False, stage_id=49)
        b.send_json(dict(type="queue_join", ranked=False))
        casual_id = paired(client, a, b, "unranked", 49)
        a.send_json(dict(type="direct_connect", friend_code=code_b, ranked=True, stage_kind=16))
        assert a.receive_json()["type"] == "direct_waiting"
        b.send_json(dict(type="direct_connect", friend_code=code_a, ranked=True, stage_id=49))
        direct_id = paired(client, a, b, "direct", 6)

    # Reports can arrive after disconnection. An extra client flag cannot override the row.
    initial = ratings()
    assert report(ranked_id, token_a, False) == "pending_opponent"
    assert ratings() == initial
    assert report(ranked_id, token_b, False) == "verified"
    board = client.get("/v1/leaderboard?mode=ranked").json()["entries"]
    assert [row["friend_code"] for row in board] == [code_b, code_a]
    assert board[0]["rating"] > 1500 > board[1]["rating"]
    assert board[0]["wins"] == board[1]["losses"] == 1
    assert all(row["rd"] < 350 for row in board)

    after_ranked = ratings()
    assert report(ranked_id, token_b, False) == "verified"
    for mid in (casual_id, direct_id):
        assert report(mid, token_a, True) == "pending_opponent"
        assert report(mid, token_b, True) == "verified"
        assert ratings() == after_ranked
    assert db.execute("SELECT COUNT(*) FROM match_reports").fetchone()[0] == 6


def test_lobby_capable_pair_gets_a_quick_play_lobby_and_legacy_pairs_do_not(client):
    with ExitStack() as stack:
        a, _, _ = connect(stack, client, "LOBA")
        b, _, _ = connect(stack, client, "LOBB")
        wait(a, ranked=False, fkind=4, stage_id=49, lobby=True)
        b.send_json(dict(type="queue_join", ranked=False, fkind=2, stage_id=16, lobby=True))
        for ws, slot in ((b, 1), (a, 0)):
            state = ws.receive_json()
            assert (state["type"], state["slot"], state["mode"], state["open"]) == ("room_state", slot, "unranked", True)
            assert [(s["fkind"], s["stage_pick"], s["ready"]) for s in state["slots"]] == [(4, 49, False), (2, 16, False)]
        assert client.get("/health").json()["queued_players"] == 0
        # One side without lobby support keeps the old one-off pairing.
        c, _, _ = connect(stack, client, "LOBC")
        d, _, _ = connect(stack, client, "LOBD")
        wait(c, ranked=True, lobby=True)
        d.send_json(dict(type="queue_join", ranked=True))
        paired(client, c, d, "ranked", 6)


def test_two_who_passed_on_a_slow_connection_meet_again_when_the_time_is_over_and_both_still_search(client):
    hub = client.app.state.hub
    with ExitStack() as stack:
        a, _, _ = connect(stack, client, "WAITA")
        b, _, _ = connect(stack, client, "WAITB")
        ids = [client.app.state.db.get_user_by_id(uid)["id"] for uid in list(hub.online)]
        hub.keep_apart(*ids)
        wait(a, ranked=True)
        b.send_json(dict(type="queue_join", ranked=True))
        assert b.receive_json() == {"type": "queued", "position": 2}
        hub.apart = {couple: 0.0 for couple in hub.apart}  # ten minutes later, and nobody else has searched
        paired(client, a, b, "ranked", 6)
        assert client.get("/health").json()["queued_players"] == 0


def test_two_whose_pairing_fails_are_told_and_can_search_again(client, monkeypatch):
    hub, create = client.app.state.hub, client.app.state.db.create_match
    with ExitStack() as stack:
        a, _, _ = connect(stack, client, "FAILA")
        b, _, _ = connect(stack, client, "FAILB")
        hub.keep_apart(*list(hub.online))
        wait(a, ranked=True)
        b.send_json(dict(type="queue_join", ranked=True))
        assert b.receive_json() == {"type": "queued", "position": 2}

        def broken(*args, **kwargs):
            raise sqlite3.OperationalError("database is locked")

        monkeypatch.setattr(client.app.state.db, "create_match", broken)
        hub.apart = {couple: 0.0 for couple in hub.apart}  # the server pairs them by itself, and can't
        for ws in (a, b):
            assert ws.receive_json() == {"type": "error", "message": "Something went wrong on the server. Please search again."}
        assert client.get("/health").json()["queued_players"] == 0
        monkeypatch.setattr(client.app.state.db, "create_match", create)
        wait(a, ranked=True)
        b.send_json(dict(type="queue_join", ranked=True))
        paired(client, a, b, "ranked", 6)


def test_two_who_passed_on_a_slow_connection_are_not_paired_again_straight_away(client):
    with ExitStack() as stack:
        a, _, _ = connect(stack, client, "SLOWA")
        b, _, _ = connect(stack, client, "SLOWB")

        def lobby():
            wait(a, ranked=True, lobby=True)
            b.send_json(dict(type="queue_join", ranked=True, lobby=True))
            assert a.receive_json()["type"] == b.receive_json()["type"] == "room_state"
            for ws in (a, b):
                ws.send_json(dict(type="room_pick", fkind=0, costume=0, ready=True))
                states = [a.receive_json(), b.receive_json()]
            states = [a.receive_json(), b.receive_json()]  # the launch follows the lobby's state
            assert [s["type"] for s in states] == ["room_launch", "room_launch"]
            return states[0]["match_id"]

        a.send_json(dict(type="room_leave", declined=lobby()))
        assert (a.receive_json()["reason"], b.receive_json()["reason"]) == ("left", "declined")
        wait(a, ranked=True, lobby=True)
        b.send_json(dict(type="queue_join", ranked=True, lobby=True))
        assert b.receive_json() == {"type": "queued", "position": 2}  # both wait, for somebody else
        c, _, _ = connect(stack, client, "SLOWC")
        c.send_json(dict(type="queue_join", ranked=True, lobby=True))
        assert c.receive_json()["type"] == a.receive_json()["type"] == "room_state"
