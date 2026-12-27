"""Two programs with one build id, such as Linux and Windows: they meet, the server stores which program each player had, and
the setting separate_exact_ids keeps one of them apart at once, wherever players are matched."""
import sqlite3
from contextlib import ExitStack, closing
from dataclasses import replace

import httpx
import pytest
from fastapi.testclient import TestClient
from starlette.websockets import WebSocketDisconnect

from mock_startgg import create_mock
from sloppi_server.app import KEPT_APART, create_app
from sloppi_server.config import Settings
from sloppi_server.db import Database
from test_old_builds_everywhere import URL, _startgg_settings
from test_sloppi_server import make_settings, register_user
from test_startgg import READY, imported

PLAY = 0x7E2EADC6  # Windows' own id, which the Linux program has taken over
WINDOWS, LINUX, OTHER = PLAY, 0x0BADCAFE, 0x00C0FFEE
APART = {"separate_exact_ids": (LINUX,)}


@pytest.fixture
def world(tmp_path):
    """world(**settings) starts a server; connect(tag, exact) gives a player's socket, friend code and token."""
    with ExitStack() as stack:
        def start(**settings):
            client = stack.enter_context(TestClient(create_app(replace(make_settings(tmp_path), **settings), start_udp=False)))

            def connect(tag, exact=None, build=PLAY):
                code, token = register_user(client, tag)
                ws = stack.enter_context(client.websocket_connect(
                    f"/v1/ws?token={token}&build_id={build}" + (f"&exact_id={exact}" if exact is not None else "")))
                assert ws.receive_json()["type"] == "welcome"
                return ws, code, token
            return client, connect
        yield start


def stored(client):
    return [tuple(row) for row in client.app.state.db.conn.execute(
        "SELECT build_id, p1_exact_id, p2_exact_id FROM matches ORDER BY created_at")]


def quick(ws, ranked=True):
    ws.send_json(dict(type="queue_join", ranked=ranked))


def test_two_programs_with_one_play_id_meet_and_both_are_stored(world):
    client, connect = world()
    (windows, *_), (linux, *_) = connect("WIN"), connect("LINUX", LINUX)  # Windows sends no exact id, like beta5
    quick(windows)
    assert windows.receive_json()["type"] == "queued"
    quick(linux)
    assert linux.receive_json()["type"] == windows.receive_json()["type"] == "match_paired"
    assert stored(client) == [(PLAY, WINDOWS, LINUX)]


def test_the_same_exact_id_does_not_help_with_another_play_id(world):
    client, connect = world()
    (a, code_a, _), (b, code_b, _) = connect("ONE", LINUX), connect("TWO", LINUX, build=PLAY + 1)
    a.send_json({"type": "direct_connect", "friend_code": code_b})
    assert a.receive_json()["type"] == "direct_waiting"
    b.send_json({"type": "direct_connect", "friend_code": code_a})
    assert "Build version mismatch" in b.receive_json()["message"]


@pytest.mark.parametrize("bad", ["-1", "4294967296", "x"])
def test_an_exact_id_that_is_none_is_refused(world, bad):
    client, _ = world()
    _, token = register_user(client, "ONE")
    with pytest.raises(WebSocketDisconnect), client.websocket_connect(f"/v1/ws?token={token}&build_id=1&exact_id={bad}") as ws:
        ws.receive_json()
    assert not client.app.state.hub.online


def test_quick_play_keeps_them_apart_and_still_matches_each_with_its_own(world):
    client, connect = world(**APART)
    windows, linux, windows2, linux2 = (connect(*who)[0] for who in (("WINA",), ("LINA", LINUX), ("WINB", OTHER), ("LINB", LINUX)))
    for ws in (windows, linux):
        quick(ws)
        assert ws.receive_json()["type"] == "queued"
    quick(windows2)  # a third program, not on the list: it still meets Windows
    assert windows2.receive_json()["type"] == windows.receive_json()["type"] == "match_paired"
    quick(linux2)
    assert linux2.receive_json()["type"] == linux.receive_json()["type"] == "match_paired"
    assert stored(client) == [(PLAY, WINDOWS, OTHER), (PLAY, LINUX, LINUX)]


@pytest.mark.parametrize("first, second", [(None, LINUX), (LINUX, None)])
def test_friend_codes_keep_them_apart(world, first, second):
    client, connect = world(**APART)
    (a, code_a, _), (b, code_b, _) = connect("ONE", first), connect("TWO", second)
    a.send_json({"type": "direct_connect", "friend_code": code_b})
    assert a.receive_json()["type"] == "direct_waiting"
    b.send_json({"type": "direct_connect", "friend_code": code_a})
    assert b.receive_json() == a.receive_json() == {"type": "error", "message": KEPT_APART}  # the one who waits learns it too
    assert stored(client) == [] and not client.app.state.hub.direct_wait


def test_friend_rooms_keep_them_apart_and_store_every_player(world):
    client, connect = world(**APART)
    host, code, _ = connect("HOST")
    linux, second, third = connect("LINUX", LINUX)[0], connect("TWO", OTHER)[0], connect("THREE")[0]
    host.send_json({"type": "room_host", "max_players": 3})
    assert host.receive_json()["type"] == "room_state"
    linux.send_json({"type": "room_join", "code": code})
    assert "can't be matched right now" in linux.receive_json()["message"]
    room = client.app.state.hub.rooms.by_code[code]
    for count, ws in ((2, second), (3, third)):
        ws.send_json({"type": "room_join", "code": code})
        while len(ws.receive_json()["slots"]) != count:
            pass
    client.portal.call(client.app.state.hub.rooms.start, room, [0, 0, 0])
    assert stored(client) == [(PLAY, WINDOWS, OTHER)]
    assert [tuple(row) for row in client.app.state.db.conn.execute("SELECT slot, exact_id FROM match_players ORDER BY slot")] == [
        (0, WINDOWS), (1, OTHER), (2, WINDOWS)]


@pytest.mark.parametrize("apart", [False, True])
def test_start_gg_sets(tmp_path, apart):
    app = create_app(_startgg_settings(tmp_path, **(APART if apart else {})), start_udp=False,
                     startgg_transport=httpx.ASGITransport(app=create_mock()))
    with TestClient(app) as client:
        _, tok_a, tok_b, _ = imported(client)
        with (client.websocket_connect(f"/v1/ws?token={tok_a}&build_id={PLAY}") as a,
              client.websocket_connect(f"/v1/ws?token={tok_b}&build_id={PLAY}&exact_id={LINUX}") as b):
            a.receive_json(), b.receive_json()
            a.send_json(READY)
            assert a.receive_json()["type"] == "set_waiting"
            b.send_json(dict(READY, fkind=5))
            answer = b.receive_json()
            if apart:
                assert answer == a.receive_json() == {"type": "error", "message": KEPT_APART}
                assert stored(client) == [] and not app.state.hub.sets.waiting
            else:
                assert answer["type"] == "match_paired" and sorted(stored(client)[0][1:]) == sorted((WINDOWS, LINUX))


def test_out_of_date_is_about_the_play_id(world):
    """A proven Linux program is on no list of current builds: its build id is."""
    client, connect = world(download_url=URL, current_build_ids=(PLAY,))
    linux, *_ = connect("LINUX", LINUX)
    quick(linux)
    assert linux.receive_json()["type"] == "queued"


def test_a_database_from_before_gets_the_columns_and_keeps_its_matches(tmp_path):
    path = tmp_path / "old.db"
    db = Database(path)
    users = [db.create_user(tag, "supersecret1")["id"] for tag in ("ONE", "TWO")]
    old = db.create_match("unranked", *users, 7, 6)
    db.conn.close()
    with closing(sqlite3.connect(path)) as raw:
        for table, column in (("matches", "p1_exact_id"), ("matches", "p2_exact_id"), ("match_players", "exact_id")):
            raw.execute(f"ALTER TABLE {table} DROP COLUMN {column}")
        raw.commit()
    for _ in range(2):  # the second start finds them there
        db = Database(path)
        new = db.create_match("unranked", *users, 7, 6, exact_ids=[8, 9])
        rows = {row["id"]: (row["build_id"], row["p1_exact_id"], row["p2_exact_id"]) for row in db.conn.execute("SELECT * FROM matches")}
        assert rows[old] == (7, None, None) and rows[new] == (7, 8, 9)
        with pytest.raises(ValueError):
            db.create_match("unranked", *users, 7, 6, exact_ids=[8])
        db.conn.close()


def test_the_setting_is_read_like_the_current_builds(monkeypatch):
    monkeypatch.setenv("SLOPPI_SEPARATE_EXACT_IDS", "0x0badcafe, 12648430")
    assert Settings.from_env().separate_exact_ids == (LINUX, OTHER)
    monkeypatch.setenv("SLOPPI_SEPARATE_EXACT_IDS", "")
    assert Settings.from_env().separate_exact_ids == ()
