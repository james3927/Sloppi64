"""A backup of the database is prepared before the server uses it again: nothing from before it, or from after it, fits any more.

The review of 24 December 2026, sixth round, finding 4, and the one of 25 December, seventh round, findings 12 and 13. Everything here is a made-up
database in a folder of its own."""
import shutil
import sqlite3
import subprocess
import sys
import time
from contextlib import closing
from pathlib import Path

import pytest
from fastapi.testclient import TestClient

from sloppi_server.app import create_app
from sloppi_server.db import Database
from sloppi_server.prepare_backup import main
from test_sloppi_server import make_settings, register_user
from test_web import PASSWORD, csrf, register

KINDS = ("opt_in_replays", "opt_in_debug")


def auth(token):
    return {"Authorization": f"Bearer {token}"}


def turn(client, token, kind, on, seen=None):
    seen = seen or client.get("/v1/me", headers=auth(token)).json()[kind + "_id"]
    return client.patch("/v1/me/privacy", headers=auth(token), json={kind: on, kind + "_id": seen})


class World:
    """A server with two players, and a backup from when both had uploads on. Since then ALPHA has turned them off and signed out, and BRAVO is deleted."""

    def __init__(self, folder):
        self.folder, self.cfg = folder, make_settings(folder)
        self.live, self.backup = self.cfg.db_path, folder / "backup.db"
        with self.server() as client:
            self.codes, self.tokens = zip(*(register_user(client, tag) for tag in ("ALPHA", "BRAVO")))
            self.late = [client.get("/v1/me", headers=auth(t)).json() for t in self.tokens]  # what an "on" that is still on its way names
            self.me = [turn(client, t, KINDS[0], True).json() for t in self.tokens]
            db = client.app.state.db
            db.conn.execute("INSERT INTO startgg_links VALUES (?, 1, 'alpha', x'00')", (self.me[0]["id"],))
            db.start_pairing()
            db.conn.commit()
            with closing(sqlite3.connect(self.backup)) as out:
                db.conn.backup(out)
            assert turn(client, self.tokens[0], KINDS[0], False).status_code == 200
            assert client.post("/v1/auth/logout", headers=auth(self.tokens[0])).status_code == 200
            assert client.delete("/v1/account", headers=auth(self.tokens[1])).status_code == 200
            db.conn.execute("DELETE FROM startgg_links")
            db.conn.commit()

    def server(self):
        app = create_app(self.cfg, start_udp=False)

        class Client(TestClient):
            def __exit__(self, *args):
                super().__exit__(*args)
                app.state.db.close()

        return Client(app)

    def restore(self, *args):
        """The steps of README.md, with this command in the middle."""
        copy, away = self.folder / "restored.db", self.folder / f"replaced{len(list(self.folder.glob('replaced*')))}"
        shutil.copyfile(self.backup, copy)
        assert main([str(copy), *(args or ("--replaced", str(self.live)))]) == 0
        away.mkdir()
        for f in list(self.live.parent.glob(self.live.name + "*")):
            f.rename(away / f.name)
        copy.rename(self.live)
        assert not list(self.folder.glob("restored.db*"))  # everything was in the one file
        return away / self.live.name


@pytest.fixture
def world(tmp_path):
    return World(tmp_path)


def nothing_from_before_counts(world, client, ids):
    db = client.app.state.db
    alpha, bravo = (m["id"] for m in world.me)
    assert all(db.resolve_token(t) is None for t in world.tokens) and db.get_user_by_id(bravo) is None
    assert client.post("/v1/auth/login", json={"friend_code": world.codes[1], "password": "supersecret1"}).status_code == 401
    me = db.get_user_by_id(alpha)
    assert not me[KINDS[0]] and not me[KINDS[1]]
    for seen in ids:
        assert not db.update_privacy(alpha, True, True, seen, seen) and not db.update_privacy(bravo, True, True, seen, seen)
        for permission_on in (False, True):  # an upload that was on its way
            token = db.issue_token(alpha, 60)
            if permission_on:
                assert db.update_privacy(alpha, True, None, db.get_user_by_id(alpha)[KINDS[0] + "_id"])
            answer = client.post("/v1/uploads/replay", headers=auth(token) | {"X-Sloppi-Permission": seen}, files={"file": ("f", b"x")})
            assert answer.status_code == 403
            db.update_privacy(alpha, False, None)
    assert not db.conn.execute("SELECT 1 FROM startgg_links UNION SELECT 1 FROM device_pairings").fetchone()


def ids_of(world, client):
    return [m[k + "_id"] for m in (*world.late, *world.me) for k in KINDS] + [
        v for row in client.app.state.db.conn.execute("SELECT opt_in_replays_id, opt_in_debug_id FROM users") for v in tuple(row)]


@pytest.mark.parametrize("clock", ["goes on", "goes back", "stands still"])
def test_the_same_backup_again_and_again(world, monkeypatch, clock):
    start, step = time.time(), {"goes on": 10, "goes back": -86400, "stands still": 0}[clock]
    ids = []
    with world.server() as client:
        ids += ids_of(world, client)
    for n in range(1, 4):
        monkeypatch.setattr(time, "time", lambda: start + n * step)
        world.restore()
        monkeypatch.undo()
        with world.server() as client:
            nothing_from_before_counts(world, client, ids)
            now = ids_of(world, client)
            assert len(set(now) - set(ids)) >= 4  # new ones, every time
            ids = list({*ids, *now})
            token = client.post("/v1/auth/login", json={"friend_code": world.codes[0], "password": "supersecret1"}).json()["access_token"]
            me = client.get("/v1/me", headers=auth(token)).json()
            assert not me[KINDS[0]] and turn(client, token, KINDS[0], True).json()[KINDS[0]] == 1  # the player can turn them on again
            ids += [v for k, v in client.get("/v1/me", headers=auth(token)).json().items() if k.endswith("_id")]
            assert turn(client, token, KINDS[0], False).status_code == 200


def test_a_page_from_before_the_backup(world):
    with world.server() as client:
        register(client, "Charly")
        page = client.get("/account/uploads/replays")
        button = page.text.split('value="on-', 1)[1].split('"', 1)[0]
        cookies = dict(client.cookies)
        with closing(sqlite3.connect(world.backup)) as out:
            client.app.state.db.conn.backup(out)
    world.restore()
    with world.server() as client:
        client.cookies.update(cookies)
        form = {"opt_in_replays": "on-" + button, "csrf_token": csrf(page)}
        assert client.post("/account/privacy", data=form).status_code == 403  # nobody is signed in, and the form is from another start of the server
        client.cookies.clear()
        code = client.app.state.db.conn.execute("SELECT friend_code FROM users WHERE tag = 'CHARLY'").fetchone()[0]
        login = client.get("/login")
        assert client.post("/login", data={"friend_code": code, "password": PASSWORD, "csrf_token": csrf(login)}).status_code == 200
        answer = client.post("/account/privacy", data=form | {"csrf_token": csrf(client.get("/account"))})
        assert answer.status_code == 409 and "Replay uploads are <strong>off" in answer.text


def test_the_replaced_database_is_only_read(world):
    before = world.live.read_bytes()
    away = world.restore()
    assert away.read_bytes() == before
    with closing(sqlite3.connect(away)) as db:
        assert db.execute("SELECT COUNT(*) FROM users WHERE deleted_at IS NOT NULL").fetchone()[0] == 1


def test_a_server_that_was_killed(world):
    """The newest changes of the replaced database are only in its second file. The deletion must not be missed."""
    crash = world.folder / "crash"
    crash.mkdir()
    db = Database(world.live)
    db.conn.execute("PRAGMA wal_autocheckpoint = 0")
    new = db.create_user("DELTA", "made-up-word-1")
    with closing(sqlite3.connect(world.backup)) as out:
        db.conn.backup(out)
    db.delete_user(new["id"])
    for end in ("", "-wal"):
        shutil.copyfile(f"{world.live}{end}", crash / f"{world.live.name}{end}")
    db.close()
    world.live = crash / world.live.name
    assert (crash / f"{world.live.name}-wal").stat().st_size > 0
    world.restore()
    with closing(Database(world.live)) as db:
        assert db.get_user_by_id(new["id"]) is None and db.get_user_by_id(world.me[0]["id"])


@pytest.mark.parametrize("args", [(), ("--without-replaced",)])
@pytest.mark.parametrize("since", [None, 1, 2])
def test_start_gg_links_from_before(world, since, args):
    """Unlinked since the backup, and perhaps linked again: the same start.gg account (1) with new credentials, or another one. The old link must not
    come back, and nobody can say which one is right. So none is left."""
    with closing(Database(world.live)) as db:
        if since:
            db.conn.execute("INSERT INTO startgg_links VALUES (?, ?, 'alpha', x'01')", (world.me[0]["id"], since))
            db.conn.commit()
    world.restore(*args)
    with closing(Database(world.live)) as db:
        assert not db.conn.execute("SELECT * FROM startgg_links").fetchall()


def test_what_it_says(world, capsys):
    world.restore()
    assert "(2 had them on), 1 sign-ins ended, 1 start.gg links removed, 1 accounts deleted again." in capsys.readouterr().out
    world.restore("--without-replaced")
    assert "(2 had them on), 2 sign-ins ended, 1 start.gg links removed, 0 accounts deleted again." in capsys.readouterr().out


def watching(world, allow=None):
    """ALPHA's switch in the live database; `allow` sets it first, the way the player does."""
    with world.server() as client:
        token = client.post("/v1/auth/login", json={"friend_code": world.codes[0], "password": "supersecret1"}).json()["access_token"]
        if allow is not None:
            assert client.patch("/v1/me/watching", headers=auth(token), json={"allow_watching": allow}).status_code == 200
        return client.get("/v1/me", headers=auth(token)).json()["allow_watching"]


def test_watching_stays_off_for_who_has_turned_it_off_since(world, capsys):
    watching(world, False)
    world.restore()
    assert "Watching stays off for 1 accounts that had it off." in capsys.readouterr().out
    assert watching(world) is False
    world.restore()  # the same backup once more
    assert watching(world) is False


def test_without_the_replaced_database_watching_is_as_in_the_backup(world, capsys):
    watching(world, False)
    world.restore("--without-replaced")
    assert "that switch is as it was then" in capsys.readouterr().out
    assert watching(world) is True


def test_a_replaced_database_from_before_the_switch(world, capsys):
    with closing(sqlite3.connect(world.live)) as raw:
        raw.execute("ALTER TABLE users DROP COLUMN allow_watching")
        raw.commit()
    world.restore()
    assert "Watching stays off for 0 accounts" in capsys.readouterr().out
    assert watching(world) is True


def test_what_is_kept_of_a_deleted_account(world):
    """In the list of deleted accounts: the random id, and nothing else."""
    with closing(Database(world.live)) as db:
        assert [dict(r) for r in db.conn.execute("SELECT * FROM deleted_users")] == [{"id": world.me[1]["id"]}]


@pytest.mark.parametrize("older", [False, True])
@pytest.mark.parametrize("order", ["early late", "late early late", "early early late late"])
def test_a_deleted_account_and_many_backups(world, order, older):
    """The early backup is from before CHARLY had an account, and the late one from before it was deleted. Whatever is put back in which order, the
    account stays deleted, also if the first database that is replaced is from a server that kept no list. DELTA was never deleted."""
    backups = {name: world.folder / f"{name}.db" for name in ("early", "late")}

    def back_up(client, name):
        with closing(sqlite3.connect(backups[name])) as out:
            client.app.state.db.conn.backup(out)

    with world.server() as client:
        back_up(client, "early")
        (code, token), (_, other) = register_user(client, "CHARLY"), register_user(client, "DELTA")
        charly, delta = (client.get("/v1/me", headers=auth(t)).json()["id"] for t in (token, other))
        back_up(client, "late")
        assert client.delete("/v1/account", headers=auth(token)).status_code == 200
    if older:
        for database in (world.live, *backups.values()):
            with closing(sqlite3.connect(database)) as raw:
                raw.execute("DROP TABLE IF EXISTS deleted_users")
                raw.commit()
    for name in order.split():
        world.backup = backups[name]
        world.restore()
        with world.server() as client:
            db = client.app.state.db
            assert db.get_user_by_id(charly) is None, f"a deleted account is back after: {order}"
            assert client.post("/v1/auth/login", json={"friend_code": code, "password": "supersecret1"}).status_code == 401
            assert (db.get_user_by_id(delta) is not None) == (name == "late")


def test_a_deletion_that_is_undone_on_purpose(world):
    """With --without-replaced the account is back, and a later restore doesn't delete it."""
    world.restore("--without-replaced")
    for _ in range(2):
        with closing(Database(world.live)) as db:
            assert db.get_user_by_id(world.me[1]["id"])
        world.restore()


def test_it_stops_in_the_middle(world, monkeypatch):
    """Killed before the last step: the copy is as the backup was. The next try does all of it."""
    copy = world.folder / "restored.db"
    shutil.copyfile(world.backup, copy)
    program = ("import os, sys\nfrom sloppi_server import db, prepare_backup\n"
               "db.Database.remove_user = lambda self, uid: (self.conn.execute('UPDATE users SET opt_in_replays = 0'), os._exit(7))\n"
               "prepare_backup.main(sys.argv[1:])\n")
    done = subprocess.run([sys.executable, "-c", program, str(copy), "--replaced", str(world.live)], cwd=Path(__file__).resolve().parents[1], timeout=60)
    assert done.returncode == 7
    with closing(Database(copy)) as db:
        assert db.get_user_by_id(world.me[0]["id"])[KINDS[0]] and db.get_user_by_id(world.me[1]["id"]) and db.resolve_token(world.tokens[0])
    gone = []
    for _ in range(2):  # and once more does no harm
        assert main([str(copy), "--replaced", str(world.live)]) == 0
        with closing(Database(copy)) as db:
            gone.append(tuple(db.conn.execute("SELECT friend_code, deleted_at FROM users WHERE id = ?", (world.me[1]["id"],)).fetchone()))
            assert not db.get_user_by_id(world.me[0]["id"])[KINDS[0]] and not db.get_user_by_id(world.me[1]["id"]) and not db.resolve_token(world.tokens[0])
    assert gone[0] == gone[1]


def test_what_it_does_not_do(world, capsys):
    copy = world.folder / "restored.db"
    broken, text, other = (world.folder / f"{name}.db" for name in ("broken", "text", "other"))
    broken.write_bytes(world.live.read_bytes()[:40960])
    text.write_text("not a database, but long enough to look at" * 50)
    with closing(sqlite3.connect(other)) as db:
        db.execute("CREATE TABLE something (x)")
    missing = world.folder / "missing.db"
    shutil.copyfile(world.backup, copy)
    with closing(Database(copy)) as db:
        before = db.get_user_by_id(world.me[0]["id"])
        assert main([str(copy), "--without-replaced"]) == 1 and "in use" in capsys.readouterr().err  # somebody has it open
    shutil.copyfile(world.backup, copy)
    for args in ([copy], [copy, "--replaced", world.live, "--without-replaced"], [copy, "--replaced", copy], [missing, "--without-replaced"], [text, "--without-replaced"],
                 [broken, "--without-replaced"], [other, "--without-replaced"], [copy, "--replaced", missing], [copy, "--replaced", text], [copy, "--replaced", other]):
        assert main([str(a) for a in args]) == 1 and "The copy is NOT ready." in capsys.readouterr().err, args
        assert not missing.exists()
    with closing(Database(copy)) as db:
        assert db.get_user_by_id(world.me[0]["id"]) == before
    assert main([str(copy), "--without-replaced"]) == 0  # said on purpose: BRAVO is back, and signed out
    with closing(Database(copy)) as db:
        assert db.get_user_by_id(world.me[1]["id"]) and not db.get_user_by_id(world.me[1]["id"])[KINDS[0]] and not db.resolve_token(world.tokens[1])


def test_a_backup_of_an_older_server(world, tmp_path):
    """One from before the ids, and before start.gg."""
    old = tmp_path / "beta4.db"
    shutil.copyfile(world.backup, old)
    with closing(sqlite3.connect(old)) as raw:
        for name in KINDS:
            raw.execute(f"DROP TRIGGER {name}_changes")
            raw.execute(f"DROP TRIGGER {name}_begins")
            raw.execute(f"ALTER TABLE users DROP COLUMN {name}_id")
        raw.execute("DROP TABLE startgg_links")
        raw.commit()
    world.backup = old
    world.restore()
    with world.server() as client:
        nothing_from_before_counts(world, client, ["", "0"])


def test_the_steps_in_the_readme(world):
    """As they are written there, but in a folder instead of a container."""
    if sys.platform == "win32":
        pytest.skip("they are for a shell on Linux")
    readme = (Path(__file__).resolve().parents[1] / "README.md").read_text(encoding="utf-8")
    steps = readme.split("sh -c '\n", 1)[1].split("' &&", 1)[0]
    data, root = world.folder, Path(__file__).resolve().parents[1]
    (data / "backups").mkdir()
    shutil.copyfile(world.backup, data / "backups/NAME.db")
    with closing(Database(world.live)) as db:  # an earlier try was killed, and left a copy with changes in its second file
        db.create_user("OTHER", "made-up-word-1")
        for end in ("", "-wal"):
            shutil.copyfile(f"{world.live}{end}", data / f"restored.db{end}")
    assert "/var/lib/sloppi" in steps and "cd /app" in steps
    steps = steps.replace("/var/lib/sloppi", str(data)).replace("cd /app", f"cd {root}").replace("python -m", f"{sys.executable} -m")
    first = subprocess.run(["sh", "-c", steps], capture_output=True, text=True)
    assert first.returncode == 0, first.stderr
    with world.server() as client:
        nothing_from_before_counts(world, client, [world.me[0][KINDS[0] + "_id"]])
    kept = {f.name: f.read_bytes() for f in (data / "replaced").iterdir()}
    again = subprocess.run(["sh", "-c", steps], capture_output=True, text=True)  # by mistake: it stops, and nothing is lost
    assert again.returncode != 0 and kept == {f.name: f.read_bytes() for f in (data / "replaced").iterdir()} and world.live.exists()
