"""Browser flows on the same app and in-process start.gg mock as the game tests."""
from __future__ import annotations

import json
import re
import time
from dataclasses import replace
from urllib.parse import parse_qs, urlsplit

from fastapi.testclient import TestClient

from sloppi_server.app import create_app
from sloppi_server.config import WEB_COOKIE
from sloppi_server.db import hash_token
from test_sloppi_server import make_settings, register_user
from test_startgg import SLUG, server

RELEASES = "https://github.com/james3927/Sloppi64/releases"

CALLBACK = "/v1/startgg/oauth/callback"
PASSWORD = "test-only"


def csrf(page):
    tokens = re.findall(r'name="csrf_token" value="([^"]+)"', page.text)
    assert tokens and len(tokens) == page.text.count('<form ')
    return tokens[0]


def submit(client, page, path, **data):
    return client.post(path, data=dict(data, csrf_token=csrf(page)), follow_redirects=False)


def register(client, tag="Foxy"):
    page = client.get("/register")
    guest = client.cookies[WEB_COOKIE]
    response = submit(client, page, "/register", tag=tag, password=PASSWORD, confirm=PASSWORD)
    # Signed in, and the recovery code is shown once before the account page.
    assert response.status_code == 200 and "Save this code" in response.text and 'href="/account"' in response.text
    assert re.search(r"<strong>[A-Z0-9]{4}-[A-Z0-9]{4}-[A-Z0-9]{4}</strong>", response.text)
    assert response.headers["cache-control"] == "no-store"
    assert guest != client.cookies[WEB_COOKIE]
    return client.get("/account")


def start(client):
    redirect = client.get("/account/startgg/link", follow_redirects=False)
    assert redirect.status_code == 302
    url = urlsplit(redirect.headers["location"])
    assert url.netloc == "mock" and url.path == "/oauth/authorize"
    params = parse_qs(url.query)
    assert params["scope"] == ["user.identity tournament.manager tournament.reporter"]
    assert params["response_type"] == ["code"]
    assert params["redirect_uri"] == ["http://testserver" + CALLBACK]
    return {"code": "stub", "state": params["state"][0]}


def link(client):
    response = client.get(CALLBACK, params=start(client), follow_redirects=False)
    assert response.status_code == 303 and response.headers["location"] == "/account?linked=1"


def test_forms_privacy_session_and_logout(server):
    client, _ = server
    db = client.app.state.db
    for path in ("/", "/leaderboard", "/login", "/register", "/to"):
        page = client.get(path)
        assert page.status_code == 200 and "Sloppi64" in page.text
        assert "/static/sloppi.css" in page.text and "<script" not in page.text
    assert client.get("/static/sloppi.css").headers["content-type"].startswith("text/css")
    assert client.get("/static/versus.svg").status_code == 200
    # The stylesheet asks for nothing outside our own server, and every file it names is served.
    css = client.get("/static/sloppi.css").text
    files = re.findall(r"url\(([^)]*)\)", css)
    assert {"wall.svg", "jost-latin.woff2"} <= set(files) and "@import" not in css
    for name in files:
        assert re.fullmatch(r"[\w.-]+", name) and client.get(f"/static/{name}").status_code == 200
    assert "SIL OPEN FONT LICENSE" in client.get("/static/jost-OFL.txt").text
    assert client.get("/").headers["content-security-policy"] == (
        "default-src 'none'; style-src 'self'; img-src 'self'; font-src 'self'; "
        "form-action 'self'; base-uri 'none'; frame-ancestors 'none'")
    home = client.get("/").text
    assert re.findall(r"<h3>([^<]*)</h3>", home) == [
        "Next big release: beta7", "Other systems", "Smash Remix, rewritten in C"]  # Coming soon: these only
    for asset, kind in (("logo-320.webp", "image/webp"), ("favicon-32.png", "image/png"), ("icon-256.png", "image/png")):
        response = client.get(f"/static/{asset}")
        assert response.status_code == 200 and response.headers["content-type"] == kind
    assert client.get("/favicon.ico").status_code == 200
    assert client.get("/static/../web.py").status_code == 404 and client.get("/static/nope.css").status_code == 404
    assert 'href="/static/favicon-32.png"' in client.get("/").text
    assert client.get("/account").url.path == "/login"
    assert client.get("/account/startgg/link").url.path == "/login"
    account = register(client)
    raw = client.cookies[WEB_COOKIE]
    user = db.resolve_token(raw)
    code = user["friend_code"]
    assert code in account.text and "1500" in account.text and "0–0" in account.text
    assert raw not in account.text and PASSWORD not in account.text
    assert account.headers["cache-control"] == "no-store"
    assert client.get("/v1/me").status_code == 401
    assert code in client.get("/leaderboard").text
    assert submit(client, account, "/account/privacy", opt_in_replays="on-" + user["opt_in_replays_id"]).status_code == 303
    assert db.resolve_token(raw)["opt_in_replays"] == 1 and db.resolve_token(raw)["opt_in_debug"] == 0
    assert submit(client, account, "/account/privacy", opt_in_debug="on-" + user["opt_in_debug_id"]).status_code == 303
    assert submit(client, account, "/account/privacy", opt_in_replays="off").status_code == 303
    assert db.resolve_token(raw)["opt_in_replays"] == 0 and db.resolve_token(raw)["opt_in_debug"] == 1
    assert submit(client, account, "/logout").status_code == 303
    assert WEB_COOKIE not in client.cookies and db.resolve_token(raw) is None
    login = client.get("/login")
    assert submit(client, login, "/login", friend_code=code, password="wrong").status_code == 401
    response = submit(client, login, "/login", friend_code=code.lower(), password=PASSWORD, next="//elsewhere")
    assert response.headers["location"] == "/account"
    flags = response.headers["set-cookie"].lower()
    assert "httponly" in flags and "samesite=lax" in flags and "secure" not in flags
    assert code in client.get("/account").text
    assert submit(client, account, "/logout").status_code == 403  # old form after session rotation


def test_secure_cookie_and_unconfigured_oauth(tmp_path):
    base = "https://testserver"
    app = create_app(replace(make_settings(tmp_path), public_base_url=base), start_udp=False)
    with TestClient(app, base_url=base) as client:
        page = client.get("/register")
        assert "secure" in page.headers["set-cookie"].lower()
        response = submit(client, page, "/register", tag="Ace", password=PASSWORD, confirm=PASSWORD)
        for flag in ("secure", "httponly", "samesite=lax", "path=/"):
            assert flag in response.headers["set-cookie"].lower()
        unavailable = client.get("/account/startgg/link")
        assert unavailable.status_code == 503 and "<details open" not in unavailable.text
        response = submit(client, client.get("/account"), "/logout")
        assert "secure" in response.headers["set-cookie"].lower() and WEB_COOKIE not in client.cookies


def test_csrf_required_on_every_post(server):
    client, _ = server
    first = client.get("/register")
    for path in ("/register", "/login"):
        response = client.post(path, data=dict(tag="Foo", password=PASSWORD))
        assert response.status_code == 403 and "Form expired" in response.text
    account = register(client)
    for path in ("/logout", "/account/privacy", "/account/delete", "/account/startgg/unlink",
                 "/to/events", "/to/events/unknown/sync"):
        for token in ("", "wrong", "☃", csrf(first)):
            response = client.post(path, data=dict(csrf_token=token, password=PASSWORD))
            assert response.status_code == 403
    assert client.get("/account").text == account.text


def test_oauth_redirect_session_binding_replay_and_unlink(server):
    client, mock = server
    db = client.app.state.db
    mock.state.fixture["currentUser"]["player"]["gamerTag"] = "<b>Foxy & Co.</b>"
    assert "LINK START.GG" in register(client).text
    params = start(client)
    row = db.conn.execute("SELECT * FROM startgg_web_states").fetchone()
    assert row["state_hash"] == hash_token(params["state"]) and len(params["state"]) >= 40
    assert 590 < row["expires_at"] - time.time() <= 600
    assert not db.conn.execute("SELECT 1 FROM startgg_link_codes").fetchone()
    raw = client.cookies[WEB_COOKIE]
    client.cookies.clear()
    assert client.get(CALLBACK, params=params).status_code == 400
    register(client, "Other")
    assert client.get(CALLBACK, params=params).status_code == 400 and mock.state.calls == 0
    client.cookies.clear()
    client.cookies.set(WEB_COOKIE, raw, domain="testserver.local", path="/")
    response = client.get(CALLBACK, params=params, follow_redirects=False)
    assert response.status_code == 303 and response.headers["location"] == "/account?linked=1"
    assert client.get(CALLBACK, params=params).status_code == 400 and mock.state.calls == 1
    account = client.get("/account")
    assert "&lt;b&gt;Foxy &amp; Co.&lt;/b&gt;" in account.text and "UNLINK" in account.text
    assert submit(client, account, "/account/startgg/unlink").status_code == 303
    assert not db.conn.execute("SELECT 1 FROM startgg_links").fetchone()
    assert "LINK START.GG" in client.get("/account").text


def test_expiry_cancel_reissue_and_logout(server):
    client, mock = server
    account = register(client)
    old = start(client)
    new = start(client)
    assert old["state"] != new["state"] and client.get(CALLBACK, params=old).status_code == 400
    assert client.get(CALLBACK, params={"state": new["state"]}).status_code == 400
    assert client.get(CALLBACK, params=new).status_code == 400
    expired = start(client)
    with client.app.state.db.conn as conn:
        conn.execute("UPDATE startgg_web_states SET expires_at=0")
    assert client.get(CALLBACK, params=expired).status_code == 400
    params, raw = start(client), client.cookies[WEB_COOKIE]
    submit(client, account, "/logout")
    client.cookies.set(WEB_COOKIE, raw)
    assert client.get(CALLBACK, params=params).status_code == 400
    assert mock.state.calls == 0


def test_delete_rechecks_password_and_clears_all_sessions_and_links(server):
    client, _ = server
    code, game_session = register_user(client, "Fox", PASSWORD)
    assert submit(client, client.get("/to"), "/login", friend_code=code, password=PASSWORD,
                  next="/to").headers["location"] == "/to"
    raw = client.cookies[WEB_COOKIE]
    link(client)
    account = client.get("/account")
    db = client.app.state.db
    assert submit(client, account, "/account/delete", password="bad").status_code == 401
    assert db.resolve_token(raw) and "UNLINK" in client.get("/account").text
    assert submit(client, account, "/account/delete", password=PASSWORD).status_code == 303
    assert WEB_COOKIE not in client.cookies and db.get_user_by_code(code) is None
    assert db.resolve_token(game_session) is None and db.resolve_token(raw) is None
    assert not db.conn.execute("SELECT 1 FROM startgg_links").fetchone()


def test_login_limit_by_account_including_alias_and_by_ip(server):
    client, _ = server
    code, _ = register_user(client, "Fox")
    page = client.get("/login")
    for _ in range(5):
        assert submit(client, page, "/login", friend_code="fOx", password="bad").status_code == 401
    assert submit(client, page, "/login", friend_code=code, password="bad").status_code == 429
    for i in range(15):
        assert submit(client, page, "/login", friend_code=f"tag{i}", password="bad").status_code == 401
    assert submit(client, page, "/login", friend_code="another", password="bad").status_code == 429


def test_tournament_desk_import_sync_attention_and_escaping(server):
    client, mock = server
    register(client)
    link(client)
    desk = client.get("/to")
    assert "Import event" in desk.text
    assert "Matches are 4 stocks and 8 minutes during the beta." in desk.text
    assert 'name="stocks"' not in desk.text and 'name="time_minutes"' not in desk.text
    bad = submit(client, desk, "/to/events", event='"><script>', best_of=2)
    assert bad.status_code == 400 and "<script>" not in bad.text
    mock.state.fixture["event"]["name"] = "Weekly <event>"
    # A hand-made form with other values is ignored: the page stores the beta rules.
    assert submit(client, desk, "/to/events", event=SLUG, stage_kinds="6, 49,16",
                  stocks=3, time_minutes=3).status_code == 303
    rules = json.loads(client.app.state.db.conn.execute("SELECT ruleset FROM startgg_events").fetchone()[0])
    assert rules["stocks"] == 4 and rules["time_minutes"] == 8
    desk = client.get("/to")
    assert "Weekly &lt;event&gt;" in desk.text and "Sync now" in desk.text
    event_id = re.search(r'action="/to/events/([^/]+)/sync"', desk.text)[1]
    assert submit(client, desk, f"/to/events/{event_id}/sync").status_code == 303
    with client.app.state.db.conn as conn:
        conn.execute("UPDATE startgg_sets SET status='needs_to', last_error='<issue>'")
    assert "&lt;issue&gt;" in client.get("/to").text
    board = client.get("/leaderboard", params={"mode": "<script>"})
    assert "<script>" not in board.text and "Top 50 · Global · Ranked" in board.text  # unknown modes fall back


def test_beta_page_404_page_and_sign_in_returns_to_my_matches(server, tmp_path):
    client, _ = server
    beta = client.get("/beta")
    assert beta.status_code == 200 and "<h1>Get the game</h1>" in beta.text and 'id="faq"' in beta.text
    assert "public beta" in beta.text and "Discord" in beta.text and 'href="/register"' in beta.text
    assert beta.text.count("the original Super Smash Bros. for the N64 (US version) or Smash Remix 2.0.1") == 2 and beta.text.count(f'href="{RELEASES}"') == 2  # the button and the FAQ
    assert "host or join a room" in beta.text and "ONLINE, then ROOMS" in beta.text and "QUICK PLAY REGION" in beta.text
    for path in ("/", "/beta", "/leaderboard", "/login", "/register"):  # nothing is left of the invite-only beta
        assert not re.search("invit|closed beta|join the beta|beta channel", client.get(path).text, re.I), path
    assert 'href="/beta"' in client.get("/").text and 'href="/beta#faq"' in client.get("/leaderboard").text
    assert client.get("/faq", follow_redirects=False).headers["location"] == "/beta#faq"
    # A browser following a dead link gets a page; the API and scripts keep JSON.
    page = client.get("/no-such-page", headers={"accept": "text/html"})
    assert page.status_code == 404 and "Page not found" in page.text and 'href="/"' in page.text
    assert client.get("/no-such-page").json() == {"detail": "Not Found"}
    assert client.get("/v1/no-such-route", headers={"accept": "text/html"}).json() == {"detail": "Not Found"}
    # Signed out, My matches sends you to sign in and back again; other targets are not honoured.
    redirect = client.get("/matches", follow_redirects=False)
    assert redirect.headers["location"] == "/login?next=/matches"
    login = client.get("/login?next=/matches")
    assert 'name="next" value="/matches"' in login.text and 'href="/register?next=/matches"' in login.text
    assert 'name="next"' not in client.get("/login?next=https://evil.example").text
    register(client, "Mats")
    client.post("/logout", data={"csrf_token": csrf(client.get("/account"))})
    login = client.get("/login?next=/matches")
    done = submit(client, login, "/login", friend_code="MATS", password=PASSWORD, next="/matches")
    assert done.status_code == 303 and done.headers["location"] == "/matches"
    login = client.get("/login")
    done = submit(client, login, "/login", friend_code="MATS", password=PASSWORD, next="https://evil.example")
    assert done.headers["location"] == "/account"
    # Leaderboard region tabs keep a non-default mode.
    assert 'href="/leaderboard?region=au&mode=direct"' in client.get("/leaderboard?mode=direct").text
    # The page links our releases page whatever SLOPPI_DOWNLOAD_URL says, and names who to message with questions.
    settings = replace(make_settings(tmp_path / "dl"), download_url="https://example.test/Sloppi64.zip",
                       beta_invite="https://discord.example/users/1")
    with TestClient(create_app(settings, start_udp=False)) as other:
        text = other.get("/beta").text
        assert "example.test/Sloppi64.zip" not in text and text.count(f'href="{RELEASES}"') == 2
        assert text.count('href="https://discord.example/users/1"') == 2  # for questions, and to report a problem
    settings = replace(make_settings(tmp_path / "handle"), beta_invite="<sloppiadmin>")
    with TestClient(create_app(settings, start_udp=False)) as other:
        assert "message <strong>&lt;sloppiadmin&gt;</strong> on Discord" in other.get("/beta").text
