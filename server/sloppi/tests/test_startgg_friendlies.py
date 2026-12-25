"""Warm-ups use the direct result path without a bracket or ratings."""
import json

from test_startgg import READY, imported, mine, server, socket, start_game, submit


JOIN = dict(type="set_join", set_id="s1")
CANCEL = dict(type="set_cancel", set_id="s1")


def test_join_and_select_modes_before_ready(server):
    c, _ = server
    host, a, b, _ = imported(c)
    with socket(c, host) as outsider, socket(c, a) as one, socket(c, b) as two:
        for ws in (outsider, one, two):
            assert ws.receive_json()["type"] == "welcome"
        mode = dict(type="set_mode", set_id="s1", friendly=True)
        for msg in (JOIN, mode):
            outsider.send_json(msg)
            assert outsider.receive_json()["type"] == "error"
        for msg in (dict(mode, friendly=1), dict(READY, friendly="false")):
            one.send_json(msg)
            assert one.receive_json()["type"] == "error"

        one.send_json(JOIN)
        assert one.receive_json()["type"] == "set_waiting"
        one.send_json(CANCEL)
        assert one.receive_json()["type"] == "set_cancelled"
        two.send_json(JOIN)
        assert two.receive_json()["type"] == "set_waiting"
        one.send_json(JOIN)
        for ws, tag in ((one, "Falco"), (two, "Foxy")):
            msg = ws.receive_json()
            assert msg["type"] == "set_joined" and msg["opponent_tag"] == tag
            assert msg["set"]["event_name"] == "Remix Weekly #1"
            assert msg["set"]["round_text"] == "Winners Round 1"
            assert msg["set"]["stage_kinds"] == [6, 49, 16]
        for friendly in (True, False):
            one.send_json(dict(mode, friendly=friendly))
            assert two.receive_json() == dict(type="set_opponent_mode", set_id="s1", friendly=friendly)
        assert not c.app.state.hub.sets.waiting
        assert not c.app.state.db.conn.execute("SELECT * FROM matches").fetchall()


def test_mismatch_retains_both_until_cancel_or_new_ready(server):
    c, _ = server
    _, a, b, _ = imported(c)
    with socket(c, a) as one, socket(c, b) as two:
        one.receive_json()
        two.receive_json()
        one.send_json(dict(READY, friendly=True, stage_kind=49))
        assert one.receive_json()["type"] == "set_waiting"
        two.send_json(READY)
        for ws, friendly in ((one, False), (two, True)):
            assert ws.receive_json() == dict(type="set_mode_mismatch", set_id="s1", opponent_friendly=friendly)
        assert mine(c, a)[0]["status"] == mine(c, b)[0]["status"] == "waiting"
        assert not c.app.state.db.conn.execute("SELECT * FROM matches").fetchall()
        one.send_json(dict(CANCEL, ready_only=True))
        assert one.receive_json()["type"] == "set_cancelled"
        one.send_json(dict(READY, friendly=False))
        for ws in (one, two):
            msg = ws.receive_json()
            assert msg["type"] == "match_paired" and msg["set"]["game_number"] == 1
            assert msg["stage_kind"] == 6


def test_repeated_friendlies_and_loser_pick_leave_only_two_reported_games(server):
    c, mock = server
    _, a, b, _ = imported(c)
    db = c.app.state.db.conn
    with socket(c, a) as one, socket(c, b) as two:
        one.receive_json()
        two.receive_json()

        def warm_up(game, choice, expected, winner=0):
            before = db.execute("SELECT * FROM startgg_sets").fetchall()
            ratings = db.execute("SELECT * FROM ratings ORDER BY user_id,mode").fetchall()
            two.send_json(dict(READY, game_number=game, friendly=True, stage_kind=16))
            assert two.receive_json()["type"] == "set_waiting"
            one.send_json(dict(READY, game_number=game, friendly=True, stage_kind=choice))
            pa, pb = one.receive_json(), two.receive_json()
            assert pa["match_id"] == pb["match_id"]
            for slot, msg in enumerate((pa, pb)):
                assert msg["type"] == "match_paired" and msg["slot"] == slot
                assert msg["mode"] == "direct" and msg["friendly"] and "set" not in msg
                assert msg["stage_kind"] == expected
            row = db.execute("SELECT set_id,game_number FROM matches WHERE id=?", (pa["match_id"],)).fetchone()
            assert tuple(row) == (None, None)
            assert db.execute("SELECT * FROM startgg_sets").fetchall() == before
            assert submit(c, pa, a, winner_slot=winner) == "pending_opponent"
            assert submit(c, pa, b, winner_slot=winner) == "verified"
            assert db.execute("SELECT * FROM startgg_sets").fetchall() == before
            assert db.execute("SELECT * FROM ratings ORDER BY user_id,mode").fetchall() == ratings
            assert not mock.state.reported

        warm_up(1, 49, 49)
        warm_up(1, 255, 6, winner=-1)
        first, _ = start_game(one, two)
        one.send_json(dict(READY, friendly=True))
        assert one.receive_json()["type"] == "error"
        assert submit(c, first, a) == "pending_opponent"
        assert submit(c, first, b) == "verified"
        for ws in (one, two):
            update = ws.receive_json()
            assert update["next_game"] == 2 and update["event_name"] == "Remix Weekly #1"
        warm_up(2, None, 6, winner=1)
        warm_up(2, 49, 49)
        second, _ = start_game(one, two, game=2, stage2=16)
        assert second["set"]["score"] == [1, 0] and second["set"]["stage_picker"] == "opponent"
        assert submit(c, second, a) == "pending_opponent"
        assert submit(c, second, b) == "verified"
        for ws, score in ((one, [2, 0]), (two, [0, 2])):
            update = ws.receive_json()
            assert update["score"] == score and update["reported"]
        assert len(mock.state.reported) == 1
        assert [g["gameNum"] for g in mock.state.reported[0]["gameData"]] == [1, 2]
        one.send_json(dict(READY, game_number=3, friendly=True))
        assert one.receive_json()["type"] == "error"


def test_friendly_uses_event_stages_outside_quick_play(server):
    c, _ = server
    _, a, b, _ = imported(c)
    with c.app.state.db.conn as db:
        rules = json.loads(db.execute("SELECT ruleset FROM startgg_events").fetchone()[0])
        rules["stage_kinds"] = [77, 0]
        db.execute("UPDATE startgg_events SET ruleset=?", (json.dumps(rules),))
    with socket(c, a) as one, socket(c, b) as two:
        one.receive_json()
        two.receive_json()
        one.send_json(dict(READY, friendly=True, stage_kind=0))
        assert one.receive_json()["type"] == "set_waiting"
        two.send_json(dict(READY, friendly=True, stage_kind=77))
        assert one.receive_json()["stage_kind"] == two.receive_json()["stage_kind"] == 0
    assert mine(c, a)[0]["status"] == "callable"
