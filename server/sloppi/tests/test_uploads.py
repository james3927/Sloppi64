"""An upload is stored only under the permission that its match was played under: the player said yes before the match, and has not said no since.

The review of 24 December 2026, sixth round, finding 1: that uploads are on now says nothing about an older match."""
import asyncio
import secrets
import threading
from contextlib import closing
from dataclasses import replace
from pathlib import Path

import pytest
from fastapi.testclient import TestClient

from sloppi_server import telemetry
from sloppi_server.app import create_app
from sloppi_server.db import Database
from test_sloppi_server import make_settings, register_user

KINDS = ("replay", "logtail", "debug")
CONSENT = {"replay": "opt_in_replays", "logtail": "opt_in_debug", "debug": "opt_in_debug"}


class Player:
    def __init__(self, server, code, token):
        self.server, self.code, self.token = server, code, token
        self.uid = server.db.resolve_token(token)["id"]

    def me(self):
        return self.server.db.get_user_by_id(self.uid)

    def turn(self, kind, on):
        """The player decides, having seen what the server has. The answer is the id since then: with "on", the permission."""
        name = CONSENT[kind]
        choice = {name: on}
        assert self.server.db.update_privacy(self.uid, choice.get("opt_in_replays"), choice.get("opt_in_debug"),
                                             self.me()["opt_in_replays_id"], self.me()["opt_in_debug_id"])
        return self.me()[name + "_id"]

    def upload(self, kind, permission, data=b"made up", match=None, token=None, http=None):
        headers = [("Authorization", f"Bearer {token or self.token}")]
        headers += [("X-Sloppi-Permission", p) for p in ([permission] if isinstance(permission, str) else permission or [])]
        return (http or self.server.http).post(f"/v1/uploads/{kind}", headers=headers, data={"match_id": match or self.server.match}, files={"file": ("f", data)})


class Server:
    def __init__(self, tmp_path):
        self.cfg = replace(make_settings(tmp_path), max_logtail_bytes=1024 * 1024, daily_upload_quota_bytes=10 ** 9)
        self.app = create_app(self.cfg, start_udp=False)
        self.db = self.app.state.db
        self.http = TestClient(self.app)
        self.http.__enter__()
        self.a, self.b = (Player(self, *register_user(self.http, tag)) for tag in ("ALPHA", "BRAVO"))
        self.match = self.db.create_match("ranked", self.a.uid, self.b.uid, 7, 6)

    def rows(self):
        return [dict(r) for r in self.db.conn.execute("SELECT * FROM uploads ORDER BY created_at").fetchall()]

    def files(self):
        return sorted(p.relative_to(self.cfg.upload_dir).as_posix() for p in self.cfg.upload_dir.rglob("*") if p.is_file())

    def whole(self, count):
        """So many uploads, each with a file of its own, and no other file."""
        assert len(self.rows()) == count and self.files() == sorted(r["storage_key"] for r in self.rows())
        assert len({r["storage_key"] for r in self.rows()}) == count


@pytest.fixture
def server(tmp_path):
    server = Server(tmp_path)
    yield server
    server.http.__exit__(None, None, None)
    server.db.close()


@pytest.mark.parametrize("changes", [1, 2, 3, 6])
@pytest.mark.parametrize("kind", KINDS)
def test_an_old_match_under_a_later_yes(server, kind, changes):
    old = server.a.turn(kind, True)
    for i in range(changes):  # off; off and on; ...
        now = server.a.turn(kind, i % 2 == 1)
    assert server.a.upload(kind, old).status_code == 403
    server.whole(0)
    assert server.a.upload(kind, now).status_code == (403 if changes % 2 else 200)  # a new match under the permission that counts
    server.whole(1 - changes % 2)


@pytest.mark.parametrize("kind", KINDS)
def test_no_permission_at_all(server, kind):
    """Older games name none, and that uploads are on does not help them. Nor does anything that only looks like one."""
    good = server.a.turn(kind, True)
    other = server.a.turn("logtail" if kind == "replay" else "replay", True)
    theirs = server.b.turn(kind, True)
    for bad in (None, "", "1", "-1", "0" * 32, good[:-1], good + "0", good.upper() if good.upper() != good else "x", "9" * 5000, other, theirs, [good, good],
                [good, "x"], ["x", good], f"{good},{good}", f"{good}, {other}", f'"{good}"', "opt_in_replays", "on", "None", "null"):
        assert server.a.upload(kind, bad).status_code == 403, bad
    server.whole(0)
    assert server.a.upload(kind, good).status_code == 200


@pytest.mark.parametrize("kind", KINDS)
def test_whose_permission_it_is(server, kind):
    """Another account's, another setting's, one of a deleted account, or one of a session that has ended."""
    permission = server.a.turn(kind, True)
    assert server.b.upload(kind, permission).status_code == 403
    server.b.turn(kind, True)
    assert server.b.upload(kind, permission).status_code == 403
    second_pc = server.db.issue_token(server.a.uid, 60)
    assert server.a.upload(kind, permission, token=second_pc, data=b"two PCs").status_code == 200
    server.db.revoke_token(server.a.token)
    assert server.a.upload(kind, permission).status_code == 401
    assert server.a.upload(kind, permission, token=second_pc, data=b"goes on").status_code == 200
    server.whole(2)
    server.db.delete_user(server.a.uid)
    assert server.a.upload(kind, permission, token=second_pc, data=b"deleted").status_code == 401
    again = Player(server, *register_user(server.http, "ALPHA"))
    again.turn(kind, True)
    assert again.upload(kind, permission).status_code == 403
    server.whole(2)


def slowly(server, player, kind, permission, meanwhile, data=b"x" * 70000):
    """The body comes in three parts, and `meanwhile` happens before the last one. Gives the status, and how many parts the server asked for."""
    edge = secrets.token_hex(8)
    body = (f'--{edge}\r\nContent-Disposition: form-data; name="match_id"\r\n\r\n{server.match}\r\n--{edge}\r\n'
            f'Content-Disposition: form-data; name="file"; filename="f"\r\n\r\n').encode() + data + f"\r\n--{edge}--\r\n".encode()
    parts, asked, said = [body[:50], body[50:-20], body[-20:]], [], []

    async def receive():
        asked.append(1)
        if len(asked) == 3:
            meanwhile()
        return {"type": "http.request", "body": parts[len(asked) - 1], "more_body": len(asked) < 3}

    async def send(message):
        said.append(message)

    headers = {"authorization": f"Bearer {player.token}", "x-sloppi-permission": permission, "content-type": f"multipart/form-data; boundary={edge}",
               "content-length": str(len(body))}
    asyncio.run(server.app({"type": "http", "asgi": {"version": "3.0"}, "http_version": "1.1", "method": "POST", "scheme": "http", "path": f"/v1/uploads/{kind}",
                            "raw_path": f"/v1/uploads/{kind}".encode(), "query_string": b"", "root_path": "", "server": ("127.0.0.1", 80),
                            "client": ("127.0.0.1", 1), "headers": [(k.encode(), v.encode()) for k, v in headers.items()]}, receive, send))
    return said[0]["status"], len(asked)


@pytest.mark.parametrize("kind", KINDS)
def test_a_change_while_the_file_arrives(server, kind):
    a = server.a
    assert slowly(server, a, kind, a.turn(kind, True), lambda: None) == (200, 3)
    server.whole(1)
    for change in (lambda: a.turn(kind, False), lambda: (a.turn(kind, False), a.turn(kind, True)), lambda: server.db.revoke_token(a.token),
                   lambda: server.db.delete_user(a.uid)):
        assert slowly(server, a, kind, a.turn(kind, True), change) == (403, 3)
        server.whole(1)
        if a.token == server.a.token and server.db.resolve_token(a.token) is None and a.me():
            a.token = server.db.issue_token(a.uid, 60)


@pytest.mark.parametrize("kind", KINDS)
def test_refused_before_the_file_is_read(server, kind):
    old = server.a.turn(kind, True)
    server.a.turn(kind, False), server.a.turn(kind, True)
    assert slowly(server, server.a, kind, old, lambda: None) == (403, 0)


@pytest.mark.parametrize("again", [False, True])
@pytest.mark.parametrize("kind", KINDS)
def test_a_change_right_before_the_row_is_stored(server, monkeypatch, kind, again):
    permission, record = server.a.turn(kind, True), server.db.record_upload

    def change_then_record(*args):
        server.a.turn(kind, False)
        if again:
            server.a.turn(kind, True)
        return record(*args)

    monkeypatch.setattr(server.db, "record_upload", change_then_record)
    assert server.a.upload(kind, permission).status_code == 403
    server.whole(0)


@pytest.mark.parametrize("kind", KINDS)
def test_the_same_upload_twice(server, kind):
    """A request that something in between sends again, also at the same time."""
    permission, answers = server.a.turn(kind, True), []
    clients = [TestClient(server.app) for _ in range(6)]
    threads = [threading.Thread(target=lambda c=c: answers.append(server.a.upload(kind, permission, http=c))) for c in clients]
    for t in threads:
        t.start()
    for t in threads:
        t.join()
    assert [r.status_code for r in answers] == [200] * 6 and len({r.json()["upload_id"] for r in answers}) == 1
    server.whole(1)
    server.a.turn(kind, False)
    assert server.a.upload(kind, permission).status_code == 403  # a copy that comes after the player said no. What was stored before stays
    server.whole(1)
    now = server.a.turn(kind, True)
    assert server.a.upload(kind, now, data=b"another match").status_code == 200 and server.b.upload(kind, server.b.turn(kind, True)).status_code == 200
    server.whole(3)


@pytest.mark.parametrize("kind", KINDS)
def test_many_uploads_and_changes_at_once(server, kind):
    """Whatever the threads do: every stored upload names a permission that was on at that moment, and every file has its row."""
    wrong, stop = [], threading.Event()
    record, lock = server.db.record_upload, threading.Lock()

    def check(*args):
        with server.db.conn:  # nobody else can write now
            stored = record(*args)
            me = server.a.me()
            if stored and not (me[CONSENT[kind]] and me[CONSENT[kind] + "_id"] == args[3]):
                wrong.append(args)
        return stored

    server.db.record_upload = check

    def play(n):
        client = TestClient(server.app)
        for i in range(12):
            permission = server.a.me()[CONSENT[kind] + "_id"]
            server.a.upload(kind, permission, data=f"{n} {i}".encode(), http=client)

    def decide():
        while not stop.is_set():
            with lock:
                server.a.turn(kind, False), server.a.turn(kind, True)

    players, decider = [threading.Thread(target=play, args=(n,)) for n in range(4)], threading.Thread(target=decide)
    for t in (decider, *players):
        t.start()
    for t in players:
        t.join()
    stop.set()
    decider.join()
    assert not wrong
    server.whole(len(server.rows()))


@pytest.mark.parametrize("kind", KINDS)
def test_storing_fails(server, monkeypatch, kind):
    """A full disk, a file that can't get its name, or a database that can't be written. An earlier upload with the same contents stays as it is."""
    permission, quiet = server.a.turn(kind, True), TestClient(server.app, raise_server_exceptions=False)
    assert server.b.upload(kind, server.b.turn(kind, True)).status_code == 200
    kept = server.files()

    def half(self, data):
        with open(self, "wb") as f:
            f.write(data[:3])
        raise OSError("disk full")

    def no(*args):
        raise OSError("no")

    for target, name, fault in ((Path, "write_bytes", half), (Path, "replace", no), (server.db, "record_upload", no)):
        with monkeypatch.context() as patch:
            patch.setattr(target, name, fault)
            assert server.a.upload(kind, permission, http=quiet).status_code == 500
        assert server.files() == kept
        server.whole(1)
    assert server.a.upload(kind, permission).status_code == 200
    server.whole(2)


def test_what_a_crash_leaves_behind(server, monkeypatch):
    """The server stops between two steps of storing. At the next start an upload with a row gets its name, and one without is gone."""
    permission = server.a.turn("replay", True)

    class Stopped(BaseException):
        pass

    def stop(*args):
        raise Stopped

    monkeypatch.setattr(Path, "unlink", lambda self, missing_ok=False: None)  # nothing tidies up after a crash
    for name, target in (("record_upload", server.db), ("replace", Path)):
        with monkeypatch.context() as patch:
            patch.setattr(target, name, stop)
            with pytest.raises(Stopped):
                telemetry.store_upload(server.db, server.cfg, server.a.uid, server.a.token, permission, server.match, "replay", name.encode())
    monkeypatch.undo()
    assert len(server.files()) == 2 and all(f.endswith(".part") for f in server.files()) and len(server.rows()) == 1
    for _ in range(2):
        telemetry.finish_uploads(server.db.conn, server.cfg)
        server.whole(1)
    assert (server.cfg.upload_dir / server.files()[0]).read_bytes() == b"replace"


def test_the_start_finishes_what_a_crash_left(server):
    permission = server.a.turn("replay", True)
    upload = telemetry.store_upload(server.db, server.cfg, server.a.uid, server.a.token, permission, server.match, "replay", b"KREC")["upload_id"]
    whole = server.cfg.upload_dir / f"replay/{upload}.bin"
    whole.rename(whole.with_suffix(".part"))
    whole.with_name("00000000-0000-4000-8000-000000000000.part").write_bytes(b"no row")
    app = create_app(server.cfg, start_udp=False)
    with TestClient(app):
        assert server.files() == [f"replay/{upload}.bin"] and whole.read_bytes() == b"KREC"
    app.state.db.close()


def test_files_from_before_and_files_without_a_row(server):
    """Uploads used to share a file if their contents were the same. They go on working. A file that no row names goes when it is as old as an upload may get."""
    folder = server.cfg.upload_dir / "replay"
    folder.mkdir(parents=True)
    (folder / "shared.bin").write_bytes(b"old")
    with server.db.conn:
        for uid in ("one", "two"):
            server.db.conn.execute("INSERT INTO uploads VALUES (?, ?, ?, 'replay', 'replay/shared.bin', 3, 'x', strftime('%s', 'now'))", (uid, server.match, server.a.uid))
    (folder / "young.bin").write_bytes(b"no row")
    (folder / "old.bin").write_bytes(b"no row")
    import os
    os.utime(folder / "old.bin", (0, 0))
    os.utime(folder / "shared.bin", (0, 0))
    server.a.turn("replay", True)
    telemetry.finish_uploads(server.db.conn, server.cfg)
    telemetry.prune(server.db.conn, server.cfg)
    assert server.files() == ["replay/shared.bin", "replay/young.bin"]
    mine = {"Authorization": f"Bearer {server.a.token}"}
    assert server.http.get("/v1/me/replays/one", headers=mine).content == b"old"
    telemetry.delete_upload(server.db.conn, server.cfg, "one")
    assert server.http.get("/v1/me/replays/two", headers=mine).content == b"old"
    telemetry.delete_upload(server.db.conn, server.cfg, "two")
    assert server.files() == ["replay/young.bin"]


def test_a_request_with_something_twice(server):
    """One file and at most one match id: with two of them nobody can say which one was meant."""
    permission = server.a.turn("replay", True)
    headers = {"Authorization": f"Bearer {server.a.token}", "X-Sloppi-Permission": permission}
    f = ("f", b"x")
    for files in ([("file", f), ("file", f)], [("file", f), ("match_id", (None, "a")), ("match_id", (None, "b"))], [("match_id", (None, "a"))], [("other", f)],
                  [("file", (None, "text"))], [("file", f), ("match_id", f)]):
        assert server.http.post("/v1/uploads/replay", headers=headers, files=files).status_code in (400, 422), files
    assert server.http.post("/v1/uploads/replay", headers=headers, content=b"no form").status_code == 422
    assert server.http.post("/v1/uploads/other", headers=headers, files=[("file", f)]).status_code == 400
    server.whole(0)


def test_uploads_from_before_a_backup(server, tmp_path):
    """The permission is in the backup as well. After prepare_backup nothing from before fits any more."""
    import sqlite3
    from sloppi_server.prepare_backup import main
    permission = server.a.turn("replay", True)
    copy = tmp_path / "copy.db"
    with closing(sqlite3.connect(copy)) as out:
        server.db.conn.backup(out)
    assert main([str(copy), "--replaced", str(server.cfg.db_path)]) == 0
    with closing(Database(copy)) as db:
        token = db.issue_token(server.a.uid, 60)
        assert db.record_upload("u", server.a.uid, token, permission, None, "replay", "k", 1, "s") is None
        assert db.update_privacy(server.a.uid, True, None, db.get_user_by_id(server.a.uid)["opt_in_replays_id"])
        assert db.record_upload("u", server.a.uid, token, permission, None, "replay", "k", 1, "s") is None
        assert db.record_upload("u", server.a.uid, token, db.get_user_by_id(server.a.uid)["opt_in_replays_id"], None, "replay", "k", 1, "s") == "u"
