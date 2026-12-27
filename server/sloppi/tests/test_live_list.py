"""The website's list of live matches."""
from __future__ import annotations

import base64
import re
from contextlib import ExitStack
from pathlib import Path

import pytest

from sloppi_server import live
from test_quickplay import client, connect, paired, wait  # noqa: F401  (client is a fixture)
from test_web import register

INPUTS = base64.b64encode(bytes(8)).decode()


def _play(client, ws, match_id: str, tick: int) -> None:
    """A player's game sends inputs, and this waits until the server has them."""
    ws.send_json(dict(type="spectate_data", match_id=match_id, from_tick=tick, inputs=INPUTS))
    ws.send_json(dict(type="presence_get"))
    while ws.receive_json()["type"] != "presence":
        pass


def _uid(client, tag: str) -> str:
    return client.app.state.db.conn.execute("SELECT id FROM users WHERE tag = ?", (tag,)).fetchone()["id"]


def _listed(client) -> str:
    page = client.get("/live")
    assert page.status_code == 200 and "Live matches" in page.text and "<script" not in page.text
    return page.text


def test_a_match_is_listed_while_it_is_played(client, monkeypatch):  # noqa: F811
    register(client, "LOOKER")
    assert 'href="/live">Live</a>' in client.get("/account").text
    with ExitStack() as stack:
        a, _, tok_a = connect(stack, client, "ALPHA")
        b, _, _ = connect(stack, client, "BRAVO")
        wait(a, ranked=True)
        b.send_json(dict(type="queue_join", ranked=True))
        mid = paired(client, a, b, "ranked", 6)
        assert "No match is being played right now" in _listed(client)  # paired, but no inputs yet

        _play(client, a, mid, 0)
        _play(client, a, mid, 10**12)  # a changed program: the time shown is ours, not its number
        assert "0:00 played" in _listed(client)
        client.app.state.hub.spectate.live[mid].first_data -= 75
        text = _listed(client)
        assert "ALPHA#" in text and "BRAVO#" in text and "Ranked · Dream Land · 1:15 played · nobody watching yet" in text
        assert "(Mario)" not in text  # picked after the pairing, on the character select
        client.app.state.hub.spectate.live[mid].viewers.add("someone")
        assert "1 watching" in _listed(client)
        assert f'href="sloppi64://watch/{mid}">Watch</a>' in text and "WEBSITE LINKS" in text
        for word in ("session_token", "rng_seed"):  # nothing to join with
            assert word not in text

        headers = {"Authorization": f"Bearer {tok_a}"}
        assert client.patch("/v1/me/watching", headers=headers, json={"allow_watching": False}).status_code == 200
        text = _listed(client)
        assert "ALPHA#" not in text and "BRAVO#" not in text
        assert client.patch("/v1/me/watching", headers=headers, json={"allow_watching": True}).status_code == 200
        assert "ALPHA#" in _listed(client)

        clock = live.time.monotonic()
        monkeypatch.setattr(live.time, "monotonic", lambda: clock + live.QUIET_SECONDS + 1)
        assert "ALPHA#" not in _listed(client)  # the game stopped sending


def test_no_watch_button_for_your_own_match_a_full_one_or_a_hidden_one(client):  # noqa: F811
    register(client, "LOOKER")
    with ExitStack() as stack:
        for tag in ("ALPHA", "BRAVO"):
            connect(stack, client, tag)
        setup = dict(mode="ranked", stage_kind=6, p1_fkind=0, p2_fkind=1)
        _open(client, "m", ["ALPHA", "BRAVO"], setup)
        assert 'href="sloppi64://watch/m"' in _listed(client)
        match = client.app.state.hub.spectate.live["m"]
        match.viewers.update(f"v{n}" for n in range(live.MAX_VIEWERS))
        text = _listed(client)
        assert "it is full" in text and "sloppi64://watch/" not in text
        match.viewers.clear()
        client.app.state.db.set_allow_watching(_uid(client, "ALPHA"), False)
        assert "sloppi64://watch/" not in _listed(client)
        client.app.state.db.set_allow_watching(_uid(client, "ALPHA"), True)
        _open(client, "own", ["ALPHA", "LOOKER"], setup)
        text = _listed(client)
        assert "LOOKER#" in text and "sloppi64://watch/own" not in text and 'href="sloppi64://watch/m"' in text


def test_only_who_is_signed_in_sees_the_list(client):  # noqa: F811
    answer = client.get("/live", follow_redirects=False)
    assert answer.status_code == 303 and answer.headers["location"] == "/login?next=/live"


def _open(client, match_id: str, players: list[str], setup: dict, **how):
    hub = client.app.state.hub
    hub.spectate.open(match_id, [_uid(client, tag) for tag in players], 1, setup, **how)
    match = hub.spectate.live[match_id]
    match.chunks, match.first_data = [dict(from_tick=600)], live.time.monotonic()
    match.last_data = match.first_data


def test_a_tournament_match_is_for_the_admin_of_its_event_only(client):  # noqa: F811
    register(client, "ORGA")
    with ExitStack() as stack:
        for tag in ("ALPHA", "BRAVO"):
            connect(stack, client, tag)
        db = client.app.state.db
        db.conn.execute("INSERT INTO startgg_events VALUES ('e', '1', 'slug', 'Made Up Cup', ?, '{}', NULL)", (_uid(client, "ORGA"),))
        db.conn.execute("INSERT INTO startgg_sets (set_id, event_id, entrant1, entrant2, user1, user2, tag1, tag2, round_text, state) "
                        "VALUES ('s', 'e', 1, 2, 1, 2, 'A', 'B', 'Final', 1)")
        db.conn.commit()
        mid = db.create_match("direct", _uid(client, "ALPHA"), _uid(client, "BRAVO"), 1, 49, "s", 1)
        _open(client, mid, ["ALPHA", "BRAVO"], dict(mode="direct", stage_kind=49, p1_fkind=0x1D, p2_fkind=0x49), always=True)
        assert "(Falco)" in _listed(client) and "Tournament · Battlefield" in _listed(client)
        for tag in ("ALPHA", "BRAVO"):
            db.set_allow_watching(_uid(client, tag), False)
        assert "ALPHA#" in _listed(client)  # the switch doesn't hide a tournament match from its admin
        client.cookies.clear()
        register(client, "OTHER")
        assert "ALPHA#" not in _listed(client)


@pytest.mark.parametrize("mode, what", [("ranked", "Ranked · Dream Land ·"), ("unranked", "Unranked ·"), ("direct", "Friend Code ·")])
def test_a_first_game_names_no_fighters_and_is_no_rematch(client, mode, what):  # noqa: F811
    """Quick Play and Friend Code pick after the pairing: what the search sent says nothing about the battle."""
    register(client, "LOOKER")
    with ExitStack() as stack:
        for tag in ("ALPHA", "BRAVO"):
            connect(stack, client, tag)
        _open(client, "m", ["ALPHA", "BRAVO"], dict(mode=mode, stage_kind=6, p1_fkind=0, p2_fkind=1))
        text = _listed(client)
        assert what in text and "(Mario)" not in text and "Rematch" not in text
        assert ("Dream Land" in text) == (mode == "ranked")


def test_a_rematch_names_no_fighters(client):  # noqa: F811
    register(client, "LOOKER")
    with ExitStack() as stack:
        for tag in ("ALPHA", "BRAVO"):
            connect(stack, client, tag)
        _open(client, "m.g2", ["ALPHA", "BRAVO"], dict(mode="ranked", stage_kind=6, p1_fkind=0, p2_fkind=1, game=2))
        text = _listed(client)
        assert "ALPHA#" in text and "Ranked · Rematch" in text and "(Mario)" not in text and "Dream Land" not in text


def test_a_room_of_three_lists_everybody(client):  # noqa: F811
    register(client, "LOOKER")
    with ExitStack() as stack:
        for tag in ("ALPHA", "BRAVO", "CHARLIE"):
            connect(stack, client, tag)
        _open(client, "room", ["ALPHA", "BRAVO", "CHARLIE"],
              dict(mode="friendly", stage_kind=16, picks=[dict(fkind=8), dict(fkind=0x21), dict(fkind=200)]))
        text = _listed(client)
        assert all(word in text for word in ("(Kirby)", "(Wario)", "(Another fighter)", "Friendly · Final Destination"))


def test_every_fighter_of_the_character_select_has_a_name():
    source = Path(__file__).resolve().parents[3] / "src" / "remix" / "data" / "menus" / "css_tables.c"
    if not source.is_file():
        pytest.skip("the character select's table is not in this copy of the code, so there is nothing to compare with")
    table = source.read_text(encoding="utf-8").split("dRemixCssIdTable[32] = {", 1)[1].split("};", 1)[0]
    picks = {int(n, 16) for n in re.findall(r"\*/\s*0x([0-9A-F]{2}),", table)}
    assert len(picks) == 30 and picks <= set(live.FIGHTERS)
