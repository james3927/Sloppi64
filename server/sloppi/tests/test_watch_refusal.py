"""Tests for hiding matches and refusing spectate when allow_watching is off."""
import asyncio
import base64
from contextlib import ExitStack

from sloppi_server.spectate import SpectateHub
from test_quickplay import client, connect, paired, wait  # noqa: F401  (client is a fixture)


def _b64(data: bytes) -> str:
    return base64.b64encode(data).decode()

PRIVATE_END = {
    "type": "spectate_end",
    "reason": "private",
    "message": "These players don't share this match.",
}


def _set_watching(client, token: str, allow: bool) -> None:
    r = client.patch(
        "/v1/me/watching",
        json={"allow_watching": allow},
        headers={"Authorization": f"Bearer {token}"},
    )
    assert r.status_code == 200
    assert r.json()["allow_watching"] is allow


def test_watch_allowed_when_on_for_both(client):  # noqa: F811
    with ExitStack() as stack:
        a, _, _ = connect(stack, client, "WONA")
        b, _, _ = connect(stack, client, "WONB")
        v, _, _ = connect(stack, client, "WONV")
        wait(a, ranked=True)
        b.send_json(dict(type="queue_join", ranked=True))
        mid = paired(client, a, b, "ranked", 6)

        v.send_json(dict(type="spectate_request", match_id=mid))
        assert v.receive_json()["type"] == "spectate_start"
        assert client.app.state.hub.spectate.viewers(mid) == 1


def test_watch_refused_when_player_one_off(client):  # noqa: F811
    with ExitStack() as stack:
        a, _, tok_a = connect(stack, client, "P1OA")
        b, _, _ = connect(stack, client, "P1OB")
        v, _, _ = connect(stack, client, "P1OV")
        _set_watching(client, tok_a, False)
        wait(a, ranked=True)
        b.send_json(dict(type="queue_join", ranked=True))
        mid = paired(client, a, b, "ranked", 6)

        v.send_json(dict(type="spectate_request", match_id=mid))
        assert v.receive_json() == {**PRIVATE_END, "match_id": mid}
        assert client.app.state.hub.spectate.viewers(mid) == 0


def test_watch_refused_when_player_two_off(client):  # noqa: F811
    with ExitStack() as stack:
        a, _, _ = connect(stack, client, "P2OA")
        b, _, tok_b = connect(stack, client, "P2OB")
        v, _, _ = connect(stack, client, "P2OV")
        _set_watching(client, tok_b, False)
        wait(a, ranked=True)
        b.send_json(dict(type="queue_join", ranked=True))
        mid = paired(client, a, b, "ranked", 6)

        v.send_json(dict(type="spectate_request", match_id=mid))
        assert v.receive_json() == {**PRIVATE_END, "match_id": mid}
        assert client.app.state.hub.spectate.viewers(mid) == 0


def test_watch_refused_when_third_player_of_room_off(client):  # noqa: F811
    with ExitStack() as stack:
        _, code_1, _ = connect(stack, client, "RM1")
        _, code_2, _ = connect(stack, client, "RM2")
        _, code_3, tok_3 = connect(stack, client, "RM3")
        v, _, _ = connect(stack, client, "RMV")
        _set_watching(client, tok_3, False)

        db = client.app.state.db
        uids = [db.get_user_by_code(c)["id"] for c in (code_1, code_2, code_3)]
        mid = "room-match-3p"
        client.app.state.hub.spectate.open(
            mid, uids, 10, {"mode": "ffa", "players": [code_1, code_2, code_3]}, always=False
        )

        v.send_json(dict(type="spectate_request", match_id=mid))
        assert v.receive_json() == {**PRIVATE_END, "match_id": mid}
        assert client.app.state.hub.spectate.viewers(mid) == 0


def test_tournament_set_cannot_be_hidden_even_with_rematch(client):  # noqa: F811
    with ExitStack() as stack:
        a, code_a, tok_a = connect(stack, client, "TRNA")
        b, code_b, tok_b = connect(stack, client, "TRNB")
        v, _, _ = connect(stack, client, "TRNV")
        _set_watching(client, tok_a, False)
        _set_watching(client, tok_b, False)

        db = client.app.state.db
        uids = [db.get_user_by_code(code_a)["id"], db.get_user_by_code(code_b)["id"]]
        mid = "tourney-set-1"
        client.app.state.hub.spectate.open(
            mid, uids, 10, {"mode": "direct", "players": [code_a, code_b]}, always=True
        )

        v.send_json(dict(type="spectate_request", match_id=mid))
        assert v.receive_json()["type"] == "spectate_start"
        assert client.app.state.hub.spectate.viewers(mid) == 1

        a.send_json(dict(type="spectate_next", match_id=mid, game=2))
        assert v.receive_json() == {"type": "spectate_end", "match_id": mid, "reason": "finished"}
        v.send_json(dict(type="spectate_request", match_id=f"{mid}.g2"))
        start2 = v.receive_json()
        assert start2["type"] == "spectate_start" and start2["match_id"] == f"{mid}.g2"
        assert client.app.state.hub.spectate.viewers(f"{mid}.g2") == 1


def test_rematch_inherits_hidden_from_first_game(client):  # noqa: F811
    with ExitStack() as stack:
        a, _, tok_a = connect(stack, client, "REHA")
        b, _, _ = connect(stack, client, "REHB")
        v, _, _ = connect(stack, client, "REHV")
        _set_watching(client, tok_a, False)
        wait(a, ranked=True)
        b.send_json(dict(type="queue_join", ranked=True))
        mid = paired(client, a, b, "ranked", 6)

        a.send_json(dict(type="spectate_next", match_id=mid, game=2))
        v.send_json(dict(type="spectate_request", match_id=f"{mid}.g2"))
        assert v.receive_json() == {**PRIVATE_END, "match_id": f"{mid}.g2"}
        assert client.app.state.hub.spectate.viewers(f"{mid}.g2") == 0


def _presence_by_code(client, me_uid: str) -> dict[str, dict]:
    return {p["friend_code"]: p for p in client.app.state.hub.presence(me_uid)["players"]}


def test_presence_omits_match_id_for_hidden_match_and_rematch_including_players(client):  # noqa: F811
    with ExitStack() as stack:
        a, code_a, tok_a = connect(stack, client, "PRHA")
        b, code_b, _ = connect(stack, client, "PRHB")
        _, code_v, _ = connect(stack, client, "PRHV")
        _set_watching(client, tok_a, False)
        wait(a, ranked=True)
        b.send_json(dict(type="queue_join", ranked=True))
        mid = paired(client, a, b, "ranked", 6)

        db = client.app.state.db
        uid_a = db.get_user_by_code(code_a)["id"]
        uid_b = db.get_user_by_code(code_b)["id"]
        uid_v = db.get_user_by_code(code_v)["id"]

        for observer in (uid_v, uid_a, uid_b):
            by_code = _presence_by_code(client, observer)
            assert by_code[code_a]["state"] == "playing"
            assert by_code[code_a]["mode"] == "ranked"
            assert by_code[code_a]["opponent"] == code_b
            assert "match_id" not in by_code[code_a]
            assert by_code[code_b]["state"] == "playing"
            assert by_code[code_b]["mode"] == "ranked"
            assert by_code[code_b]["opponent"] == code_a
            assert "match_id" not in by_code[code_b]

        # Rematch also omits match_id from presence for everyone, including the players themselves.
        a.send_json(dict(type="spectate_next", match_id=mid, game=2))
        b.send_json(dict(type="spectate_next", match_id=mid, game=2))
        for observer in (uid_v, uid_a, uid_b):
            by_code = _presence_by_code(client, observer)
            assert by_code[code_a]["state"] == "playing"
            assert by_code[code_a]["mode"] == "ranked"
            assert by_code[code_a]["opponent"] == code_b
            assert "match_id" not in by_code[code_a]
            assert by_code[code_b]["opponent"] == code_a
            assert "match_id" not in by_code[code_b]


def test_presence_gives_no_match_id_once_the_match_is_not_live(client):  # noqa: F811
    # The server was restarted, or a player left the lobby: the row still says active, but the switch can't be asked.
    with ExitStack() as stack:
        a, code_a, tok_a = connect(stack, client, "PRLA")
        b, code_b, _ = connect(stack, client, "PRLB")
        _, code_v, _ = connect(stack, client, "PRLV")
        wait(a, ranked=True)
        b.send_json(dict(type="queue_join", ranked=True))
        mid = paired(client, a, b, "ranked", 6)
        client.app.state.hub.spectate.live.pop(mid)

        uid_v = client.app.state.db.get_user_by_code(code_v)["id"]
        for allow in (False, True):
            _set_watching(client, tok_a, allow)
            by_code = _presence_by_code(client, uid_v)
            for code in (code_a, code_b):
                assert by_code[code]["state"] == "playing"
                assert "match_id" not in by_code[code]


def test_presence_keeps_match_id_when_visible_or_tournament(client):  # noqa: F811
    with ExitStack() as stack:
        a, code_a, tok_a = connect(stack, client, "PRVA")
        b, code_b, tok_b = connect(stack, client, "PRVB")
        _, code_v, _ = connect(stack, client, "PRVV")
        wait(a, ranked=True)
        b.send_json(dict(type="queue_join", ranked=True))
        mid = paired(client, a, b, "ranked", 6)

        db = client.app.state.db
        uid_v = db.get_user_by_code(code_v)["id"]
        by_code = _presence_by_code(client, uid_v)
        assert by_code[code_a]["match_id"] == mid
        assert by_code[code_b]["match_id"] == mid

        # Tournament set keeps match_id even if both players turn allow_watching off.
        _set_watching(client, tok_a, False)
        _set_watching(client, tok_b, False)
        client.app.state.hub.spectate.live[mid].always = True
        by_code = _presence_by_code(client, uid_v)
        assert by_code[code_a]["match_id"] == mid
        assert by_code[code_b]["match_id"] == mid


def test_switch_off_during_match_kicks_viewer_and_on_again_resumes(client):  # noqa: F811
    with ExitStack() as stack:
        a, code_a, tok_a = connect(stack, client, "TOGA")
        b, _, _ = connect(stack, client, "TOGB")
        v, code_v, _ = connect(stack, client, "TOGV")
        wait(a, ranked=True)
        b.send_json(dict(type="queue_join", ranked=True))
        mid = paired(client, a, b, "ranked", 6)

        a.send_json(dict(type="spectate_data", match_id=mid, from_tick=0, inputs=_b64(b"\x00" * 16), settings_hash="ab12"))
        v.send_json(dict(type="spectate_request", match_id=mid))
        assert v.receive_json()["type"] == "spectate_start"
        assert v.receive_json()["from_tick"] == 0
        assert client.app.state.hub.spectate.viewers(mid) == 1

        # Player 1 switches allow_watching off mid-match: viewer is kicked with reason "private".
        _set_watching(client, tok_a, False)
        assert v.receive_json() == {"type": "spectate_end", "match_id": mid, "reason": "private"}
        spectate = client.app.state.hub.spectate
        uid_v = client.app.state.db.get_user_by_code(code_v)["id"]
        assert spectate.viewers(mid) == 0
        assert uid_v not in spectate.watching

        # Uploads and stored log continue undisturbed while hidden; new watch attempts are refused.
        a.send_json(dict(type="spectate_data", match_id=mid, from_tick=4, inputs=_b64(b"\x02" * 16)))
        v.send_json(dict(type="spectate_request", match_id=mid))
        assert v.receive_json() == {**PRIVATE_END, "match_id": mid}
        assert len(spectate.live[mid].chunks) == 2

        # Turning allow_watching back on makes the match watchable again with full backlog + live stream.
        _set_watching(client, tok_a, True)
        v.send_json(dict(type="spectate_request", match_id=mid))
        assert v.receive_json()["type"] == "spectate_start"
        assert v.receive_json()["from_tick"] == 0
        assert v.receive_json()["from_tick"] == 4
        a.send_json(dict(type="spectate_data", match_id=mid, from_tick=8, inputs=_b64(b"\x03" * 16)))
        assert v.receive_json()["from_tick"] == 8
        assert spectate.viewers(mid) == 1
        assert _presence_by_code(client, uid_v)[code_a]["match_id"] == mid


def test_switch_off_during_tournament_match_keeps_viewer(client):  # noqa: F811
    with ExitStack() as stack:
        a, code_a, tok_a = connect(stack, client, "TTOA")
        b, code_b, _ = connect(stack, client, "TTOB")
        v, _, _ = connect(stack, client, "TTOV")
        db = client.app.state.db
        uids = [db.get_user_by_code(code_a)["id"], db.get_user_by_code(code_b)["id"]]
        mid = "tourney-live-toggle"
        client.app.state.hub.spectate.open(
            mid, uids, 10, {"mode": "direct", "players": [code_a, code_b]}, always=True
        )

        v.send_json(dict(type="spectate_request", match_id=mid))
        assert v.receive_json()["type"] == "spectate_start"
        _set_watching(client, tok_a, False)
        a.send_json(dict(type="spectate_data", match_id=mid, from_tick=0, inputs=_b64(b"\x04" * 16)))
        live = v.receive_json()
        assert live["type"] == "spectate_data" and live["from_tick"] == 0
        assert client.app.state.hub.spectate.viewers(mid) == 1


def _hub_that_switches_off(after_inputs: int):
    """A hub with an open match of two players, where one switches off while input message number `after_inputs` goes out."""
    off: set[str] = set()
    got: list[tuple[str, str]] = []
    hub = SpectateHub(None, lambda uid: uid not in off)

    async def send(uid, msg):
        got.append((uid, msg["type"]))
        if msg["type"] == "spectate_data" and sum(kind == "spectate_data" for _, kind in got) == after_inputs:
            off.add("p1")
            await hub.drop_viewers("p1")

    hub.send = send
    hub.open("m", ["p1", "p2"], 1, {})
    return hub, got


def _input(tick: int) -> dict:
    return {"match_id": "m", "from_tick": tick, "inputs": _b64(bytes(8))}


def test_switching_off_stops_the_backlog_that_is_being_sent():
    hub, got = _hub_that_switches_off(1)

    async def run():
        for tick in (0, 60, 120):
            await hub.data("p1", _input(tick))
        await hub.watch("viewer", "m")

    asyncio.run(run())
    assert [kind for _, kind in got] == ["spectate_start", "spectate_data", "spectate_end"]


def test_switching_off_while_an_input_goes_out_reaches_nobody_else():
    hub, got = _hub_that_switches_off(1)

    async def run():
        for viewer in ("first", "second", "third"):
            await hub.watch(viewer, "m")
        await hub.data("p1", _input(0))

    asyncio.run(run())
    assert sum(kind == "spectate_data" for _, kind in got) == 1
    assert sorted(who for who, kind in got if kind == "spectate_end") == ["first", "second", "third"]


def test_a_match_of_a_deleted_account_is_hidden(client):  # noqa: F811
    assert client.app.state.hub._allows_watching("no-such-user") is False
