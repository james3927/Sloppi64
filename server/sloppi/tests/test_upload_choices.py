"""The player's last word on uploads counts, in whatever order the requests arrive: "on" has to name the id of what the player saw, "off" always
counts. What an upload needs is in test_uploads.py, and what a backup needs in test_prepare_backup.py."""
import re
import sqlite3
import threading

import pytest
from fastapi.testclient import TestClient

from sloppi_server.app import create_app
from sloppi_server.db import Database
from test_sloppi_server import make_settings, register_user
from test_web import csrf, register

KINDS = ("opt_in_replays", "opt_in_debug")


@pytest.fixture
def client(tmp_path):
    with TestClient(create_app(make_settings(tmp_path), start_udp=False)) as client:
        yield client


@pytest.fixture
def player(client):
    return Player(client, register_user(client, "ALPHA")[1])


class Player:
    def __init__(self, client, token):
        self.client, self.headers = client, {"Authorization": f"Bearer {token}"}

    def me(self):
        return self.client.get("/v1/me", headers=self.headers).json()

    def says(self):
        me = self.me()
        return tuple(bool(me[k]) for k in KINDS)

    def send(self, **body):
        return self.client.patch("/v1/me/privacy", headers=self.headers, json=body)

    def on(self, kind, seen):
        return self.send(**{kind: True, kind + "_id": seen})


def test_ids_are_random_and_never_come_back(client, player):
    """128 bits, and nothing about them can be foreseen: no order, no clock, nothing in common between two settings, accounts or databases."""
    seen = []
    for _ in range(40):
        for on in (False, True):
            me = player.send(opt_in_replays=on, opt_in_replays_id=player.me()["opt_in_replays_id"]).json()
            assert re.fullmatch("[0-9a-f]{32}", me["opt_in_replays_id"])
            seen.append(me["opt_in_replays_id"])
    others = [Player(client, register_user(client, f"P{i}")[1]).me() for i in range(5)]
    seen += [me[k + "_id"] for me in others for k in KINDS] + [player.me()["opt_in_debug_id"]]
    assert len(set(seen)) == len(seen) and seen != sorted(seen)


@pytest.mark.parametrize("kind", KINDS)
def test_a_late_opt_in_is_refused(player, kind):
    seen = player.me()[kind + "_id"]
    assert player.send(**{kind: False}).status_code == 200  # the newer refusal arrives first, and it was off before
    late = player.on(kind, seen)
    assert late.status_code == 409 and not any(player.says())
    assert player.on(kind, seen).status_code == 409  # nor when it is sent again
    stored = player.on(kind, player.me()[kind + "_id"])
    assert stored.status_code == 200 and stored.json()[kind] == 1 and player.says() == (kind == KINDS[0], kind == KINDS[1])
    assert stored.json()[kind + "_id"] == player.me()[kind + "_id"]


@pytest.mark.parametrize("kind", KINDS)
def test_an_opt_in_counts_once(player, kind):
    seen = player.me()[kind + "_id"]
    assert player.on(kind, seen).status_code == 200
    assert player.send(**{kind: False}).status_code == 200
    assert player.on(kind, seen).status_code == 409 and not any(player.says())  # the same request, delivered twice


def test_when_the_id_changes(player):
    ids = [player.me()["opt_in_debug_id"]]

    def after(response, status=200):
        assert response.status_code == status
        ids.append(player.me()["opt_in_debug_id"])
        return ids[-1] != ids[-2]

    assert after(player.send(opt_in_debug=False)) and after(player.send(opt_in_debug=False))
    assert after(player.on("opt_in_debug", ids[-1]))
    assert not after(player.on("opt_in_debug", ids[-1]))  # on already, and the player saw that
    assert not after(player.on("opt_in_debug", ids[0])) and player.says() == (False, True)  # an old id changes nothing either
    assert not after(player.send(opt_in_replays=False))  # each setting has its own


def test_two_switches_right_after_each_other(player):
    me = player.me()
    assert player.on("opt_in_replays", me["opt_in_replays_id"]).status_code == 200
    assert player.on("opt_in_debug", me["opt_in_debug_id"]).status_code == 200 and player.says() == (True, True)


def test_a_game_without_ids_can_only_turn_uploads_off(player):
    me = player.me()
    for seen in ({}, {"opt_in_replays_id": None}, {"opt_in_debug_id": me["opt_in_debug_id"]}, {"opt_in_replays_id": me["opt_in_debug_id"]},
                 {"opt_in_replays_rev": 0}):
        assert player.send(opt_in_replays=True, **seen).status_code == 409 and player.says() == (False, False)
    for seen in ("", "0", me["opt_in_replays_id"][:-1], me["opt_in_replays_id"] + "0", me["opt_in_replays_id"].upper() + "G", " " + me["opt_in_replays_id"],
                 0, -1, 0.0, True, 2**64, [me["opt_in_replays_id"]]):
        assert player.send(opt_in_replays=True, opt_in_replays_id=seen).status_code == 422 and player.says() == (False, False)
    assert player.on("opt_in_replays", me["opt_in_replays_id"]).status_code == 200
    assert player.send(opt_in_replays=False, opt_in_debug=True).status_code == 409  # the "off" in it counts all the same
    assert player.says() == (False, False)


@pytest.mark.parametrize("kind", KINDS)
def test_beta4_hears_that_its_off_was_stored(player, kind):
    """It always sends both settings, without ids, and shows OFF only after a 200."""
    me = player.me()
    for k in KINDS:
        assert player.on(k, me[k + "_id"]).status_code == 200
    answer = player.send(**{k: k != kind for k in KINDS})
    assert answer.status_code == 200 and player.says() == tuple(k != kind for k in KINDS)
    assert player.send(**{k: True for k in KINDS}).status_code == 409 and player.says() == tuple(k != kind for k in KINDS)


@pytest.mark.parametrize("kind", KINDS)
def test_a_request_that_is_not_clear(player, kind):
    """json keeps the last of two values and does not say so. These are real bytes, because no json library writes them."""
    seen = player.me()[kind + "_id"]
    clear = f'"{kind}":true,"{kind}_id":"{seen}"'

    def send(text):
        return player.client.patch("/v1/me/privacy", headers=player.headers | {"Content-Type": "application/json"}, content=text)

    other = KINDS[1 - KINDS.index(kind)]
    for text in (f'{{"{kind}":false,{clear}}}', f'{{{clear},"{kind}":true}}', f'{{"{kind}_id":"{"0" * 32}",{clear}}}', f'{{{clear},"{kind}_id":"{seen}"}}',
                 f'{{{clear},"{other}":false,"{other}":true}}', f'{{"opt\\u005fin{kind[6:]}":false,{clear}}}', f'{{{clear},"x":{{"a":1,"a":2}}}}',
                 f'[{{{clear}}}]', f'{{"{kind}":1,"{kind}_id":"{seen}"}}', f'{{"{kind}":"true","{kind}_id":"{seen}"}}', "", "null", "{", "[" * 100000, "\xff"):
        assert send(text).status_code == 422 and player.says() == (False, False), text[:80]
        assert player.me()[kind + "_id"] == seen
    assert send("{" + clear + "}").status_code == 200 and player.says()[KINDS.index(kind)]


def values(page):
    """What the buttons on this page send. Nothing else on it may say what they do, or what the player saw: a browser that goes back puts old ticks
    and texts into a new page, but no old button."""
    assert not re.search(r"<(input|select|textarea)[^>]*(opt_in|on-|_id)", page.text) and "<script" not in page.text
    found = re.findall(r'<button[^>]* name="(\w+)" value="([^"]*)"', page.text)
    assert len(re.findall("opt_in_", page.text)) == len(found)
    return found


class Site:
    def __init__(self, client):
        register(client)
        self.client, self.db = client, client.app.state.db
        self.uid = self.db.conn.execute("SELECT id FROM users").fetchone()["id"]

    def says(self):
        return tuple(bool(self.db.get_user_by_id(self.uid)[k]) for k in KINDS)

    def account(self):
        return self.client.get("/account")

    def question(self, kind):
        """The page that "On" opens."""
        (link,) = re.findall(rf'<a [^>]*href="(/account/uploads/{WORDS[kind]})"', self.account().text)
        return self.client.get(link)

    def press(self, page, name, value):
        return self.client.post("/account/privacy", data={name: value, "csrf_token": csrf(page)}, follow_redirects=False)

    def yes(self, page):
        (button,) = values(page)
        return self.press(page, *button)

    def off(self, page, kind):
        assert (kind, "off") in values(page)
        return self.press(page, kind, "off")


WORDS = dict(zip(KINDS, ("replays", "debug")))


@pytest.fixture
def site(client):
    return Site(client)


def test_my_account_can_only_turn_uploads_off(client, site):
    """Whatever a second click, a page that is loaded again or an old tab sends from there: it is an "off", or it opens a question."""
    for on in ((False, False), (True, False), (True, True)):
        for kind, wanted in zip(KINDS, on):
            if wanted and not site.says()[KINDS.index(kind)]:
                assert site.yes(site.question(kind)).status_code == 303
        page = site.account()
        assert site.says() == on and values(page) == [(k, "off") for k in KINDS]  # both, always, in the same place
        for kind, words in zip(KINDS, ("Replay uploads are <strong>", "Debug log uploads are <strong>")):
            assert words + ("on" if on[KINDS.index(kind)] else "off") in page.text
    assert client.get("/account/uploads/replays").status_code == client.get("/account/uploads/debug").status_code == 200 and site.says() == (True, True)
    assert client.get("/account/uploads/other").status_code == 404


def test_the_question_says_which_matches_are_meant(client, site):
    """Each question is a page of its own, so each has to say it (the review of 25 December 2026, seventh round, finding 22)."""
    for what in WORDS.values():
        text = " ".join(client.get(f"/account/uploads/{what}").text.split())
        assert "After a Quick Play, Friend Code or tournament match" in text and "Rematches on the character select, ROOMS and Direct IP are not uploaded" in text


@pytest.mark.parametrize("kind", KINDS)
def test_the_question_is_about_one_setting(site, kind):
    page = site.question(kind)
    (button,) = values(page)
    assert button[0] == kind and re.fullmatch("on-[0-9a-f]{32}", button[1]) and page.headers["cache-control"] == "no-store"
    assert "autofocus" not in page.text  # a key that is held down on the page before must not press it
    assert site.yes(page).status_code == 303 and site.says() == tuple(k == kind for k in KINDS)
    assert values(site.question(kind)) == [] and "They were on already" in site.question(kind).text


@pytest.mark.parametrize("kind", KINDS)
def test_an_old_question_is_worth_nothing(site, kind):
    """However long it was open, however late the click arrives, and however often the browser sends it."""
    page = site.question(kind)
    account = site.account()
    site.db.update_privacy(site.uid, *(False if k == kind else None for k in KINDS))  # turned off in the game, and it was off before
    for _ in range(3):  # and when that page is loaded again
        answer = site.yes(page)
        assert answer.status_code == 409 and "had changed since you opened the page" in answer.text and site.says() == (False, False)
    assert site.yes(site.question(kind)).status_code == 303 and site.says()[KINDS.index(kind)]
    for _ in range(2):  # "off" counts on any page, also on one from before it was turned on
        assert site.off(account, kind).status_code == 303 and site.says() == (False, False)
    assert site.yes(page).status_code == 409 and site.says() == (False, False)


def test_the_click_after_the_last_one(site):
    """The first click of a double click brings a new page. Whatever button of it the second one hits, and however late it arrives, no setting is on
    that the player did not turn on with a button that says so."""
    for first in KINDS:
        for second in KINDS:
            assert site.yes(site.question(first)).status_code == 303
            page = site.account()
            for _ in range(2):
                assert site.off(page, first).status_code == 303
                page = site.account()
                assert site.off(page, second).status_code == 303 and site.says() == (False, False)
            assert site.yes(site.question(first)).status_code == 303
            for name, value in values(site.account()):  # after "Yes"
                site.press(site.account(), name, value)
            assert site.says() == (False, False)


def test_what_no_button_sends(client, site):
    seen = site.db.get_user_by_id(site.uid)
    good = "on-" + seen["opt_in_replays_id"]
    token = csrf(site.account())
    bad = [b"", b"opt_in_replays=", b"opt_in_replays=on", b"opt_in_replays=on-", b"opt_in_replays=on-0", b"opt_in_replays=on-1-0", b"opt_in_replays=ON" + good[2:].encode(),
           b"opt_in_replays=" + good.upper().encode(), b"opt_in_replays=" + good.encode() + b"%20", b"opt_in_replays=" + good.encode() + b"0", b"opt_in_debug=" + good.encode(),
           b"opt_in_replays=" + good.encode() + b"&opt_in_debug=on", b"opt_in_replays=" + good.encode() + b"&other=1",
           b"opt_in_replays=" + good.encode() + b"&opt_in_debug=on-" + seen["opt_in_debug_id"].encode()]
    twice = [b"opt_in_replays=off&opt_in_replays=" + good.encode(), b"opt_in_replays=" + good.encode() + b"&opt_in_replays=off",
             b"opt_in_replays=" + good.encode() + b"&opt_in_replays=" + good.encode(), b"opt_in_replays=" + good.encode() + b"&csrf_token=x"]
    for body, status in [(b, 409) for b in bad] + [(b, 400) for b in twice]:
        answer = client.post("/account/privacy", content=body + b"&csrf_token=" + token.encode(), headers={"Content-Type": "application/x-www-form-urlencoded"},
                             follow_redirects=False)
        assert answer.status_code == status and site.says() == (False, False), body
        assert site.db.get_user_by_id(site.uid)["opt_in_replays_id"] == seen["opt_in_replays_id"]
    assert client.post("/account/privacy", content=b"opt_in_replays=" + good.encode(), headers={"Content-Type": "application/x-www-form-urlencoded"}).status_code == 403


def test_a_page_that_needs_a_sign_in(client, site):
    page = site.question(KINDS[0])
    site.client.cookies.clear()
    assert client.get("/account/uploads/replays", follow_redirects=False).headers["location"] == "/login"
    assert site.yes(page).status_code == 403 and site.says() == (False, False)


def test_off_on_a_page_whose_sign_in_has_ended(client, site):
    """The player has to hear that this "off" did not count. The page looks as if it did something."""
    kind = KINDS[0]
    seen = site.db.get_user_by_id(site.uid)
    assert site.db.update_privacy(site.uid, True, None, seen[kind + "_id"])
    token = csrf(site.account())
    with site.db.conn:
        site.db.conn.execute("UPDATE auth_tokens SET expires_at = 1 WHERE user_id = ?", (site.uid,))
    answer = client.post("/account/privacy", data={kind: "off", "csrf_token": token})
    assert answer.url.path == "/login" and "nothing was changed" in answer.text and site.says() == (True, False)
    assert "nothing was changed" not in client.get("/login").text


def test_server_code_from_before_the_ids(site):
    """It writes the settings and knows no ids. The database changes them all the same, or a late "on" could count after that."""
    db, uid = site.db, site.uid
    seen = {db.get_user_by_id(uid)[k + "_id"] for k in KINDS}
    for kind in KINDS:
        for value in (1, 0, 0):
            db.conn.execute(f"UPDATE users SET {kind} = ? WHERE id = ?", (value, uid))
            db.conn.commit()
            now = db.get_user_by_id(uid)[kind + "_id"]
            assert now not in seen and len(now) == 32
            seen.add(now)
    before = db.get_user_by_id(uid)
    db.conn.execute("UPDATE users SET opt_in_replays = 1, opt_in_debug = 1 WHERE id = ?", (uid,))  # both at once
    after = db.get_user_by_id(uid)
    assert all(before[k + "_id"] != after[k + "_id"] for k in KINDS) and after["opt_in_replays_id"] != after["opt_in_debug_id"]
    db.conn.execute("UPDATE users SET opt_in_replays = 1, tag = tag WHERE id = ?", (uid,))
    assert db.get_user_by_id(uid) == after
    for old in seen:
        db.update_privacy(uid, False, False)
        assert not db.update_privacy(uid, True, True, old, old) and site.says() == (False, False)


@pytest.mark.parametrize("version", ["beta4", "round 6"])
def test_an_old_database_keeps_what_players_chose(tmp_path, version):
    path = tmp_path / "old.db"
    db = Database(path)
    ids = [db.create_user(tag, "test-password")["id"] for tag in ("ALPHA", "BRAVO", "COCOA")]
    for uid, kind in zip(ids, KINDS):
        db.conn.execute(f"UPDATE users SET {kind} = 1 WHERE id = ?", (uid,))
    db.conn.commit()
    before = [{k: db.get_user_by_id(i)[k] for k in KINDS} for i in ids]
    db.close()
    with sqlite3.connect(path) as raw:
        for name in KINDS:
            raw.execute(f"DROP TRIGGER {name}_changes")
            raw.execute(f"DROP TRIGGER {name}_begins")
            raw.execute(f"ALTER TABLE users DROP COLUMN {name}_id")
            if version == "round 6":  # a test version that counted, and was never on the live server
                raw.execute(f"ALTER TABLE users ADD COLUMN {name}_rev INTEGER NOT NULL DEFAULT 0")
                raw.execute(f"CREATE TRIGGER {name}_counts AFTER UPDATE OF {name} ON users WHEN NOT (OLD.{name} AND NEW.{name}) "
                            f"BEGIN UPDATE users SET {name}_rev = {name}_rev + 1 WHERE id = NEW.id; END")
        raw.execute("ALTER TABLE users ADD COLUMN opt_in_replays_id TEXT NOT NULL DEFAULT ''")  # it stopped in the middle of an upgrade
    raw.close()
    kept = None
    for _ in range(3):
        db = Database(path)
        users = [db.get_user_by_id(i) for i in ids]
        assert [{k: u[k] for k in KINDS} for u in users] == before
        now = [u[k + "_id"] for u in users for k in KINDS]
        assert len(set(now)) == 6 and all(re.fullmatch("[0-9a-f]{32}", i) for i in now) and now == (kept or now)  # each its own, and only once
        kept = now
        db.close()
    db = Database(path)
    assert not db.update_privacy(ids[0], None, True) and not db.update_privacy(ids[0], None, True, None, "") and db.update_privacy(ids[0], False, None)
    assert db.get_user_by_id(ids[0])["opt_in_replays_id"] != kept[0] and not db.conn.execute("SELECT 1 FROM sqlite_master WHERE name LIKE '%_counts'").fetchone()
    new = db.create_user("DELTA", "test-password")
    assert len({new[k + "_id"] for k in KINDS}) == 2
    db.close()


def test_a_deleted_account(client, player):
    db = client.app.state.db
    me = player.me()
    on = player.on("opt_in_replays", me["opt_in_replays_id"]).json()
    db.delete_user(me["id"])
    row = db.conn.execute("SELECT * FROM users WHERE id = ?", (me["id"],)).fetchone()
    for seen in (me["opt_in_replays_id"], on["opt_in_replays_id"], row["opt_in_replays_id"]):
        assert not db.update_privacy(me["id"], True, True, seen, seen)
    row = db.conn.execute("SELECT * FROM users WHERE id = ?", (me["id"],)).fetchone()
    assert (row["opt_in_replays"], row["opt_in_debug"]) == (0, 0) and row["opt_in_replays_id"] != on["opt_in_replays_id"]
    _, token = register_user(client, "ALPHA")  # a new account starts with both off, and ids of its own
    new = Player(client, token)
    assert new.says() == (False, False) and new.me()["opt_in_replays_id"] not in (me["opt_in_replays_id"], on["opt_in_replays_id"])
    assert new.on("opt_in_replays", on["opt_in_replays_id"]).status_code == 409


def test_many_requests_at_once(tmp_path):
    """Whatever the threads do: once an "off" is stored, no "on" from before it can win."""
    db = Database(tmp_path / "t.db")
    uid = db.create_user("ALPHA", "test-password")["id"]
    wrong, ids = [], set()

    def player():
        for _ in range(150):
            seen = db.get_user_by_id(uid)["opt_in_replays_id"]
            ids.add(seen)
            db.update_privacy(uid, False, None)
            if db.update_privacy(uid, True, None, seen):
                wrong.append(seen)

    threads = [threading.Thread(target=player) for _ in range(6)]
    for t in threads:
        t.start()
    for t in threads:
        t.join()
    assert not wrong and db.get_user_by_id(uid)["opt_in_replays"] == 0 and db.get_user_by_id(uid)["opt_in_replays_id"] not in ids
    db.close()
