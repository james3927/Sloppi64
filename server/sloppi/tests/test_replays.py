"""Tournament-admin replay browser: organizers see only their own events' replays, and only opted-in uploads."""
import time

import pytest
from fastapi.testclient import TestClient

from sloppi_server.app import create_app
from test_sloppi_server import make_settings, register_user
from test_web import register


@pytest.fixture
def client(tmp_path):
    with TestClient(create_app(make_settings(tmp_path), start_udp=False)) as client:
        yield client


def uid(client, token):
    return client.get("/v1/me", headers=auth(token)).json()["id"]


def auth(token):
    return {"Authorization": f"Bearer {token}"}


def event(db, eid, importer, name):
    with db.conn:
        db.conn.execute("INSERT INTO startgg_events (id, startgg_event_id, slug, name, importer_id, ruleset) "
                        "VALUES (?, ?, ?, ?, ?, '{}')", (eid, "sg" + eid, "slug-" + eid, name, importer))


def game(db, set_id, eid, p1, p2, tags, round_text, n=1):
    with db.conn:
        db.conn.execute("INSERT OR IGNORE INTO startgg_sets (set_id, event_id, entrant1, entrant2, user1, user2, tag1, tag2, "
                        "round_text, state) VALUES (?, ?, 1, 2, 1, 2, ?, ?, ?, 2)", (set_id, eid, *tags, round_text))
        mid = f"{set_id}-g{n}"
        db.conn.execute("INSERT INTO matches (id, mode, p1_user_id, p2_user_id, build_id, stage_kind, status, created_at, "
                        "set_id, game_number) VALUES (?, 'tournament', ?, ?, 1, 6, 'verified', ?, ?, ?)",
                        (mid, p1, p2, time.time(), set_id, n))
    return mid


def upload(client, token, match_id, data=b"replay-bytes"):
    allowed = {"X-Sloppi-Permission": client.get("/v1/me", headers=auth(token)).json()["opt_in_replays_id"]}
    r = client.post("/v1/uploads/replay", headers=auth(token) | allowed, data={"match_id": match_id},
                    files={"file": ("r.bin", data)})
    assert r.status_code == 200, r.text
    return r.json()["upload_id"]


def opt_in(client, token, on=True):
    seen = client.get("/v1/me", headers=auth(token)).json()["opt_in_replays_id"]
    assert client.patch("/v1/me/privacy", headers=auth(token), json={"opt_in_replays": on, "opt_in_replays_id": seen}).status_code == 200


def seed(client):
    db = client.app.state.db
    _, to_tok = register_user(client, "ORG")
    _, other_tok = register_user(client, "RIVAL")
    _, a_tok = register_user(client, "ALICE")
    _, b_tok = register_user(client, "BOB")
    to, other, a, b = (uid(client, t) for t in (to_tok, other_tok, a_tok, b_tok))
    event(db, "e1", to, "Mine")
    event(db, "e2", other, "Theirs")
    m1 = game(db, "s1", "e1", a, b, ("ALICE", "BOB"), "Winners Final")
    m2 = game(db, "s2", "e1", b, a, ("BOB", "ALICE"), "Grand Final")
    m3 = game(db, "s3", "e2", a, b, ("ALICE", "BOB"), "Pools")
    opt_in(client, a_tok)
    opt_in(client, b_tok)
    ids = {"a1": upload(client, a_tok, m1, b"A1"), "b2": upload(client, b_tok, m2, b"B2"),
           "a3": upload(client, a_tok, m3, b"A3")}
    return dict(to=to_tok, other=other_tok, a=a_tok, b=b_tok, ids=ids)


def listed(client, token, eid, **params):
    r = client.get(f"/v1/startgg/events/{eid}/replays", headers=auth(token), params=params)
    return r.status_code, [x["upload_id"] for x in r.json().get("replays", [])] if r.status_code == 200 else []


def test_organizer_sees_only_own_events(client):
    s = seed(client)
    ids = s["ids"]
    code, mine = listed(client, s["to"], "e1")
    assert code == 200 and set(mine) == {ids["a1"], ids["b2"]}
    assert listed(client, s["to"], "e2")[0] == 404  # someone else's event looks missing
    assert listed(client, s["other"], "e1")[0] == 404
    assert listed(client, s["other"], "e2")[1] == [ids["a3"]]
    r = client.get(f"/v1/startgg/replays/{ids['a1']}", headers=auth(s["to"]))
    assert r.status_code == 200 and r.content == b"A1" and "Winners_Final-game1-ALICE" in r.headers["content-disposition"]
    assert client.get(f"/v1/startgg/replays/{ids['a3']}", headers=auth(s["to"])).status_code == 404
    assert client.get(f"/v1/startgg/replays/{ids['a1']}", headers=auth(s["a"])).status_code == 404  # players aren't TOs
    assert client.get(f"/v1/startgg/replays/{ids['a1']}").status_code == 401


def test_filters(client):
    s = seed(client)
    ids = s["ids"]
    assert listed(client, s["to"], "e1", round="grand")[1] == [ids["b2"]]
    assert set(listed(client, s["to"], "e1", player="ali")[1]) == {ids["a1"], ids["b2"]}  # either side of the set
    assert listed(client, s["to"], "e1", set_id="s1")[1] == [ids["a1"]]
    assert listed(client, s["to"], "e1", player="nobody")[1] == []


def test_opting_out_hides_earlier_replays(client):
    s = seed(client)
    ids = s["ids"]
    opt_in(client, s["b"], False)
    assert listed(client, s["to"], "e1")[1] == [ids["a1"]]
    assert client.get(f"/v1/startgg/replays/{ids['b2']}", headers=auth(s["to"])).status_code == 404
    # Debug uploads never show up as replays.
    db = client.app.state.db
    with db.conn:
        db.conn.execute("UPDATE uploads SET kind = 'debug' WHERE id = ?", (ids["a1"],))
    assert listed(client, s["to"], "e1")[1] == []


def test_desk_page_lists_and_downloads(client):
    s = seed(client)
    register(client, "DESK")
    db = client.app.state.db
    desk_id = db.conn.execute("SELECT id FROM users WHERE tag = 'DESK'").fetchone()[0]
    with db.conn:
        db.conn.execute("UPDATE startgg_events SET importer_id = ? WHERE id = 'e1'", (desk_id,))
    page = client.get("/to/events/e1/replays", params={"round": "winners"})
    assert page.status_code == 200 and "Winners Final" in page.text and "Grand Final" not in page.text
    assert f'/to/replays/{s["ids"]["a1"]}' in page.text
    assert client.get(f'/to/replays/{s["ids"]["a1"]}').content == b"A1"
    assert client.get("/to/events/e2/replays").status_code == 404
    assert client.get(f'/to/replays/{s["ids"]["a3"]}').status_code == 404


# --- My matches: players see replays of matches they played in -----------------------------------------------------

def casual(db, mid, players, mode="ranked", winner=None):
    with db.conn:
        db.conn.execute("INSERT INTO matches (id, mode, p1_user_id, p2_user_id, build_id, stage_kind, status, created_at, "
                        "winner_user_id) VALUES (?, ?, ?, ?, 1, 6, 'verified', ?, ?)",
                        (mid, mode, players[0], players[1], time.time(), winner))
        if len(players) > 2:
            db.conn.executemany("INSERT INTO match_players (match_id, slot, user_id) VALUES (?, ?, ?)",
                                [(mid, i, p) for i, p in enumerate(players)])
    return mid


def mine(client, token, **params):
    r = client.get("/v1/me/replays", headers=auth(token), params=params)
    assert r.status_code == 200, r.text
    return [x["upload_id"] for x in r.json()["replays"]]


def test_players_see_only_their_matches(client):
    s = seed(client)
    ids = s["ids"]
    # Both players in a set see each other's opted-in uploads; the organizer and outsiders see none as players.
    assert set(mine(client, s["a"])) == {ids["a1"], ids["b2"], ids["a3"]}
    assert set(mine(client, s["b"])) == {ids["a1"], ids["b2"], ids["a3"]}
    assert mine(client, s["to"]) == [] and mine(client, s["other"]) == []
    r = client.get(f"/v1/me/replays/{ids['b2']}", headers=auth(s["a"]))
    assert r.status_code == 200 and r.content == b"B2" and "Mine-Grand_Final" in r.headers["content-disposition"]
    assert client.get(f"/v1/me/replays/{ids['a1']}", headers=auth(s["to"])).status_code == 404
    assert client.get(f"/v1/me/replays/{ids['a1']}", headers=auth(s["other"])).status_code == 404
    assert client.get("/v1/me/replays").status_code == 401
    assert client.get(f"/v1/me/replays/{ids['a1']}").status_code == 401
    assert client.get("/v1/me/replays/no-such-id", headers=auth(s["a"])).status_code == 404


def test_casual_and_room_matches(client):
    s = seed(client)
    db = client.app.state.db
    a, b, to, other = (uid(client, s[k]) for k in ("a", "b", "to", "other"))
    ranked = casual(db, "r1", [a, b], winner=a)
    room = casual(db, "room1", [to, other, a], mode="friendly")  # A is slot 3, only in match_players
    r_id, room_id = upload(client, s["a"], ranked, b"R"), upload(client, s["a"], room, b"ROOM")
    rows = {x["upload_id"]: x for x in client.get("/v1/me/replays", headers=auth(s["a"])).json()["replays"]}
    assert rows[r_id]["won"] == 1 and rows[r_id]["opponents"] == f"BOB#{db.conn.execute('SELECT discr FROM users WHERE id=?', (b,)).fetchone()[0]}"
    assert rows[r_id]["event_name"] is None and rows[r_id]["uploaded_by_me"] == 1
    assert "ORG#" in rows[room_id]["opponents"] and "RIVAL#" in rows[room_id]["opponents"]
    assert r_id in mine(client, s["b"]) and room_id not in mine(client, s["b"])
    assert room_id in mine(client, s["other"]) and r_id not in mine(client, s["other"])
    rows_b = {x["upload_id"]: x for x in client.get("/v1/me/replays", headers=auth(s["b"])).json()["replays"]}
    assert rows_b[r_id]["won"] == 0 and rows_b[r_id]["uploaded_by_me"] == 0
    assert mine(client, s["a"], opponent="rival") == [room_id]


def test_my_matches_respects_opt_out_and_debug(client):
    s = seed(client)
    ids = s["ids"]
    opt_in(client, s["b"], False)  # B's upload disappears for both players, A's stay visible to B
    assert ids["b2"] not in mine(client, s["a"])
    assert set(mine(client, s["b"])) == {ids["a1"], ids["a3"]}
    assert client.get(f"/v1/me/replays/{ids['b2']}", headers=auth(s["b"])).status_code == 404
    db = client.app.state.db
    with db.conn:
        db.conn.execute("UPDATE uploads SET kind = 'debug' WHERE id = ?", (ids["a1"],))
    assert ids["a1"] not in mine(client, s["a"])
    with db.conn:
        db.conn.execute("UPDATE users SET deleted_at = 1 WHERE tag = 'ALICE'")
    assert mine(client, s["b"]) == []


def test_nothing_of_a_deleted_friend_code_is_left(client):
    """The number of the friend code stayed in the lists of the other players."""
    s = seed(client)
    db, b = client.app.state.db, uid(client, s["b"])
    code, number = db.conn.execute("SELECT friend_code, discr FROM users WHERE id = ?", (b,)).fetchone()
    db.delete_user(b)
    said = client.get("/v1/me/replays", headers=auth(s["a"])).text
    assert "DELETED#" in said and code not in said and f"DELETED#{number}" not in said
    assert not [r for r in db.conn.iterdump() if code in r]
    with db.conn:  # an account that an older server deleted, and the next start
        db.conn.execute("UPDATE users SET discr = ? WHERE id = ?", (number, b))
    db._init_schema()
    assert f"DELETED#{number}" not in client.get("/v1/me/replays", headers=auth(s["a"])).text
    assert db.conn.execute("SELECT 'DEL#' || discr = friend_code FROM users WHERE id = ?", (b,)).fetchone()[0]


def test_a_deletion_is_one_step(client, monkeypatch):
    """The random code of a deleted account can be taken. That stopped the deletion half way, and the next change of anybody stored the half."""
    s = seed(client)
    db, a, b = client.app.state.db, uid(client, s["a"]), uid(client, s["b"])
    numbers = iter([5, 5, 6])
    monkeypatch.setattr("sloppi_server.db.secrets.randbelow", lambda n: next(numbers))
    db.delete_user(a), db.delete_user(b)
    codes = [r[0] for r in db.conn.execute("SELECT friend_code FROM users WHERE deleted_at IS NOT NULL ORDER BY friend_code")]
    assert codes == ["DEL#100005", "DEL#100006"]
    other = uid(client, s["other"])
    monkeypatch.setattr("sloppi_server.db.secrets.randbelow", lambda n: 7)
    with monkeypatch.context() as patch:
        real = db.conn
        class Stops:  # the last step fails
            def execute(self, sql, *args):
                if sql.startswith("UPDATE users SET tag = 'DELETED'"):
                    raise RuntimeError("stopped here")
                return real.execute(sql, *args)
            def __enter__(self): return real.__enter__()
            def __exit__(self, *e): return real.__exit__(*e)
            def commit(self): return real.commit()
        patch.setattr(db, "conn", Stops())
        with pytest.raises(RuntimeError):
            db.delete_user(other)
    db.conn.commit()
    assert db.get_user_by_id(other) and client.get("/v1/me", headers=auth(s["other"])).status_code == 200


def test_my_matches_page(client):
    s = seed(client)
    assert client.get("/matches", follow_redirects=False).status_code == 303
    page = register(client, "CAROL")
    assert "My matches" in page.text
    db = client.app.state.db
    carol = db.conn.execute("SELECT id FROM users WHERE tag = 'CAROL'").fetchone()[0]
    alice = db.conn.execute("SELECT id FROM users WHERE tag = 'ALICE'").fetchone()[0]
    empty = client.get("/matches")
    assert empty.status_code == 200 and "No replays yet" in empty.text and "uploads are off" in empty.text
    mid = casual(db, "c1", [alice, carol], winner=carol)
    rid = upload(client, s["a"], mid, b"C1")
    listing = client.get("/matches")
    assert f"/matches/{rid}" in listing.text and "ALICE#" in listing.text and "Win" in listing.text
    assert "Dream Land" in listing.text and s["ids"]["a1"] not in listing.text
    assert client.get(f"/matches/{rid}").content == b"C1"
    assert client.get(f"/matches/{s['ids']['a1']}").status_code == 404
    assert "No replays against" in client.get("/matches", params={"opponent": "zed"}).text
