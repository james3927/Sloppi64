"""Discord post when a player waits in a Quick Play queue."""
import time
from contextlib import ExitStack
from dataclasses import replace

import httpx
import pytest
from fastapi.testclient import TestClient

from sloppi_server.app import create_app
from sloppi_server.discord_ping import QueuePing
from test_quickplay import connect, wait
from test_sloppi_server import make_settings

HOOK = "https://discord.example/api/webhooks/1/abc"
WAIT = 0.3  # Stands in for the live 30 s.


@pytest.fixture
def hooked(tmp_path):
    posts = []

    def handler(request: httpx.Request) -> httpx.Response:
        posts.append((str(request.url), request.read().decode()))
        return httpx.Response(204)

    cfg = replace(make_settings(tmp_path), discord_webhook=HOOK, discord_queue_wait_seconds=WAIT)
    with TestClient(create_app(cfg, start_udp=False, discord_transport=httpx.MockTransport(handler))) as client:
        yield client, posts


def settle(posts, n, seconds=WAIT * 4):
    deadline = time.monotonic() + seconds
    while time.monotonic() < deadline and len(posts) < n:
        time.sleep(0.02)
    time.sleep(WAIT)  # A second post for the same wait would land in this window.


def test_waiting_posts_once(hooked):
    client, posts = hooked
    with ExitStack() as stack:
        ws, _, _ = connect(stack, client, "WAITER")
        wait(ws, ranked=False, region="us")
        settle(posts, 1)
        assert len(posts) == 1
        url, body = posts[0]
        assert url == HOOK and "WAITER is waiting in Unranked Quick Play (US). Hop" in body and '"parse":[]' in body


def test_leaving_before_the_wait_posts_nothing(hooked):
    client, posts = hooked
    with ExitStack() as stack:
        ws, _, _ = connect(stack, client, "QUICK")
        wait(ws, ranked=True, region="us")
        ws.send_json({"type": "queue_leave"})
        assert ws.receive_json()["type"] == "queue_left"
        settle(posts, 1)
        assert posts == []


def test_off_without_a_webhook(tmp_path):
    with TestClient(create_app(make_settings(tmp_path), start_udp=False)) as client:
        assert not client.app.state.settings.discord_webhook
    assert not QueuePing("").enabled


def test_tag_cannot_ping_or_format():
    body = QueuePing("", mention="<@&42>").message("ranked", "@every_*")
    assert body["content"].startswith("<@&42> \\@every\\_\\*") and body["allowed_mentions"] == {"parse": [], "roles": ["42"]}
