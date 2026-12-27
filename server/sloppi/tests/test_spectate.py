"""Spectate relay: upload, fan-out, backlog from tick 0, end."""
import base64
from contextlib import ExitStack

from test_quickplay import client, connect, paired, wait  # noqa: F401  (client is a fixture)


def b64(data: bytes) -> str:
    return base64.b64encode(data).decode()


def test_relay_backlog_live_and_end(client):  # noqa: F811
    with ExitStack() as stack:
        a, code_a, tok_a = connect(stack, client, "PLAYA")
        b, code_b, _ = connect(stack, client, "PLAYB")
        v, _, _ = connect(stack, client, "VIEWER")
        wait(a, ranked=True)
        b.send_json(dict(type="queue_join", ranked=True))
        mid = paired(client, a, b, "ranked", 6)
        a.send_json(dict(type="spectate_data", match_id=mid, from_tick=0, inputs=b64(b"\x00" * 16), settings_hash="ab12"))
        b.send_json(dict(type="spectate_data", match_id=mid, from_tick=0, inputs=b64(b"\x01" * 16)))  # duplicate
        v.send_json(dict(type="spectate_request", match_id=mid))
        start = v.receive_json()
        assert start["type"] == "spectate_start" and start["match_id"] == mid and start["start_tick"] == 0
        assert start["settings_hash"] == "ab12" and start["build_id"] == 10 and start["delay_ms"] == 3000
        assert start["players"] == [code_a, code_b] and start["mode"] == "ranked" and "rng_seed" in start
        backlog = v.receive_json()
        assert backlog["from_tick"] == 0 and base64.b64decode(backlog["inputs"]) == b"\x00" * 16
        a.send_json(dict(type="spectate_data", match_id=mid, from_tick=4, inputs=b64(b"\x02" * 16)))
        live = v.receive_json()
        assert live["type"] == "spectate_data" and live["from_tick"] == 4
        r = client.app.state.hub.spectate.viewers(mid)
        assert r == 1
        # A finished match ends the stream.
        payload = dict(winner_slot=0, end_reason="stocks", final_tick=3600, final_full_hash="deadbeef",
                       stocks_p1=2, stocks_p2=0)
        for tok in (tok_a, client.app.state.db.issue_token(
                client.app.state.db.get_user_by_code(code_b)["id"], 60)):
            client.post(f"/v1/matches/{mid}/result", json=payload, headers={"Authorization": f"Bearer {tok}"})
        end = v.receive_json()
        assert end == {"type": "spectate_end", "match_id": mid, "reason": "finished"}


def test_only_players_upload_and_bad_requests(client):  # noqa: F811
    with ExitStack() as stack:
        a, _, _ = connect(stack, client, "UPA")
        b, _, _ = connect(stack, client, "UPB")
        v, _, _ = connect(stack, client, "NOSY")
        wait(a, ranked=True)
        b.send_json(dict(type="queue_join", ranked=True))
        mid = paired(client, a, b, "ranked", 6)
        v.send_json(dict(type="spectate_data", match_id=mid, from_tick=0, inputs=b64(b"x")))
        assert v.receive_json()["type"] == "error"
        a.send_json(dict(type="spectate_data", match_id=mid, from_tick=0, inputs="not base64!"))
        assert "base64" in a.receive_json()["message"]
        a.send_json(dict(type="spectate_request", match_id=mid))
        assert a.receive_json()["message"] == "You are playing in that match."
        v.send_json(dict(type="spectate_request", match_id="nope"))
        assert v.receive_json() == {"type": "spectate_end", "match_id": "nope", "reason": "not_live"}


def test_a_session_has_one_live_game_whatever_numbers_are_asked_for(client):  # noqa: F811
    with ExitStack() as stack:
        a, _, _ = connect(stack, client, "MANYA")
        b, _, _ = connect(stack, client, "MANYB")
        wait(a, ranked=True)
        b.send_json(dict(type="queue_join", ranked=True))
        mid = paired(client, a, b, "ranked", 6)
        for game in (99, 98, 2, 7):
            a.send_json(dict(type="spectate_next", match_id=mid, game=game))
        a.send_json(dict(type="presence_get"))
        assert a.receive_json()["type"] == "presence"
        assert list(client.app.state.hub.spectate.live) == [f"{mid}.g7"]


def test_online_css_rematch_streams(client):  # noqa: F811
    """Game 2 of an online-CSS session has no match row; its players stream it as <match_id>.g2."""
    with ExitStack() as stack:
        a, code_a, _ = connect(stack, client, "REMA")
        b, _, _ = connect(stack, client, "REMB")
        v, _, _ = connect(stack, client, "REMV")
        o, _, _ = connect(stack, client, "OTHER")
        wait(a, ranked=True)
        b.send_json(dict(type="queue_join", ranked=True))
        mid = paired(client, a, b, "ranked", 6)
        o.send_json(dict(type="spectate_next", match_id=mid, game=2))  # not a player
        assert o.receive_json()["type"] == "error"
        a.send_json(dict(type="spectate_next", match_id=mid, game=1))  # game 1 is the match itself
        assert "game number" in a.receive_json()["message"]
        v.send_json(dict(type="spectate_request", match_id=mid))
        assert v.receive_json()["type"] == "spectate_start"
        a.send_json(dict(type="spectate_next", match_id=mid, game=2))
        b.send_json(dict(type="spectate_next", match_id=mid, game=2))  # both ask; one stream
        assert v.receive_json() == {"type": "spectate_end", "match_id": mid, "reason": "finished"}
        g2 = f"{mid}.g2"
        b.send_json(dict(type="spectate_data", match_id=g2, from_tick=0, inputs=b64(b"\x05" * 16)))
        v.send_json(dict(type="presence_get"))
        rows = v.receive_json()["players"]
        mine = [r for r in rows if r["friend_code"] == code_a][0]
        assert mine["state"] == "playing" and mine["match_id"] == g2
        v.send_json(dict(type="spectate_request", match_id=g2))
        start = v.receive_json()
        assert start["match_id"] == g2 and start["game"] == 2 and start["mode"] == "ranked"
        assert base64.b64decode(v.receive_json()["inputs"]) == b"\x05" * 16
        a.send_json(dict(type="spectate_game_end", match_id=g2))
        assert v.receive_json() == {"type": "spectate_end", "match_id": g2, "reason": "finished"}
        assert client.app.state.hub.spectate.playing(client.app.state.db.get_user_by_code(code_a)["id"]) is None
