"""Game sign-in by a code approved on the website."""
from __future__ import annotations

import time

from sloppi_server.db import SHARED_GAME_PASSWORD
from test_startgg import server  # noqa: F401  (fixture)
from test_web import PASSWORD, register, submit


def start(client):
    r = client.post("/v1/device/start")
    assert r.status_code == 200
    body = r.json()
    assert body["verify_url"].endswith("/pair") and body["interval"] == 3 and body["expires_in"] == 600
    code = body["user_code"]
    assert len(code) == 7 and code[3] == "-" and not set(code) & set("01OIL")
    return body["device_code"], code


def poll(client, device):
    return client.post("/v1/device/poll", json={"device_code": device})


def test_pair_signs_the_game_in_once(server):  # noqa: F811
    client, _ = server
    device, code = start(client)
    assert poll(client, device).status_code == 428
    # Signed out: /pair (any case) goes through sign-in and back.
    for path in ("/pair", "/PAIR"):
        r = client.get(path, follow_redirects=False)
        assert r.status_code == 303 and r.headers["location"] == "/login?next=/pair"
    login = client.get("/login?next=/pair")
    assert 'value="/pair"' in login.text and "/register?next=/pair" in login.text
    page = client.get("/register?next=/pair")
    r = submit(client, page, "/register", tag="Pairy", password=PASSWORD, confirm=PASSWORD, next="/pair")
    assert r.status_code == 200 and 'href="/pair"' in r.text and "Save this code" in r.text
    page = client.get("/pair")
    assert "Enter your game code" in page.text and "PAIRY#" in page.text
    # Lower case, no dash is accepted.
    done = submit(client, page, "/pair", code=code.replace("-", "").lower())
    assert done.status_code == 200 and "Game signed in" in done.text
    r = poll(client, device)
    assert r.status_code == 200
    token, user = r.json()["access_token"], r.json()["user"]
    assert user["tag"] == "PAIRY"
    assert client.get("/v1/me", headers={"Authorization": f"Bearer {token}"}).json()["friend_code"] == user["friend_code"]
    # Single use: the device gets the token once, and the code cannot be approved again.
    assert poll(client, device).status_code == 410
    again = submit(client, client.get("/pair"), "/pair", code=code)
    assert again.status_code == 400 and "wrong or has expired" in again.text


def test_pair_expiry_unknown_and_rate_limit(server):  # noqa: F811
    client, _ = server
    db = client.app.state.db
    assert poll(client, "x" * 43).status_code == 410
    device, code = start(client)
    db.conn.execute("UPDATE device_pairings SET expires_at = ?", (time.time() - 1,))
    db.conn.commit()
    assert poll(client, device).status_code == 410
    register(client, "Late")
    r = submit(client, client.get("/pair"), "/pair", code=code)
    assert r.status_code == 400
    statuses = [submit(client, client.get("/pair"), "/pair", code="AAA-AAA").status_code for _ in range(6)]
    assert statuses[-1] == 429


def test_shared_game_password_refused(server):  # noqa: F811
    client, _ = server
    r = client.post("/v1/auth/register", json={"tag": "OLD", "password": SHARED_GAME_PASSWORD})
    assert r.status_code == 400


def test_device_start_is_rate_limited(server):  # noqa: F811
    client, _ = server
    codes = [client.post("/v1/device/start").status_code for _ in range(11)]
    assert codes[:10] == [200] * 10 and codes[10] == 429


def test_start_limiter_caps_the_total():
    from sloppi_server.app import StartLimiter

    lim = StartLimiter(per_ip=10, total=3)
    assert [lim.allow(ip) for ip in ("a", "b", "c", "d")] == [True, True, True, False]
