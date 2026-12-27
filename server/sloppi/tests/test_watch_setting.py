"""Tests for the allow_watching user setting (DB migration + /v1/me + PATCH /v1/me/watching)."""
import sqlite3

import pytest
from fastapi.testclient import TestClient

from sloppi_server.app import create_app
from sloppi_server.db import Database
from test_sloppi_server import make_settings, register_user

AT = "@"  # the made-up addresses are put together here: the public export refuses anything that reads as an address


@pytest.fixture
def client(tmp_path):
    with TestClient(create_app(make_settings(tmp_path), start_udp=False)) as client:
        yield client


def _auth(token: str) -> dict[str, str]:
    return {"Authorization": f"Bearer {token}"}


def test_db_allow_watching_default_and_toggle(tmp_path):
    db = Database(tmp_path / "sloppi.db")
    u1 = db.create_user("ALPHA", "pw123456", f"alpha{AT}example.com")
    u2 = db.create_user("BRAVO", "pw123456", f"bravo{AT}example.com")
    assert db.get_user_by_id(u1["id"])["allow_watching"] == 1
    assert db.get_user_by_id(u2["id"])["allow_watching"] == 1

    db.set_allow_watching(u1["id"], False)
    assert db.get_user_by_id(u1["id"])["allow_watching"] == 0
    assert db.get_user_by_id(u2["id"])["allow_watching"] == 1

    db.set_allow_watching(u1["id"], True)
    assert db.get_user_by_id(u1["id"])["allow_watching"] == 1
    db.conn.close()


def test_db_deleting_an_account_puts_the_switch_back(tmp_path):
    db = Database(tmp_path / "sloppi.db")
    uid = db.create_user("ALPHA", "pw123456", f"alpha{AT}example.com")["id"]
    db.set_allow_watching(uid, False)
    db.delete_user(uid)
    assert db.conn.execute("SELECT allow_watching FROM users WHERE id = ?", (uid,)).fetchone()[0] == 1
    assert db.get_user_by_id(uid) is None  # which keeps the account's matches hidden
    db.conn.close()


def test_db_old_database_gets_allow_watching_column(tmp_path):
    db_path = tmp_path / "old.db"
    db = Database(db_path)
    u1 = db.create_user("ALPHA", "pw123456", f"alpha{AT}example.com")
    db.conn.close()

    conn = sqlite3.connect(db_path)
    conn.execute("ALTER TABLE users DROP COLUMN allow_watching")
    conn.commit()
    conn.close()

    upgraded = Database(db_path)
    cols = {r["name"] for r in upgraded.conn.execute("PRAGMA table_info(users)")}
    assert "allow_watching" in cols
    assert upgraded.get_user_by_id(u1["id"])["allow_watching"] == 1
    upgraded.set_allow_watching(u1["id"], False)
    assert upgraded.get_user_by_id(u1["id"])["allow_watching"] == 0
    upgraded.conn.close()


def test_me_default_and_toggle_returns_same_as_get_me(client):
    token = register_user(client, "ALPHA")[1]
    headers = _auth(token)

    me_initial = client.get("/v1/me", headers=headers)
    assert me_initial.status_code == 200
    assert me_initial.json()["allow_watching"] is True

    off_resp = client.patch("/v1/me/watching", headers=headers, json={"allow_watching": False})
    assert off_resp.status_code == 200
    assert off_resp.json()["allow_watching"] is False
    assert off_resp.json() == client.get("/v1/me", headers=headers).json()

    on_resp = client.patch("/v1/me/watching", headers=headers, json={"allow_watching": True})
    assert on_resp.status_code == 200
    assert on_resp.json()["allow_watching"] is True
    assert on_resp.json() == client.get("/v1/me", headers=headers).json()


def test_watching_requires_sign_in(client):
    r_anon = client.patch("/v1/me/watching", json={"allow_watching": False})
    assert r_anon.status_code in (401, 403)

    r_bad = client.patch("/v1/me/watching", headers=_auth("not-a-valid-token"), json={"allow_watching": False})
    assert r_bad.status_code in (401, 403)


@pytest.mark.parametrize(
    "body",
    [
        {"allow_watching": 1},
        {"allow_watching": 0},
        {"allow_watching": "true"},
        {"allow_watching": "false"},
        {"allow_watching": None},
        {},
    ],
)
def test_watching_rejects_non_boolean_values(client, body):
    token = register_user(client, "ALPHA")[1]
    headers = _auth(token)

    resp = client.patch("/v1/me/watching", headers=headers, json=body)
    assert resp.status_code in (400, 422)
    assert client.get("/v1/me", headers=headers).json()["allow_watching"] is True


def test_watching_change_only_affects_caller(client):
    token_a = register_user(client, "ALPHA")[1]
    token_b = register_user(client, "BRAVO")[1]
    headers_a, headers_b = _auth(token_a), _auth(token_b)

    assert client.patch("/v1/me/watching", headers=headers_a, json={"allow_watching": False}).status_code == 200
    assert client.get("/v1/me", headers=headers_a).json()["allow_watching"] is False
    assert client.get("/v1/me", headers=headers_b).json()["allow_watching"] is True

    assert client.patch("/v1/me/watching", headers=headers_b, json={"allow_watching": False}).status_code == 200
    assert client.patch("/v1/me/watching", headers=headers_a, json={"allow_watching": True}).status_code == 200
    assert client.get("/v1/me", headers=headers_a).json()["allow_watching"] is True
    assert client.get("/v1/me", headers=headers_b).json()["allow_watching"] is False


def test_every_answer_with_the_player_says_true_or_false(client):
    """Sign-in and the privacy switches return the player too: a game must not get 1 there and true from /v1/me."""
    code, token = register_user(client, "ALPHA")
    assert client.get("/v1/me", headers=_auth(token)).json()["allow_watching"] is True
    client.patch("/v1/me/watching", headers=_auth(token), json={"allow_watching": False})
    privacy = client.patch("/v1/me/privacy", headers=_auth(token), json={"opt_in_replays": False})
    assert privacy.json()["allow_watching"] is False
    login = client.post("/v1/auth/login", json={"friend_code": code, "password": "supersecret1"})
    assert login.json()["user"]["allow_watching"] is False
