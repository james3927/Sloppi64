"""The owner's list of recordings: only the owner's account has it, and only replays of players who agreed to exactly that are in it."""
import re
import time

import pytest
from fastapi.testclient import TestClient

from sloppi_server.app import create_app
from sloppi_server.db import Database
from test_replays import auth, opt_in, uid, upload
from test_sloppi_server import make_settings, register_user
from test_web import csrf

PASSWORD = "supersecret1"


@pytest.fixture
def client(tmp_path):
    with TestClient(create_app(make_settings(tmp_path), start_udp=False)) as client:
        yield client


class Player:
    """A player with a browser of their own."""

    def __init__(self, client, tag):
        self.code, self.token = register_user(client, tag)
        self.id, self.app = uid(client, self.token), client
        self.web = TestClient(client.app)
        page = self.web.get("/login")
        answer = self.web.post("/login", data={"friend_code": self.code, "password": PASSWORD, "csrf_token": csrf(page)}, follow_redirects=False)
        assert answer.status_code == 303

    def question(self):
        return self.web.get("/account/uploads/replays")

    def press(self, value, page=None):
        return self.web.post("/account/privacy", data={"opt_in_replays": value, "csrf_token": csrf(page or self.web.get("/account"))},
                             follow_redirects=False).status_code

    def yes(self, page=None):
        page = page or self.question()
        return self.press(re.search(r'name="opt_in_replays" value="(on-[^"]+)"', page.text)[1], page)

    def recordings(self, **params):
        page = self.web.get("/recordings", params=params)
        assert page.status_code == 200
        return re.findall(r'href="/recordings/([^"]+)"', page.text)


@pytest.fixture
def people(client):
    owner, alice, bob = (Player(client, tag) for tag in ("OWNER", "ALICE", "BOB"))
    settings = client.app.state.settings
    object.__setattr__(settings, "owner_id", owner.id)
    return owner, alice, bob


def match(client, a, b, name):
    db = client.app.state.db
    with db.conn:
        db.conn.execute("INSERT INTO matches (id, mode, p1_user_id, p2_user_id, build_id, stage_kind, status, created_at) "
                        "VALUES (?, 'ranked', ?, ?, 1, 6, 'verified', ?)", (name, a.id, b.id, time.time()))
    return name


def test_the_owner_watches_those_who_agreed(client, people):
    owner, alice, bob = people
    assert "The owner of this server can watch" in alice.question().text and alice.yes() == 303
    opt_in(client, bob.token)  # in the game, whose text doesn't say it
    ours = upload(client, alice.token, match(client, alice, bob, "m1"), b"alice")
    theirs = upload(client, bob.token, "m1", b"bob")
    assert owner.recordings() == [ours] and owner.recordings(player="alice") == [ours] and owner.recordings(player="x") == []
    file = owner.web.get(f"/recordings/{ours}")
    assert file.content == b"alice" and "attachment" in file.headers["content-disposition"]
    assert owner.web.get(f"/recordings/{theirs}").status_code == 404
    assert 'href="/recordings"' in owner.web.get("/account").text and "browse the replays that you upload" in alice.question().text


def test_nobody_else_has_the_page(client, people):
    owner, alice, bob = people
    alice.yes()
    up = upload(client, alice.token, match(client, alice, bob, "m1"))
    for who in (alice, bob):
        assert who.web.get("/recordings").status_code == who.web.get(f"/recordings/{up}").status_code == 404
        assert "/recordings" not in who.web.get("/account").text
    guest = TestClient(client.app)
    for path in ("/recordings", f"/recordings/{up}"):
        assert guest.get(path, follow_redirects=False).status_code == 303
        assert guest.get(path, headers=auth(owner.token), follow_redirects=False).status_code == 303  # the website takes no token of a game


def test_off_ends_it_and_on_in_the_game_does_not_bring_it_back(client, people):
    owner, alice, bob = people
    alice.yes()
    old = upload(client, alice.token, match(client, alice, bob, "m1"), b"1")
    assert owner.recordings() == [old]
    opt_in(client, alice.token, on=False)
    assert owner.recordings() == [] and owner.web.get(f"/recordings/{old}").status_code == 404
    opt_in(client, alice.token)
    upload(client, alice.token, match(client, alice, bob, "m2"), b"2")
    assert owner.recordings() == []
    assert alice.press("off") == 303 and alice.yes() == 303
    assert owner.recordings() == []  # what was uploaded before stays out
    new = upload(client, alice.token, match(client, alice, bob, "m3"), b"3")
    assert owner.recordings() == [new]


def test_a_page_from_before_does_not_count(client, people):
    """Its button has the same id, but not the word that belongs to the new text."""
    owner, alice, bob = people
    value = re.search(r'value="(on-[0-9a-f]{32})-owner"', alice.question().text)[1]
    assert alice.press(value) == 303
    upload(client, alice.token, match(client, alice, bob, "m1"))
    assert owner.recordings() == [] and "can&#x27;t browse" in alice.question().text


def test_who_had_uploads_on_already_has_not_agreed(client, people):
    owner, alice, bob = people
    page = alice.question()
    opt_in(client, alice.token)
    seen = client.get("/v1/me", headers=auth(alice.token)).json()["opt_in_replays_id"]
    alice.yes(page)
    alice.press(f"on-{seen}-owner")
    upload(client, alice.token, match(client, alice, bob, "m1"))
    assert owner.recordings() == []


def test_an_old_question_gives_nothing(client, people):
    owner, alice, bob = people
    page = alice.question()
    alice.press("off")
    assert alice.yes(page) == 409 and not client.app.state.db.owner_may_watch(alice.id)
    opt_in(client, alice.token)
    assert not client.app.state.db.owner_may_watch(alice.id)


def test_an_opponent_is_named_only_if_they_agreed_too(client, people):
    owner, alice, bob = people
    alice.yes()
    first = upload(client, alice.token, match(client, alice, bob, "m1"), b"1")

    def shown(named):
        text, found = owner.web.get("/recordings").text, owner.recordings(player="bob")
        assert owner.recordings(player=bob.code) == found and owner.recordings(player="another") == []
        assert text.count("another player</td>") + text.count("BOB#") == len(owner.recordings()) and text.count(bob.code) == len(named)
        assert found == named

    shown([])  # never agreed
    opt_in(client, bob.token)
    shown([])  # uploads on, in the game
    assert bob.press("off") == 303 and bob.yes() == 303
    shown([])  # agreed only after this upload
    second = upload(client, alice.token, match(client, alice, bob, "m2"), b"2")
    shown([second])
    assert "BOB" not in owner.web.get(f"/recordings/{second}").headers["content-disposition"]
    opt_in(client, bob.token, on=False)
    shown([])  # turned off again
    assert sorted(owner.recordings()) == sorted([first, second])  # alice's agreement counts for the match


@pytest.mark.parametrize("who", ("uploader", "opponent", "third"))
def test_watching_off_hides_the_match_from_the_owner_too(client, people, who):
    owner, alice, bob = people
    carol, db = Player(client, "CAROL"), client.app.state.db
    alice.yes()
    up = upload(client, alice.token, match(client, alice, bob, "m1"))
    with db.conn:  # a friend room holds players that the match row does not name
        columns = {r["name"]: r for r in db.conn.execute("PRAGMA table_info(match_players)")}
        row = {n: 0 for n, r in columns.items() if r["notnull"] and r["dflt_value"] is None} | {"match_id": "m1", "user_id": carol.id}
        db.conn.execute(f"INSERT INTO match_players ({', '.join(row)}) VALUES ({', '.join('?' * len(row))})", tuple(row.values()))
    player = {"uploader": alice, "opponent": bob, "third": carol}[who]

    def there():
        code = owner.web.get(f"/recordings/{up}").status_code
        assert (owner.recordings() == [up]) == (code == 200) and code in (200, 404)
        return code == 200

    assert there()
    for on in (False, True):
        assert client.patch("/v1/me/watching", headers=auth(player.token), json={"allow_watching": on}).status_code == 200
        assert there() == on
    client.patch("/v1/me/watching", headers=auth(player.token), json={"allow_watching": False})
    db.delete_user(player.id)  # which sets the switch back to on
    assert not there()


def test_the_readme_clears_the_agreements_for_a_new_owner(client, people):
    from pathlib import Path
    owner, alice, _ = people
    alice.yes()
    db = client.app.state.db
    assert db.owner_may_watch(alice.id)
    readme = (Path(__file__).parents[1] / "README.md").read_text(encoding="utf-8")
    with db.conn:
        db.conn.execute(re.search(r"UPDATE users SET owner_view_id[^\\]+", readme)[0])
    assert not db.owner_may_watch(alice.id) and db.get_user_by_id(alice.id)["opt_in_replays"] == 1
    alice.press("off")
    assert alice.yes() == 303 and db.owner_may_watch(alice.id)


def test_debug_logs_and_deleted_accounts_are_not_there(client, people):
    owner, alice, bob = people
    alice.yes()
    me = client.get("/v1/me", headers=auth(alice.token)).json()
    client.patch("/v1/me/privacy", headers=auth(alice.token), json={"opt_in_debug": True, "opt_in_debug_id": me["opt_in_debug_id"]})
    allowed = {"X-Sloppi-Permission": client.get("/v1/me", headers=auth(alice.token)).json()["opt_in_debug_id"]}
    log = client.post("/v1/uploads/debug", headers=auth(alice.token) | allowed, data={"match_id": match(client, alice, bob, "m1")},
                      files={"file": ("d", b"log")}).json()["upload_id"]
    up = upload(client, alice.token, "m1")
    assert owner.recordings() == [up] and owner.web.get(f"/recordings/{log}").status_code == 404
    client.app.state.db.delete_user(alice.id)
    assert owner.recordings() == [] and owner.web.get(f"/recordings/{up}").status_code == 404


def test_a_deleted_account_keeps_nothing_of_the_agreement(client, people):
    _, alice, _ = people
    db, sql = client.app.state.db, "SELECT owner_view_id, owner_view_since FROM users WHERE id = ?"
    alice.yes()
    assert all(tuple(db.conn.execute(sql, (alice.id,)).fetchone()))
    db.delete_user(alice.id)
    assert tuple(db.conn.execute(sql, (alice.id,)).fetchone()) == ("", None)


def test_who_has_not_agreed_reads_that_an_opponent_can(client, people):
    _, alice, bob = people
    opt_in(client, bob.token)
    alice.yes()
    assert "If another player in a match agreed" in bob.question().text.replace("\n", " ")
    assert "can browse the replays that you upload" in alice.question().text and "another" not in alice.question().text


def test_a_server_without_an_owner_says_nothing_about_one(client):
    alice = Player(client, "ALICE")
    page = alice.question()
    assert "owner of this server" not in page.text and "-owner" not in page.text
    seen = client.get("/v1/me", headers=auth(alice.token)).json()["opt_in_replays_id"]
    assert alice.press(f"on-{seen}-owner") == 303 and not client.app.state.db.owner_may_watch(alice.id)
    assert alice.web.get("/recordings").status_code == 404


def test_a_restored_backup_and_an_older_database(tmp_path):
    db = Database(make_settings(tmp_path).db_path)
    user = db.create_user("ALICE", PASSWORD)["id"]
    db.update_privacy(user, True, None, db.get_user_by_id(user)["opt_in_replays_id"], owner_may_watch=True)
    assert db.owner_may_watch(user)
    db.after_a_backup([])
    assert not db.owner_may_watch(user)
    db.update_privacy(user, True, None, db.get_user_by_id(user)["opt_in_replays_id"])
    for name in ("owner_view_id", "owner_view_since"):  # as a server before this one left it
        db.conn.execute(f"ALTER TABLE users DROP COLUMN {name}")
    db.conn.commit()
    db.close()
    db = Database(make_settings(tmp_path).db_path)
    assert db.get_user_by_id(user)["opt_in_replays"] == 1 and not db.owner_may_watch(user)
    db.close()
