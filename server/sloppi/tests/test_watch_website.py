"""The "Let others watch my matches" switch on My account."""
from __future__ import annotations

import pytest
from fastapi.testclient import TestClient

from sloppi_server.app import create_app
from test_sloppi_server import make_settings
from test_web import csrf, register, submit


@pytest.fixture
def site(tmp_path):
    with TestClient(create_app(make_settings(tmp_path), start_udp=False)) as client:
        register(client, "ALPHA")
        client.uid = client.app.state.db.conn.execute("SELECT id FROM users").fetchone()["id"]
        yield client


def _allowed(client) -> bool:
    return client.app.state.db.get_user_by_id(client.uid)["allow_watching"]


def test_the_switch_is_on_and_turns_off_and_on(site):
    page = site.get("/account")
    assert "Let others watch my matches" in page.text and "Watching is <strong>on</strong>" in page.text
    assert "Tournament matches can always be watched" in page.text

    answer = submit(site, page, "/account/watching/off")
    assert answer.status_code == 303 and answer.headers["location"] == "/account?watching=saved"
    page = site.get(answer.headers["location"])
    assert "Watching is <strong>off</strong>" in page.text and "Saved." in page.text
    assert _allowed(site) is False

    submit(site, page, "/account/watching/on")
    assert _allowed(site) is True


def test_only_the_two_buttons_of_the_page_change_it(site):
    page = site.get("/account")
    assert site.post("/account/watching/off").status_code == 403  # no token of the page
    assert site.post("/account/watching/maybe", data={"csrf_token": csrf(page)}).status_code == 404
    assert site.get("/account/watching/off").status_code == 405
    site.cookies.clear()
    assert site.post("/account/watching/off", data={"csrf_token": csrf(page)}).status_code == 403
    assert site.app.state.db.get_user_by_id(site.uid)["allow_watching"] is True


def test_turning_it_off_here_cuts_off_those_who_watch(site):
    spectate = site.app.state.hub.spectate
    spectate.open("m", [site.uid, "somebody"], 1, {})
    spectate.live["m"].viewers.add("viewer")
    spectate.watching["viewer"] = "m"
    submit(site, site.get("/account"), "/account/watching/off")
    assert spectate.viewers("m") == 0 and "viewer" not in spectate.watching and "m" in spectate.live


def test_how_to_play_says_how_to_stop_being_watched(site):
    assert "Let others watch my matches" in site.get("/beta").text
