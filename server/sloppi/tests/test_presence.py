"""ONLINE NOW: everyone online, what they are doing."""
from contextlib import ExitStack

from test_quickplay import client, connect, paired, wait  # noqa: F401  (client is a fixture)


def presence(ws, **fields):
    ws.send_json(dict(type="presence_get", **fields))
    msg = ws.receive_json()
    assert msg["type"] == "presence"
    return msg


def test_states_order_and_me(client):  # noqa: F811
    with ExitStack() as stack:
        a, code_a, _ = connect(stack, client, "ALPHA")
        b, code_b, _ = connect(stack, client, "BRAVO")
        c, code_c, _ = connect(stack, client, "CHARLIE")
        d, code_d, _ = connect(stack, client, "DELTA")
        wait(c, ranked=False, region="au")
        wait(a, ranked=True)
        b.send_json(dict(type="queue_join", ranked=True))
        paired(client, a, b, "ranked", 6)
        snap = presence(d, region="US")
        rows = {r["friend_code"]: r for r in snap["players"]}
        assert [r["state"] for r in snap["players"]] == ["playing", "playing", "queue", "idle"]
        assert rows[code_a]["opponent"] == code_b and rows[code_b]["opponent"] == code_a
        assert rows[code_a]["mode"] == "ranked" and rows[code_a]["match_id"]
        assert rows[code_c] == {"friend_code": code_c, "region": "au", "state": "queue", "mode": "unranked"}
        assert rows[code_d] == {"friend_code": code_d, "region": "us", "state": "idle", "me": True}
        assert "me" not in rows[code_a]
        assert snap["counts"] == {"online": 4, "queue": 1, "playing": 2}


def test_finished_match_is_not_playing(client):  # noqa: F811
    with ExitStack() as stack:
        a, code_a, _ = connect(stack, client, "ONE")
        b, _, _ = connect(stack, client, "TWO")
        wait(a, ranked=True)
        b.send_json(dict(type="queue_join", ranked=True))
        mid = paired(client, a, b, "ranked", 6)
        with client.app.state.db.conn as conn:
            conn.execute("UPDATE matches SET status = 'verified' WHERE id = ?", (mid,))
        rows = {r["friend_code"]: r for r in presence(a)["players"]}
        assert rows[code_a]["state"] == "idle"


def test_presence_is_capped(client, monkeypatch):  # noqa: F811
    from sloppi_server import app as app_module
    monkeypatch.setattr(app_module, "PRESENCE_MAX", 2)
    with ExitStack() as stack:
        socks = [connect(stack, client, f"P{i}")[0] for i in range(3)]
        snap = presence(socks[0])
        assert len(snap["players"]) == 2 and snap["counts"]["online"] == 3


def test_quick_play_lobby_shows_as_lobby(client):  # noqa: F811
    with ExitStack() as stack:
        a, code_a, _ = connect(stack, client, "LOBA")
        b, code_b, _ = connect(stack, client, "LOBB")
        wait(a, ranked=False, lobby=True)
        b.send_json(dict(type="queue_join", ranked=False, lobby=True))
        assert b.receive_json()["type"] == "room_state"
        rows = {r["friend_code"]: r for r in presence(b)["players"]}
        assert rows[code_a]["state"] == rows[code_b]["state"] == "lobby"
        assert rows[code_a]["mode"] == "unranked"
