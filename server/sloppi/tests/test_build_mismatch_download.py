"""On a build mismatch, the player on an old build is pointed at the download page (release decision D7)."""
from dataclasses import replace
from pathlib import Path

from fastapi.testclient import TestClient

from sloppi_server.app import create_app
from sloppi_server.config import Settings
from test_sloppi_server import make_settings, register_user

URL = "https://example.test/sloppi64/releases"
NEW, OLD = 0x2000, 0x1000


def _direct_mismatch(settings: Settings, waiting_build: int, joining_build: int) -> tuple[dict | None, dict]:
    """A waits on B's friend code, then B connects. Returns (what A is pushed, if anything; B's reply)."""
    app = create_app(settings, start_udp=False)
    with TestClient(app) as client:
        code_a, tok_a = register_user(client, "MARIO")
        code_b, tok_b = register_user(client, "FALCO")
        with (
            client.websocket_connect(f"/v1/ws?token={tok_a}&build_id={waiting_build}") as ws_a,
            client.websocket_connect(f"/v1/ws?token={tok_b}&build_id={joining_build}") as ws_b,
        ):
            assert ws_a.receive_json()["type"] == "welcome"
            assert ws_b.receive_json()["type"] == "welcome"
            ws_a.send_json({"type": "direct_connect", "friend_code": code_b})
            assert ws_a.receive_json()["type"] == "direct_waiting"
            ws_b.send_json({"type": "direct_connect", "friend_code": code_a})
            reply_b = ws_b.receive_json()
            pushed_a = None
            if settings.download_url and settings.current_build_ids and waiting_build not in settings.current_build_ids:
                pushed_a = ws_a.receive_json()
            return pushed_a, reply_b


def _with_release(tmp_path: Path, *current: int) -> Settings:
    return replace(make_settings(tmp_path), download_url=URL, current_build_ids=current or (NEW,))


def test_unconfigured_message_is_unchanged(tmp_path: Path) -> None:
    settings = make_settings(tmp_path)
    assert settings.download_url == "" and settings.current_build_ids == ()
    app = create_app(settings, start_udp=False)
    with TestClient(app) as client:
        code_a, tok_a = register_user(client, "MARIO")
        code_b, tok_b = register_user(client, "FALCO")
        with (
            client.websocket_connect(f"/v1/ws?token={tok_a}&build_id={NEW}") as ws_a,
            client.websocket_connect(f"/v1/ws?token={tok_b}&build_id={OLD}") as ws_b,
        ):
            ws_a.receive_json(), ws_b.receive_json()
            ws_a.send_json({"type": "direct_connect", "friend_code": code_b})
            assert ws_a.receive_json()["type"] == "direct_waiting"
            ws_b.send_json({"type": "direct_connect", "friend_code": code_a})
            assert ws_b.receive_json() == {"type": "error", "message": "Build version mismatch with opponent."}


def test_old_joiner_is_told_to_update(tmp_path: Path) -> None:
    pushed_a, reply_b = _direct_mismatch(_with_release(tmp_path), waiting_build=NEW, joining_build=OLD)
    assert pushed_a is None
    assert reply_b["type"] == "error"
    assert reply_b["message"] == f"Build version mismatch with opponent. A newer Sloppi64 is out: {URL}"


def test_old_waiter_is_told_and_new_joiner_hears_why(tmp_path: Path) -> None:
    pushed_a, reply_b = _direct_mismatch(_with_release(tmp_path), waiting_build=OLD, joining_build=NEW)
    assert pushed_a == {"type": "error",
                        "message": f"Build version mismatch with opponent. A newer Sloppi64 is out: {URL}"}
    assert reply_b["message"] == f"Build version mismatch with opponent. Your opponent needs the newer Sloppi64: {URL}"


def test_url_without_current_build_points_both_at_latest(tmp_path: Path) -> None:
    pushed_a, reply_b = _direct_mismatch(replace(_with_release(tmp_path), current_build_ids=()), waiting_build=NEW, joining_build=OLD)
    assert pushed_a is None
    assert reply_b["message"] == f"Build version mismatch with opponent. Both players need the latest Sloppi64: {URL}"


def test_settings_read_download_env(monkeypatch) -> None:
    monkeypatch.setenv("SLOPPI_DOWNLOAD_URL", f" {URL} ")
    monkeypatch.setenv("SLOPPI_CURRENT_BUILD_ID", "0x2000")
    cfg = Settings.from_env()
    assert cfg.download_url == URL and cfg.current_build_ids == (NEW,)
    monkeypatch.setenv("SLOPPI_CURRENT_BUILD_ID", "8192, 0x3000")
    assert Settings.from_env().current_build_ids == (NEW, 0x3000)
    monkeypatch.setenv("SLOPPI_CURRENT_BUILD_ID", "")
    assert Settings.from_env().current_build_ids == ()


def test_second_current_id_is_not_outdated(tmp_path: Path) -> None:
    rmgk = 0x3000  # the same release with its RMG-K netcode on reports a second id
    pushed_a, reply_b = _direct_mismatch(_with_release(tmp_path, NEW, rmgk), waiting_build=NEW, joining_build=rmgk)
    assert pushed_a is None
    assert reply_b == {"type": "error", "message": "Build version mismatch with opponent."}


def test_quick_play_tells_an_old_build_instead_of_queueing_it(tmp_path: Path) -> None:
    app = create_app(_with_release(tmp_path), start_udp=False)
    with TestClient(app) as client:
        _, tok_a = register_user(client, "MARIO")
        _, tok_b = register_user(client, "FALCO")
        with (
            client.websocket_connect(f"/v1/ws?token={tok_a}&build_id={NEW}") as ws_a,
            client.websocket_connect(f"/v1/ws?token={tok_b}&build_id={OLD}") as ws_b,
        ):
            ws_a.receive_json(), ws_b.receive_json()
            for ranked in (True, False):
                ws_a.send_json({"type": "queue_join", "ranked": ranked})
                assert ws_a.receive_json()["type"] == "queued"  # the current build still waits normally
                ws_b.send_json({"type": "queue_join", "ranked": ranked})
                assert ws_b.receive_json() == {
                    "type": "error", "message": f"This Sloppi64 is out of date and can't be matched. Get the new one: {URL}"}
                assert client.get("/health").json()["queued_players"] == 1


def test_quick_play_queues_any_build_when_no_release_is_set(tmp_path: Path) -> None:
    app = create_app(make_settings(tmp_path), start_udp=False)
    with TestClient(app) as client:
        _, tok = register_user(client, "MARIO")
        with client.websocket_connect(f"/v1/ws?token={tok}&build_id={OLD}") as ws:
            ws.receive_json()
            ws.send_json({"type": "queue_join", "ranked": True})
            assert ws.receive_json()["type"] == "queued"
