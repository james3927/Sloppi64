"""Outdated builds are refused immediately by friend code, in rooms, and in tournament sets."""
from dataclasses import replace
from pathlib import Path

import httpx
from cryptography.fernet import Fernet
from fastapi.testclient import TestClient

from mock_startgg import create_mock
from sloppi_server.app import create_app
from sloppi_server.config import Settings
from test_sloppi_server import make_settings, register_user
from test_startgg import READY, imported

URL = "https://example.test/sloppi64/releases"
NEW, OLD = 0x2000, 0x1000
OUTDATED_MSG = f"This Sloppi64 is out of date and can't be matched. Get the new one: {URL}"
OPPONENT_OLD_MSG = f"Build version mismatch with opponent. Your opponent needs the newer Sloppi64: {URL}"


def _with_release(tmp_path: Path, **extra) -> Settings:
    return replace(make_settings(tmp_path), download_url=URL, current_build_ids=(NEW,), **extra)


def _startgg_settings(tmp_path: Path, **extra) -> Settings:
    return replace(
        make_settings(tmp_path),
        startgg_test_link=True,
        token_enc_key=Fernet.generate_key().decode(),
        startgg_api_url="http://mock/gql/alpha",
        startgg_oauth_token_url="http://mock/oauth/access_token",
        startgg_oauth_authorize_url="http://mock/oauth/authorize",
        startgg_client_id="stub",
        startgg_client_secret="stub",
        startgg_redirect_uri="http://testserver/v1/startgg/oauth/callback",
        public_base_url="http://testserver",
        **extra,
    )


def test_direct_connect_refuses_outdated_without_waiting(tmp_path: Path) -> None:
    app = create_app(_with_release(tmp_path), start_udp=False)
    with TestClient(app) as client:
        code_a, tok_a = register_user(client, "MARIO")
        code_b, tok_b = register_user(client, "FALCO")
        with (
            client.websocket_connect(f"/v1/ws?token={tok_a}&build_id={OLD}") as ws_a,
            client.websocket_connect(f"/v1/ws?token={tok_b}&build_id={OLD}") as ws_b,
        ):
            assert ws_a.receive_json()["type"] == "welcome"
            assert ws_b.receive_json()["type"] == "welcome"

            ws_a.send_json({"type": "direct_connect", "friend_code": code_b})
            assert ws_a.receive_json() == {"type": "error", "message": OUTDATED_MSG}
            assert not app.state.hub.direct_wait

            ws_b.send_json({"type": "direct_connect", "friend_code": code_a})
            assert ws_b.receive_json() == {"type": "error", "message": OUTDATED_MSG}
            assert not app.state.hub.direct_wait


def test_one_friend_request_is_kept_per_player(tmp_path: Path) -> None:
    app = create_app(_with_release(tmp_path), start_udp=False)
    with TestClient(app) as client:
        _, tok_a = register_user(client, "MARIO")
        _, tok_b = register_user(client, "FALCO")
        with (
            client.websocket_connect(f"/v1/ws?token={tok_a}&build_id={NEW}") as ws_a,
            client.websocket_connect(f"/v1/ws?token={tok_b}&build_id={OLD}") as ws_b,
        ):
            ws_a.receive_json(), ws_b.receive_json()
            for ws, answer in ((ws_a, "direct_waiting"), (ws_b, "error")):
                for number in range(100, 105):
                    ws.send_json({"type": "direct_connect", "friend_code": f"ABCD#{number}"})
                    assert ws.receive_json()["type"] == answer
                ws.send_json({"type": "direct_connect", "friend_code": "A" * 100_000})
                assert ws.receive_json() == {"type": "error", "message": "That is not a friend code."}
            assert [k[1] for k in app.state.hub.direct_wait] == ["ABCD#104"]
            assert [k[1] for k in app.state.hub.direct_refused] == ["ABCD#104"]


def test_direct_connect_allows_current_builds(tmp_path: Path) -> None:
    app = create_app(_with_release(tmp_path), start_udp=False)
    with TestClient(app) as client:
        code_a, tok_a = register_user(client, "MARIO")
        code_b, tok_b = register_user(client, "FALCO")
        with (
            client.websocket_connect(f"/v1/ws?token={tok_a}&build_id={NEW}") as ws_a,
            client.websocket_connect(f"/v1/ws?token={tok_b}&build_id={NEW}") as ws_b,
        ):
            ws_a.receive_json(), ws_b.receive_json()
            ws_a.send_json({"type": "direct_connect", "friend_code": code_b})
            assert ws_a.receive_json()["type"] == "direct_waiting"
            ws_b.send_json({"type": "direct_connect", "friend_code": code_a})
            assert ws_a.receive_json()["type"] == "match_paired"
            assert ws_b.receive_json()["type"] == "match_paired"


def test_a_refused_request_is_forgotten_when_that_player_leaves(tmp_path: Path) -> None:
    app = create_app(_with_release(tmp_path), start_udp=False)
    with TestClient(app) as client:
        code_a, tok_a = register_user(client, "MARIO")
        code_b, tok_b = register_user(client, "FALCO")
        with client.websocket_connect(f"/v1/ws?token={tok_b}&build_id={NEW}") as ws_b:
            ws_b.receive_json()
            with client.websocket_connect(f"/v1/ws?token={tok_a}&build_id={OLD}") as ws_a:
                ws_a.receive_json()
                ws_a.send_json({"type": "direct_connect", "friend_code": code_b})
                assert ws_a.receive_json()["type"] == "error"
            assert not app.state.hub.direct_refused
            ws_b.send_json({"type": "direct_connect", "friend_code": code_a})
            assert ws_b.receive_json()["type"] == "direct_waiting"


def test_room_host_refuses_outdated_and_allows_current(tmp_path: Path) -> None:
    app = create_app(_with_release(tmp_path), start_udp=False)
    with TestClient(app) as client:
        _, tok_old = register_user(client, "MARIO")
        _, tok_new = register_user(client, "FALCO")
        with (
            client.websocket_connect(f"/v1/ws?token={tok_old}&build_id={OLD}") as ws_old,
            client.websocket_connect(f"/v1/ws?token={tok_new}&build_id={NEW}") as ws_new,
        ):
            ws_old.receive_json(), ws_new.receive_json()
            ws_old.send_json({"type": "room_host", "max_players": 2})
            assert ws_old.receive_json() == {
                "type": "error",
                "request": "room_host",
                "message": OUTDATED_MSG,
            }
            assert not app.state.hub.rooms.by_code

            ws_new.send_json({"type": "room_host", "max_players": 2})
            state = ws_new.receive_json()
            assert state["type"] == "room_state"
            assert len(state["slots"]) == 1


def test_room_join_refuses_outdated_and_allows_current(tmp_path: Path) -> None:
    app = create_app(_with_release(tmp_path), start_udp=False)
    with TestClient(app) as client:
        code_host, tok_host = register_user(client, "MARIO")
        _, tok_old = register_user(client, "LUIGI")
        _, tok_new = register_user(client, "FALCO")
        with (
            client.websocket_connect(f"/v1/ws?token={tok_host}&build_id={NEW}") as ws_host,
            client.websocket_connect(f"/v1/ws?token={tok_old}&build_id={OLD}") as ws_old,
            client.websocket_connect(f"/v1/ws?token={tok_new}&build_id={NEW}") as ws_new,
        ):
            ws_host.receive_json(), ws_old.receive_json(), ws_new.receive_json()
            ws_host.send_json({"type": "room_host", "max_players": 2})
            assert ws_host.receive_json()["type"] == "room_state"

            ws_old.send_json({"type": "room_join", "code": code_host})
            assert ws_old.receive_json() == {
                "type": "error",
                "request": "room_join",
                "message": OUTDATED_MSG,
            }

            ws_new.send_json({"type": "room_join", "code": code_host})
            # The host waits for the friend who was refused, so hears why nobody came.
            assert ws_host.receive_json() == {"type": "error", "message": OPPONENT_OLD_MSG}
            assert ws_host.receive_json()["type"] == "room_state"
            joined = ws_new.receive_json()
            assert joined["type"] == "room_state"
            assert len(joined["slots"]) == 2


def test_room_join_says_why_when_the_outdated_friend_could_not_host(tmp_path: Path) -> None:
    app = create_app(_with_release(tmp_path), start_udp=False)
    with TestClient(app) as client:
        code_old, tok_old = register_user(client, "MARIO")
        _, tok_new = register_user(client, "FALCO")
        with client.websocket_connect(f"/v1/ws?token={tok_new}&build_id={NEW}") as ws_new:
            ws_new.receive_json()

            def join() -> str:
                ws_new.send_json({"type": "room_join", "code": code_old.lower()})
                answer = ws_new.receive_json()
                assert (answer["type"], answer["request"]) == ("error", "room_join")
                return answer["message"]

            with client.websocket_connect(f"/v1/ws?token={tok_old}&build_id={OLD}") as ws_old:
                ws_old.receive_json()
                assert join() == "Room is not open."  # online and outdated, but never asked for a room
                ws_old.send_json({"type": "room_host", "max_players": 2})
                assert ws_old.receive_json()["message"] == OUTDATED_MSG
                assert join() == OPPONENT_OLD_MSG
                # Back with the new version: forgotten, and there is still no room.
                with client.websocket_connect(f"/v1/ws?token={tok_old}&build_id={NEW}") as ws_updated:
                    ws_updated.receive_json()
                    assert join() == "Room is not open."
            with client.websocket_connect(f"/v1/ws?token={tok_old}&build_id={OLD}") as ws_old:
                ws_old.receive_json()
                ws_old.send_json({"type": "room_host", "max_players": 2})
                ws_old.receive_json()
                assert join() == OPPONENT_OLD_MSG
            assert join() == "Room is not open."  # they left
            assert not app.state.hub.rooms.refused_hosts


def test_a_waiting_set_player_hears_that_the_opponent_is_outdated(tmp_path: Path) -> None:
    mock = create_mock()
    app = create_app(
        _startgg_settings(tmp_path, download_url=URL, current_build_ids=(NEW,)),
        start_udp=False,
        startgg_transport=httpx.ASGITransport(app=mock),
    )
    with TestClient(app) as client:
        _, tok_a, tok_b, _ = imported(client)
        with client.websocket_connect(f"/v1/ws?token={tok_b}&build_id={NEW}") as ws_new:
            ws_new.receive_json()
            ws_new.send_json(dict(READY, fkind=5))
            assert ws_new.receive_json()["type"] == "set_waiting"
            with client.websocket_connect(f"/v1/ws?token={tok_a}&build_id={OLD}") as ws_old:
                ws_old.receive_json()
                ws_old.send_json(READY)
                assert ws_old.receive_json() == {"type": "error", "message": OUTDATED_MSG}
                ws_new.send_json({"type": "room_leave"})  # something that answers, should the message be missing
                assert ws_new.receive_json() == {"type": "error", "message": OPPONENT_OLD_MSG}
                assert ws_new.receive_json()["message"] == "Not in a room."
                assert not app.state.hub.sets.waiting


def test_startgg_set_ready_refuses_outdated_and_allows_current(tmp_path: Path) -> None:
    mock = create_mock()
    app = create_app(
        _startgg_settings(tmp_path, download_url=URL, current_build_ids=(NEW,)),
        start_udp=False,
        startgg_transport=httpx.ASGITransport(app=mock),
    )
    with TestClient(app) as client:
        _, tok_a, tok_b, _ = imported(client)
        with client.websocket_connect(f"/v1/ws?token={tok_b}&build_id={NEW}") as ws_new:
            ws_new.receive_json()
            with client.websocket_connect(f"/v1/ws?token={tok_a}&build_id={OLD}") as ws_old:
                ws_old.receive_json()
                ws_old.send_json(READY)
                assert ws_old.receive_json() == {"type": "error", "message": OUTDATED_MSG}
                assert not app.state.hub.sets.waiting

                # The up-to-date player hears why, and does not wait for somebody who can't get ready.
                ws_new.send_json(dict(READY, fkind=5))
                assert ws_new.receive_json() == {"type": "error", "message":
                    f"Build version mismatch with opponent. Your opponent needs the newer Sloppi64: {URL}"}
                assert not app.state.hub.sets.waiting

            ws_new.send_json(dict(READY, fkind=5))
            assert ws_new.receive_json()["type"] == "set_waiting"
            with client.websocket_connect(f"/v1/ws?token={tok_a}&build_id={NEW}") as ws_a_new:
                ws_a_new.receive_json()
                ws_a_new.send_json(READY)
                assert ws_a_new.receive_json()["type"] == "match_paired"
                assert ws_new.receive_json()["type"] == "match_paired"


def test_unconfigured_release_allows_old_builds_everywhere(tmp_path: Path) -> None:
    mock = create_mock()
    for extra in ({}, {"download_url": URL}):
        sub = tmp_path / f"case_{len(extra)}"
        sub.mkdir()
        app = create_app(
            _startgg_settings(sub, **extra),
            start_udp=False,
            startgg_transport=httpx.ASGITransport(app=mock),
        )
        with TestClient(app) as client:
            code_a, tok_a = register_user(client, "MARIO")
            code_b, tok_b = register_user(client, "FALCO")
            with (
                client.websocket_connect(f"/v1/ws?token={tok_a}&build_id={OLD}") as ws_a,
                client.websocket_connect(f"/v1/ws?token={tok_b}&build_id={OLD}") as ws_b,
            ):
                ws_a.receive_json(), ws_b.receive_json()
                ws_a.send_json({"type": "direct_connect", "friend_code": code_b})
                assert ws_a.receive_json()["type"] == "direct_waiting"
                ws_b.send_json({"type": "direct_connect", "friend_code": code_a})
                assert ws_a.receive_json()["type"] == "match_paired"
                assert ws_b.receive_json()["type"] == "match_paired"

            _, tok_r1 = register_user(client, "FOX")
            code_r1 = client.get("/v1/me", headers={"Authorization": f"Bearer {tok_r1}"}).json()["friend_code"]
            _, tok_r2 = register_user(client, "PIKA")
            with (
                client.websocket_connect(f"/v1/ws?token={tok_r1}&build_id={OLD}") as ws_r1,
                client.websocket_connect(f"/v1/ws?token={tok_r2}&build_id={OLD}") as ws_r2,
            ):
                ws_r1.receive_json(), ws_r2.receive_json()
                ws_r1.send_json({"type": "room_host", "max_players": 2})
                assert ws_r1.receive_json()["type"] == "room_state"
                ws_r2.send_json({"type": "room_join", "code": code_r1})
                assert ws_r1.receive_json()["type"] == "room_state"
                assert ws_r2.receive_json()["type"] == "room_state"

            _, tok_s1, tok_s2, _ = imported(client)
            with (
                client.websocket_connect(f"/v1/ws?token={tok_s1}&build_id={OLD}") as ws_s1,
                client.websocket_connect(f"/v1/ws?token={tok_s2}&build_id={OLD}") as ws_s2,
            ):
                ws_s1.receive_json(), ws_s2.receive_json()
                ws_s2.send_json(dict(READY, fkind=5))
                assert ws_s2.receive_json()["type"] == "set_waiting"
                ws_s1.send_json(READY)
                assert ws_s1.receive_json()["type"] == "match_paired"
                assert ws_s2.receive_json()["type"] == "match_paired"


def test_running_room_game_is_not_cut_off(tmp_path: Path) -> None:
    app = create_app(_with_release(tmp_path), start_udp=False)
    with TestClient(app) as client:
        code_a, tok_a = register_user(client, "MARIO")
        _, tok_b = register_user(client, "FALCO")
        with (
            client.websocket_connect(f"/v1/ws?token={tok_a}&build_id={NEW}") as ws_a,
            client.websocket_connect(f"/v1/ws?token={tok_b}&build_id={NEW}") as ws_b,
        ):
            ws_a.receive_json(), ws_b.receive_json()
            ws_a.send_json({"type": "room_host", "max_players": 2})
            assert ws_a.receive_json()["type"] == "room_state"
            ws_b.send_json({"type": "room_join", "code": code_a})
            ws_a.receive_json(), ws_b.receive_json()

            # Even if the current release advances while the room is open, existing members finish their game.
            app.state.hub.settings = replace(app.state.hub.settings, current_build_ids=(0x3000,))
            ws_a.send_json({"type": "room_pick", "fkind": 0, "costume": 0, "ready": True})
            ws_a.receive_json(), ws_b.receive_json()
            ws_b.send_json({"type": "room_pick", "fkind": 1, "costume": 0, "ready": True})
            ws_a.receive_json(), ws_b.receive_json()
            ws_a.send_json({"type": "room_start", "shared_settings": [1]})
            assert ws_a.receive_json()["type"] == "room_state"
            assert ws_a.receive_json()["type"] == "room_launch"
            assert ws_b.receive_json()["type"] == "room_state"
            assert ws_b.receive_json()["type"] == "room_launch"
