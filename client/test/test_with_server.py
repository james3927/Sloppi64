"""The real client worker and the real server code together: what is stored, whatever the order of events.

test_sloppi_client plays the game: the real sloppi_client.cpp with its queue, its worker and its clean-up of uploads. This test carries every request of it
to the real server application with a real SQLite file, and decides when an answer arrives. Accounts and matches are made up. Build the client tests
first (client/README.md); SLOPPI_CLIENT_TEST names the program if it is not in build/client.
"""
import json
import os
import random
import re
import shutil
import sqlite3
import subprocess
import sys
from contextlib import closing
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[2]
SERVER = Path(os.environ.get("SLOPPI_SERVER", ROOT / "server/sloppi"))
PROGRAM = Path(os.environ.get("SLOPPI_CLIENT_TEST", ROOT / "build/client" / ("test_sloppi_client.exe" if os.name == "nt" else "test_sloppi_client")))
sys.path[:0] = [str(SERVER), str(SERVER / "tests")]
from fastapi.testclient import TestClient  # noqa: E402
from sloppi_server.app import create_app  # noqa: E402
from test_sloppi_server import make_settings  # noqa: E402

KINDS = ("opt_in_replays", "opt_in_debug")
PASSWORD = "made-up-word-1"


class Game:
    """One window of the game."""

    def __init__(self, server):
        assert PROGRAM.is_file(), f"build the client tests first: no {PROGRAM}"
        self.server, self.old = server, False
        self.process = subprocess.Popen([PROGRAM, "server"], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True, encoding="utf-8")
        self.switches = None

    def do(self, what, **more):
        self.process.stdin.write(json.dumps({"do": what, **more}) + "\n")
        self.process.stdin.flush()
        line = self.process.stdout.readline()
        assert line.startswith("{"), line
        said = json.loads(line)
        self.switches = said["switches"]
        return said

    def next(self):
        return self.do("next")["call"]

    def carry(self, call):
        """The server gets the request. Its answer is on the way after that, and the game does not have it yet."""
        headers = {"Content-Type": call["type"]} if call["type"] else {}
        if call["token"]:
            headers["Authorization"] = f"Bearer {call['token']}"
        if call.get("permission"):
            headers["X-Sloppi-Permission"] = call["permission"]
        answer = self.server.http.request(call["method"], call["path"], headers=headers, content=bytes.fromhex(call["body"]))
        self.server.look()
        return answer

    def hear(self, response):
        """The answer arrives. Nothing: the game gives up. With an old server it has no ids."""
        text = re.sub(r',"opt_in_\w+_id":"\w+"', "", response.text) if self.old and response else response.text if response else ""
        self.do("answer", status=response.status_code if response else 0, body=text)

    def work(self, until=None):
        """Every request goes to the server and is answered at once, up to one to this path, which stays open."""
        for _ in range(50):
            call = self.next()
            if call is None:
                assert until is None, f"no request to {until}"
                return None
            if until and call["path"] == until:
                return call
            self.hear(self.carry(call))
        raise AssertionError("it never ends")

    def close(self):
        self.process.kill()
        self.process.wait()


class Server:
    def __init__(self, folder):
        self.folder, self.cfg = folder, make_settings(folder)
        self.look = lambda: None  # after every request that can change what is stored or allowed
        self.start()
        self.users = [self.http.post("/v1/auth/register", json={"tag": tag, "password": PASSWORD}).json() for tag in ("ALPHA", "BRAVO")]
        self.code = self.users[0]["user"]["friend_code"]
        self.sign_in()

    def start(self):
        self.http = TestClient(create_app(self.cfg, start_udp=False))
        self.http.__enter__()
        self.db = self.http.app.state.db

    def close(self):
        self.http.__exit__(None, None, None)
        self.db.close()

    def sign_in(self):
        """On the website, as anybody would."""
        self.web = TestClient(self.http.app)
        form = {"friend_code": self.code, "password": PASSWORD, "csrf_token": self.token(self.web.get("/login"))}
        assert self.web.post("/login", data=form).url.path == "/account"

    @staticmethod
    def token(page):
        return re.search(r'name="csrf_token" value="([^"]+)"', page.text)[1]

    def question(self, kind):
        page = self.web.get("/account/uploads/" + ("replays" if kind == KINDS[0] else "debug"))
        return dict(re.findall(r'<button[^>]* name="(opt_in_\w+)" value="([^"]+)"', page.text)) | {"csrf_token": self.token(self.web.get("/account"))}

    def press(self, form):
        status = self.web.post("/account/privacy", data=form, follow_redirects=False).status_code
        self.look()
        return status

    def turn(self, kind, on):
        """The player decides on the website, and sees what is there first. Exactly this switch has to say so, on the page and in the database."""
        form = self.question(kind) if on else {kind: "off", "csrf_token": self.token(self.web.get("/account"))}
        assert self.press(form) == 303
        name = "Replay" if kind == KINDS[0] else "Debug log"
        assert f"{name} uploads are <strong>{'on' if on else 'off'}</strong>" in self.web.get("/account").text
        assert self.db.get_user_by_id(self.users[0]["user"]["id"])[kind] == on

    def match(self):
        return self.db.create_match("ranked", self.users[0]["user"]["id"], self.users[1]["user"]["id"], 7, 6)

    def stored(self):
        """What the server keeps: rows and files."""
        rows = [tuple(r) for r in self.db.conn.execute("SELECT match_id, kind FROM uploads ORDER BY created_at").fetchall()]
        files = [f for f in (self.folder / "uploads").rglob("*") if f.is_file()]
        return rows, len(files)


@pytest.fixture
def server(tmp_path, monkeypatch):
    monkeypatch.setattr("sloppi_server.web.LoginAttempts.allow", lambda *args: True)  # these players sign in more often than anybody may
    server = Server(tmp_path)
    yield server
    server.close()


def log_in(game):
    game.do("log in", code=game.server.code, password=PASSWORD)
    game.work()


@pytest.fixture
def game(server):
    game = Game(server)
    log_in(game)
    yield game
    game.close()


def begin(server, game, *kinds):
    """Uploads are on, and the game knows it."""
    for kind in kinds:
        if not server.db.get_user_by_id(server.users[0]["user"]["id"])[kind]:
            server.turn(kind, True)
    if not game.do("refresh")["signed_in"]:
        log_in(game)
    game.work()
    assert [s == "ON" for s in game.switches] == [k in kinds for k in KINDS]


def play(game, kind=None, match=None):
    match = match or game.server.match()
    game.do("play", match=match), game.do("finish", match=match, desync=kind != KINDS[0])
    return match


def pair_and_play(game, kind):
    """As a match really begins: the server says who plays, the game connects, and only then does the battle start."""
    match = game.server.match()
    game.do("pair", match=match)
    game.work()
    play(game, kind, match)
    game.work()
    return match


NAMES = dict(zip(KINDS, ("replay", "logtail")))


def watching(server):
    return server.db.get_user_by_id(server.users[0]["user"]["id"])["allow_watching"]


def row(game):
    """LET OTHERS WATCH comes onto the screen: the game asks the server, and this is what the row says then."""
    game.do("leave page"), game.do("watch")
    game.work()
    return game.do("watch")["watch"]


def test_the_watch_row_and_the_server_agree(server, game):
    assert row(game) == "ON" and watching(server)
    for on, says in ((False, "OFF"), (True, "ON")):
        assert game.do("press watch")["counts"]
        game.work()
        assert watching(server) == on and row(game) == says
    login = server.http.post("/v1/auth/login", json={"friend_code": server.code, "password": PASSWORD}).json()  # another PC
    headers = {"Authorization": f"Bearer {login['access_token']}"}
    assert server.http.patch("/v1/me/watching", headers=headers, json={"allow_watching": False}).status_code == 200
    assert row(game) == "OFF"


@pytest.mark.parametrize("arrived", [True, False])
def test_the_answer_to_a_watch_change_is_lost(server, game, arrived):
    assert row(game) == "ON"
    game.do("press watch")
    change = game.work(until="/v1/me/watching")
    if arrived:
        game.carry(change)
    game.hear(None)
    asked = game.next()
    assert asked["path"] == "/v1/me" and game.do("watch")["watch"] == "CHECKING"
    game.hear(game.carry(asked))
    game.work()
    assert watching(server) == (not arrived) and row(game) == ("OFF" if arrived else "ON")


def test_a_watch_change_under_a_session_that_has_ended(server, game):
    assert row(game) == "ON"
    game.do("press watch")
    change = game.work(until="/v1/me/watching")
    assert server.http.post("/v1/auth/logout", headers={"Authorization": f"Bearer {change['token']}"}).status_code == 200
    answer = game.carry(change)
    assert answer.status_code == 401
    game.hear(answer)
    game.work()
    assert watching(server) and row(game) == "SIGN IN"


@pytest.mark.parametrize("on", [True, False])
@pytest.mark.parametrize("kind", KINDS)
def test_this_test_looks_at_the_right_switch(server, kind, on, monkeypatch):
    """The review of 25 December 2026, seventh round, finding 18: a click that does nothing must not pass because the other switch is as expected."""
    if not on:
        server.turn(kind, True)
    server.turn(KINDS[1 - KINDS.index(kind)], on)
    monkeypatch.setattr(server, "press", lambda form: 303)
    with pytest.raises(AssertionError):
        server.turn(kind, on)


@pytest.mark.parametrize("changes", [1, 2, 3, 4, 7])
@pytest.mark.parametrize("kind", KINDS)
def test_an_upload_does_not_outlive_its_permission(server, game, kind, changes):
    """The review of 24 December 2026, sixth round, finding 1: off and on again on the website while an old answer is on its way."""
    begin(server, game, kind)
    play(game, kind)
    asked = game.work(until="/v1/me")  # right before the upload
    answer = game.carry(asked)
    assert answer.json()[kind]
    for i in range(changes):
        server.turn(kind, i % 2 == 1)
    game.hear(answer)
    game.work()
    assert server.stored() == ([], 0), "a match from before the player said no is stored"
    new = play(game, kind)
    game.work()
    assert server.stored() == (([], 0) if changes % 2 else ([(new, NAMES[kind])], 1)), "only a new match under a new permission"


@pytest.mark.parametrize("again", [False, True])
@pytest.mark.parametrize("kind", KINDS)
def test_a_change_between_the_question_and_the_upload(server, game, kind, again):
    begin(server, game, kind)
    first = play(game, kind)
    upload = game.work(until=f"/v1/uploads/{NAMES[kind]}")
    server.turn(kind, False)
    if again:
        server.turn(kind, True)
    assert game.carry(upload).status_code == 403 and server.stored() == ([], 0)
    game.hear(None)
    game.work()
    if not again:
        server.turn(kind, True)
    assert game.carry(upload).status_code == 403  # the same request, sent once more by something in between
    game.do("refresh"), game.work()
    second = play(game, kind)
    game.work()
    assert server.stored() == ([(second, NAMES[kind])], 1) and first != second


@pytest.mark.parametrize("kind", KINDS)
def test_the_same_upload_twice(server, game, kind):
    begin(server, game, kind)
    match = play(game, kind)
    upload = game.work(until=f"/v1/uploads/{NAMES[kind]}")
    answers = [game.carry(upload) for _ in range(3)]
    assert [a.status_code for a in answers] == [200] * 3 and len({a.json()["upload_id"] for a in answers}) == 1
    game.hear(answers[0])
    server.turn(kind, False)
    assert game.carry(upload).status_code == 403 and server.stored() == ([(match, NAMES[kind])], 1)


@pytest.mark.parametrize("kind", KINDS)
def test_signed_out_and_in_again(server, game, kind):
    """The match was played in a session that has ended. The setting has not changed, and nor has its id."""
    begin(server, game, kind)
    old = play(game, kind)
    upload = game.work(until=f"/v1/uploads/{NAMES[kind]}")
    game.do("log out")
    game.hear(None)
    game.work()
    log_in(game)
    assert game.carry(upload).status_code == 401 and server.stored() == ([], 0)
    new = play(game, kind)
    game.do("log out")  # before anything of it was sent
    game.work()
    log_in(game)
    assert server.stored() == ([], 0)
    last = play(game, kind)
    game.work()
    assert server.stored() == ([(last, NAMES[kind])], 1) and len({old, new, last}) == 3


@pytest.mark.parametrize("kind", KINDS)
def test_the_website_while_the_game_is_open(server, game, kind):
    """The next match goes by what the player has just chosen on the website. The game has to hear of an "on", too."""
    assert game.switches == ["OFF", "OFF"]
    pair_and_play(game, kind)
    assert server.stored() == ([], 0)
    kept = []
    for changes in ([True], [], [False], [], [True], [False, True], [False, True, False], [True]):
        for on in changes:
            server.turn(kind, on)
        match = pair_and_play(game, kind)
        if server.db.get_user_by_id(server.users[0]["user"]["id"])[kind]:
            kept.append((match, NAMES[kind]))
        assert server.stored() == (kept, len(kept))
    assert len(kept) == 5


@pytest.mark.parametrize("kind", KINDS)
def test_two_pcs(server, game, kind):
    """One turns it off and on again in its menu. The other one has played under the permission from before, and hears of it only later."""
    other = Game(server)
    try:
        log_in(other)
        begin(server, game, kind)
        other.do("refresh"), other.work()
        k = KINDS.index(kind)
        old = play(game, kind)
        answer = game.carry(game.work(until="/v1/me"))
        for says in ("OFF", "ON"):
            other.do("press", k=k), other.work()
            assert other.switches[k] == says
        game.hear(answer)
        game.work()
        assert server.stored() == ([], 0)
        theirs = play(other, kind)
        other.work()
        mine = play(game, kind)
        game.work()
        assert server.stored() == ([(theirs, NAMES[kind]), (mine, NAMES[kind])], 2) and old not in (theirs, mine)
    finally:
        other.close()


@pytest.mark.parametrize("kind", KINDS)
def test_an_answer_with_a_name_in_it_twice(server, game, kind):
    """The server says off, and something in between puts an "on" in front of it or behind it. That counts as nothing: not as a yes, and not as a no."""
    begin(server, game, kind)
    play(game, kind)
    answer = game.carry(game.work(until="/v1/me"))
    for extra in (f'"{kind}":1', f'"{kind}_id":"{"0" * 32}"', f'"friend_code":"{server.code}"'):
        for text in ("{" + extra + "," + answer.text[1:], answer.text[:-1] + "," + extra + "}"):
            assert len(json.loads(text)) == len(answer.json())
            game.do("answer", status=200, body=text)
            game.work()
            assert server.stored() == ([], 0) and game.switches[KINDS.index(kind)] == "ON"
            play(game, kind)
            game.work(until="/v1/me")
    game.do("press", k=KINDS.index(kind))
    game.hear(None)
    change = game.work(until="/v1/me/privacy")
    answer = game.carry(change)
    assert answer.status_code == 200 and not answer.json()[kind]
    game.do("answer", status=200, body="{" + f'"{kind}":1,' + answer.text[1:])
    server.turn(kind, True)  # if the game took that for a confirmation, it would never tell the server again
    game.do("restart"), game.work()
    assert not server.db.get_user_by_id(server.users[0]["user"]["id"])[kind] and game.switches[KINDS.index(kind)] == "OFF"


@pytest.mark.parametrize("kind", KINDS)
def test_a_server_that_knows_no_ids(server, game, kind):
    """A new game with an older server: it says that uploads are on, and the game sends nothing, because nobody could tell an old match from a new one."""
    server.turn(kind, True)
    game.old = True
    game.do("refresh"), game.work()
    assert game.switches == ["OFF", "OFF"]
    play(game, kind)
    game.work()
    assert not game.do("press", k=KINDS.index(kind))["counts"]
    game.work()
    assert server.stored() == ([], 0) and server.db.get_user_by_id(server.users[0]["user"]["id"])[kind]


@pytest.mark.parametrize("kind", KINDS)
def test_a_deleted_account_and_a_new_one(server, game, kind):
    begin(server, game, kind)
    play(game, kind)
    upload = game.work(until=f"/v1/uploads/{NAMES[kind]}")
    server.db.delete_user(server.users[0]["user"]["id"])
    assert game.carry(upload).status_code == 401 and server.stored() == ([], 0)
    again = server.http.post("/v1/auth/register", json={"tag": "ALPHA", "password": PASSWORD}).json()
    upload["token"] = again["access_token"]  # whoever had that one
    assert game.carry(upload).status_code == 403 and server.stored() == ([], 0)


@pytest.mark.parametrize("kind", KINDS)
def test_a_backup_is_put_back_while_an_upload_waits(server, game, kind):
    from sloppi_server.prepare_backup import main
    begin(server, game, kind)
    server.turn(kind, False)
    question = server.question(kind)
    assert server.press(question) == 303
    game.do("refresh"), game.work()
    play(game, kind)
    upload = game.work(until=f"/v1/uploads/{NAMES[kind]}")
    copy, live = server.folder / "restored.db", server.cfg.db_path
    with closing(sqlite3.connect(copy)) as out:
        server.db.conn.backup(out)
    server.turn(kind, False)
    server.close()
    assert main([str(copy), "--replaced", str(live)]) == 0
    for f in live.parent.glob(live.name + "*"):
        f.unlink()
    shutil.move(copy, live)
    server.start()
    assert game.carry(upload).status_code == 401  # nobody is signed in any more
    game.hear(None)
    game.work()
    log_in(game)
    server.sign_in()
    assert game.switches == ["OFF", "OFF"] and server.stored() == ([], 0)
    form = question | {"csrf_token": server.token(server.web.get("/account"))}
    assert server.press(form) == 409 and not server.db.get_user_by_id(server.users[0]["user"]["id"])[kind]
    begin(server, game, kind)
    new = play(game, kind)
    game.work()
    assert server.stored() == ([(new, NAMES[kind])], 1)


@pytest.mark.parametrize("seed", range(int(os.environ.get("SLOPPI_TEST_SEEDS", "12"))))
def test_any_order(server, game, seed):
    """Random play, judged only by what the player did and what the server keeps: a match may be there only if the setting was on at the server when its
    battle began, and never off since until it was stored. This is looked at after every single request, up to the last one."""
    rng, uid = random.Random(seed), server.users[0]["user"]["id"]
    clock, since, began, held, old, questions, playing, had = 0, dict.fromkeys(KINDS), {}, None, [], [], None, set()

    def look():
        nonlocal clock
        clock += 1
        now = server.db.get_user_by_id(uid)
        for k in KINDS:
            since[k] = (since[k] or clock) if now[k] else None
        rows, files = server.stored()
        assert len(rows) == files == len(set(rows))
        for match, name in set(rows) - had:
            had.add((match, name))
            k = KINDS[name != "replay"]
            assert since[k] is not None and since[k] <= began[match], f"{name} of a match from before the permission"

    server.look = look
    for step in range(90):
        what = rng.random()
        kind = rng.choice(KINDS)
        if what < .30:  # the game's next request reaches the server, or an answer reaches the game
            if held is None:
                call = game.next()
                held = call and [call, None]
            elif held[1] is None:
                old.append(held[0])
                if rng.random() < .15:  # the game gives up, and the request can still come later
                    game.hear(None)
                    held = None
                else:
                    held[1] = game.carry(held[0])
            else:
                game.hear(held[1] if rng.random() < .9 else None)
                held = None
        elif what < .36 and old:  # something in between sends a request once more
            game.carry(rng.choice(old))
        elif what < .52:
            if playing:
                game.do("finish", match=playing, desync=rng.random() < .7)
                playing = None
            else:
                playing = server.match()
                if rng.random() < .5:
                    game.do("pair", match=playing)
                began[playing] = clock
                game.do("play", match=playing)
        elif what < .62:
            server.press({kind: "off", "csrf_token": server.token(server.web.get("/account"))})
        elif what < .68:
            questions.append(server.question(kind))
        elif what < .80 and questions:
            server.press(rng.choice(questions))
        elif what < .90:
            game.do("press", k=KINDS.index(kind))
        elif what < .93:
            game.do("log out" if rng.random() < .5 else "refresh")
        elif what < .96:
            game.do("log in", code=server.code, password=PASSWORD)
    if held:
        game.hear(None)
    game.work()
    if not game.do("restart")["signed_in"]:
        log_in(game)
    game.work()  # now it has told the server every "off" that was not confirmed
    begin(server, game, *KINDS)  # and a new match is always stored
    new = server.match()
    began[new] = clock
    play(game, "both", new)
    game.work()
    assert [r for r in server.stored()[0] if r[0] == new] == [(new, "replay"), (new, "logtail")]


@pytest.mark.parametrize("kind", KINDS)
def test_this_test_looks_at_the_end_too(server, game, kind, monkeypatch):
    """The same finding: an upload that nobody allowed is there after the random part, when the game has only to finish its work."""
    work = Game.work

    def and_one_more(self, until=None):
        monkeypatch.setattr(Game, "work", work)
        server.press({kind: "off", "csrf_token": server.token(server.web.get("/account"))})
        match = server.db.conn.execute("SELECT id FROM matches ORDER BY created_at LIMIT 1").fetchone()[0]
        file = server.cfg.upload_dir / NAMES[kind] / "stray.bin"
        file.parent.mkdir(parents=True, exist_ok=True), file.write_bytes(b"x")
        server.db.conn.execute("INSERT INTO uploads (id, match_id, user_id, kind, storage_key, size_bytes, sha256, created_at) VALUES ('stray', ?, ?, ?, ?, 1, '', 0)",
                               (match, server.users[0]["user"]["id"], NAMES[kind], f"{NAMES[kind]}/stray.bin"))
        server.db.conn.commit()
        return work(self, until)

    monkeypatch.setattr(Game, "work", and_one_more)
    with pytest.raises(AssertionError, match="from before the permission"):
        test_any_order(server, game, 1)
