"""Solid sign-up: limits, clear errors, recovery codes."""
import re
from dataclasses import replace

import pytest
from fastapi.testclient import TestClient

from sloppi_server import db as db_module
from sloppi_server.app import create_app
from test_sloppi_server import make_settings
from test_web import PASSWORD, submit

CODE_RE = re.compile(r"<strong>([A-Z0-9]{4}-[A-Z0-9]{4}-[A-Z0-9]{4})</strong>")


@pytest.fixture
def client(tmp_path):
    with TestClient(create_app(make_settings(tmp_path), start_udp=False)) as c:
        yield c


def api_register(client, tag, password="supersecret1"):
    return client.post("/v1/auth/register", json={"tag": tag, "password": password})


def test_reserved_and_full_tags(client, monkeypatch):
    for tag in ("admin", " Sloppi ", "MOD"):
        r = api_register(client, tag)
        assert r.status_code == 400 and "reserved" in r.json()["detail"]
    monkeypatch.setattr(db_module.secrets, "randbelow", lambda n: 0)  # every friend code is TAG#100
    assert api_register(client, "SAME").status_code == 200
    r = api_register(client, "SAME")
    assert r.status_code == 400 and r.json()["detail"] == "That tag is full. Try another."


def test_signup_limit_per_ip(tmp_path):
    with TestClient(create_app(replace(make_settings(tmp_path), signups_per_minute=2), start_udp=False)) as client:
        assert api_register(client, "ONE").status_code == 200
        assert api_register(client, "TWO").status_code == 200
        r = api_register(client, "THREE")
        assert r.status_code == 429 and "Too many sign-ups" in r.json()["detail"]
        page = client.get("/register")  # the website shares the allowance
        r = submit(client, page, "/register", tag="FOUR", password=PASSWORD, confirm=PASSWORD)
        assert r.status_code == 429 and "Too many sign-ups" in r.text


def test_api_login_is_rate_limited_per_account(client):
    code = api_register(client, "LOCKED").json()["user"]["friend_code"]
    for _ in range(5):
        assert client.post("/v1/auth/login", json={"friend_code": code, "password": "wrongpass1"}).status_code == 401
    r = client.post("/v1/auth/login", json={"friend_code": code, "password": "supersecret1"})
    assert r.status_code == 429 and "Too many attempts" in r.json()["detail"]


def test_api_recovery_code_flow(client):
    reg = api_register(client, "LOSTPW").json()
    code, old_token, recovery = reg["user"]["friend_code"], reg["access_token"], reg["recovery_code"]
    assert re.fullmatch(r"[A-Z0-9]{4}-[A-Z0-9]{4}-[A-Z0-9]{4}", recovery)
    bad = client.post("/v1/auth/recover", json={"friend_code": code, "recovery_code": "AAAA-AAAA-AAAA",
                                                "new_password": "brandnew123"})
    assert bad.status_code == 401
    short = client.post("/v1/auth/recover", json={"friend_code": code, "recovery_code": recovery,
                                                  "new_password": "short"})
    assert short.status_code == 422
    # Typed lower case without dashes still works.
    ok = client.post("/v1/auth/recover", json={"friend_code": code, "recovery_code": recovery.replace("-", "").lower(),
                                              "new_password": "brandnew123"})
    assert ok.status_code == 200 and ok.json()["recovery_code"] != recovery
    assert client.get("/v1/me", headers={"Authorization": f"Bearer {old_token}"}).status_code == 401
    assert client.post("/v1/auth/login", json={"friend_code": code, "password": "supersecret1"}).status_code == 401
    assert client.post("/v1/auth/login", json={"friend_code": code, "password": "brandnew123"}).status_code == 200
    again = client.post("/v1/auth/recover", json={"friend_code": code, "recovery_code": recovery,
                                                  "new_password": "another1234"})
    assert again.status_code == 401  # each code works once


def test_web_register_checks_confirm(client):
    page = client.get("/register")
    r = submit(client, page, "/register", tag="TYPO", password=PASSWORD, confirm=PASSWORD + "x")
    assert r.status_code == 400 and "don&#x27;t match" in r.text


def test_web_recover_and_new_code(client):
    page = client.get("/register")
    shown = submit(client, page, "/register", tag="WEBLOST", password=PASSWORD, confirm=PASSWORD)
    first = CODE_RE.search(shown.text)[1]
    account = client.get("/account")
    code = re.search(r"<strong>(WEBLOST#\d+)</strong>", account.text)[1]
    assert "New recovery code" in account.text
    fresh = submit(client, account, "/account/recovery")
    second = CODE_RE.search(fresh.text)[1]
    assert second != first
    submit(client, client.get("/account"), "/logout")
    form = client.get("/login")
    assert 'href="/recover"' in form.text
    form = client.get("/recover")
    wrong = submit(client, form, "/recover", friend_code=code, recovery_code=first, password="brandnew123",
                   confirm="brandnew123")
    assert wrong.status_code == 401 and "don&#x27;t match" in wrong.text  # the first code was replaced
    done = submit(client, wrong, "/recover", friend_code=code, recovery_code=second, password="brandnew123",
                  confirm="brandnew123")
    assert done.status_code == 200 and "every other session is signed out" in done.text
    assert CODE_RE.search(done.text)[1] not in (first, second)
    assert client.get("/account").status_code == 200  # signed in by the recovery


def test_old_account_gets_a_code_from_the_account_page(client):
    """Accounts made before recovery codes have none; the account page offers one."""
    user = client.app.state.db.create_user("OLDTIMER", PASSWORD)
    form = client.get("/login")
    assert submit(client, form, "/login", friend_code=user["friend_code"], password=PASSWORD).status_code == 303
    account = client.get("/account")
    assert "No recovery code yet" in account.text and "Get a recovery code" in account.text
    shown = submit(client, account, "/account/recovery")
    assert CODE_RE.search(shown.text) and "New recovery code" in client.get("/account").text
