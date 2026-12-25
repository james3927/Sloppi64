"""End-to-end tests for Sloppi server: auth, friend codes, WS Quick Play & Direct,
real UDP hole-punch rendezvous + relay forwarding, result verification & disputes,
leaderboard, and strictly opt-in replay/debug uploads."""
from __future__ import annotations

import asyncio
import hashlib
import socket
import sys
from pathlib import Path

import pytest
from fastapi.testclient import TestClient

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from sloppi_server.app import create_app
from sloppi_server.config import Settings
from sloppi_server.udp_rendezvous import (
    HELLO_STRUCT,
    MAGIC,
    PEER_INFO_STRUCT,
    PKT_HELLO,
    PKT_PEER_INFO,
    PKT_RELAY_DATA,
    RELAY_HDR_STRUCT,
    SloppiUDPProtocol,
)


def make_settings(tmp_path: Path) -> Settings:
    return Settings(
        db_path=tmp_path / "sloppi.db",
        upload_dir=tmp_path / "uploads",
        http_host="127.0.0.1",
        http_port=0,
        udp_host="127.0.0.1",
        udp_port=0,
        public_udp_host="127.0.0.1",
        token_ttl_seconds=3600,
        max_replay_bytes=1024 * 1024,
        max_debug_bytes=2 * 1024 * 1024,
        daily_upload_quota_bytes=5 * 1024 * 1024,
    )


def register_user(client: TestClient, tag: str, password: str = "supersecret1") -> tuple[str, str]:
    r = client.post("/v1/auth/register", json={"tag": tag, "password": password})
    assert r.status_code == 200, r.text
    body = r.json()
    return body["user"]["friend_code"], body["access_token"]


def test_auth_friend_codes_logout_and_delete(tmp_path: Path) -> None:
    app = create_app(make_settings(tmp_path), start_udp=False)
    with TestClient(app) as client:
        code1, tok1 = register_user(client, "fox")
        code2, tok2 = register_user(client, "fox")
        assert code1.startswith("FOX#") and code2.startswith("FOX#")
        assert code1 != code2

        r_me = client.get("/v1/me", headers={"Authorization": f"Bearer {tok1}"})
        assert r_me.status_code == 200
        assert r_me.json()["friend_code"] == code1
        assert r_me.json()["opt_in_replays"] == 0
        assert r_me.json()["opt_in_debug"] == 0

        r_login = client.post("/v1/auth/login", json={"friend_code": code1, "password": "supersecret1"})
        assert r_login.status_code == 200
        tok1_b = r_login.json()["access_token"]

        assert client.post("/v1/auth/login", json={"friend_code": code1, "password": "wrongpass"}).status_code == 401
        assert client.post("/v1/auth/logout", headers={"Authorization": f"Bearer {tok1_b}"}).status_code == 200
        assert client.get("/v1/me", headers={"Authorization": f"Bearer {tok1_b}"}).status_code == 401

        assert client.delete("/v1/account", headers={"Authorization": f"Bearer {tok2}"}).status_code == 200
        assert client.get("/v1/me", headers={"Authorization": f"Bearer {tok2}"}).status_code == 401


def test_ws_quickplay_direct_results_dispute_and_leaderboard(tmp_path: Path) -> None:
    app = create_app(make_settings(tmp_path), start_udp=False)
    with TestClient(app) as client:
        code_a, tok_a = register_user(client, "MARIO")
        code_b, tok_b = register_user(client, "FALCO")
        code_c, tok_c = register_user(client, "LINK")

        # 1. Quick Play: build_id mismatch (C) must NOT pair with A; B with same build_id pairs with A.
        with (
            client.websocket_connect(f"/v1/ws?token={tok_a}&build_id=1001") as ws_a,
            client.websocket_connect(f"/v1/ws?token={tok_c}&build_id=9999") as ws_c,
            client.websocket_connect(f"/v1/ws?token={tok_b}&build_id=1001") as ws_b,
        ):
            assert ws_a.receive_json()["type"] == "welcome"
            assert ws_c.receive_json()["type"] == "welcome"
            assert ws_b.receive_json()["type"] == "welcome"

            ws_a.send_json({"type": "queue_join", "region": "au", "fkind": 0, "costume": 0})
            assert ws_a.receive_json()["type"] == "queued"

            ws_c.send_json({"type": "queue_join", "region": "au", "fkind": 5, "costume": 0})
            assert ws_c.receive_json()["type"] == "queued"

            ws_b.send_json({"type": "queue_join", "region": "au", "fkind": 29, "costume": 0})
            msg_a = ws_a.receive_json()
            msg_b = ws_b.receive_json()
            assert msg_a["type"] == "match_paired" and msg_b["type"] == "match_paired"
            assert msg_a["match_id"] == msg_b["match_id"]
            assert msg_a["session_token"] == msg_b["session_token"]
            assert {msg_a["slot"], msg_b["slot"]} == {0, 1}
            match_id = msg_a["match_id"]

            # 2. Direct friend-code pairing
            ws_a.send_json({"type": "direct_connect", "friend_code": code_b})
            assert ws_a.receive_json()["type"] == "direct_waiting"
            ws_b.send_json({"type": "direct_connect", "friend_code": code_a})
            d_a = ws_a.receive_json()
            d_b = ws_b.receive_json()
            assert d_a["type"] == "match_paired" and d_a["mode"] == "direct"
            assert d_b["match_id"] == d_a["match_id"]
            direct_match_id = d_a["match_id"]
            assert app.state.db.conn.execute("SELECT mode FROM matches WHERE id=?", (direct_match_id,)).fetchone()[0] == "friendly"

        # 3. Dual-client verified result -> leaderboard updated
        payload = {
            "winner_slot": 0,
            "end_reason": "stocks",
            "final_tick": 3600,
            "final_full_hash": "deadbeef",
            "stocks_p1": 2,
            "stocks_p2": 0,
        }
        r1 = client.post(f"/v1/matches/{match_id}/result", json=dict(payload, fkind=5),
                         headers={"Authorization": f"Bearer {tok_a}"})
        assert r1.status_code == 200 and r1.json()["status"] == "pending_opponent"
        r2 = client.post(f"/v1/matches/{match_id}/result", json=dict(payload, fkind=29),
                         headers={"Authorization": f"Bearer {tok_b}"})
        assert r2.status_code == 200 and r2.json()["status"] == "verified"

        # Queued in AU: the AU ladder moves, Global stays at 0-0 (separate ratings per region).
        lb = client.get("/v1/leaderboard?mode=unranked&region=au").json()["entries"]
        by_code = {e["friend_code"]: e for e in lb}
        glb = {e["friend_code"]: e for e in client.get("/v1/leaderboard?mode=unranked").json()["entries"]}
        assert glb[code_a]["wins"] == 0 and glb[code_a]["losses"] == 0
        assert lb[0]["friend_code"] == code_a and by_code[code_a]["wins"] == 1 and by_code[code_a]["losses"] == 0
        assert by_code[code_b]["wins"] == 0 and by_code[code_b]["losses"] == 1
        assert by_code[code_a]["rating"] > glb[code_c]["rating"] > by_code[code_b]["rating"]
        # Each player's main is the fighter they reported most; no reports yet is -1.
        assert (by_code[code_a]["main_fkind"], by_code[code_b]["main_fkind"], glb[code_c]["main_fkind"]) == (5, 29, -1)
        assert "Sloppi Leaderboard" in client.get("/leaderboard").text

        # 4. Mismatched hash/winner -> disputed (no rating change)
        client.post(f"/v1/matches/{direct_match_id}/result", json=payload, headers={"Authorization": f"Bearer {tok_a}"})
        bad_payload = dict(payload, final_full_hash="cafebabe")
        r_disp = client.post(
            f"/v1/matches/{direct_match_id}/result", json=bad_payload, headers={"Authorization": f"Bearer {tok_b}"}
        )
        assert r_disp.status_code == 200 and r_disp.json()["status"] == "disputed"


def test_friend_room_websocket_and_reports(tmp_path: Path) -> None:
    from contextlib import ExitStack

    app = create_app(make_settings(tmp_path), start_udp=False)
    with TestClient(app) as client, ExitStack() as stack:
        accounts = [register_user(client, tag) for tag in ("HOST", "ONE", "TWO", "OUT")]
        sockets = [stack.enter_context(client.websocket_connect(f"/v1/ws?token={tok}&build_id=17"))
                   for _, tok in accounts[:3]]
        for ws in sockets:
            assert ws.receive_json()["type"] == "welcome"
        for i, ws in enumerate(sockets):
            ws.send_json({"type": "room_join", "code": accounts[0][0]} if i else
                         {"type": "room_host", "max_players": 4})
            for slot, peer in enumerate(sockets[:i+1]):
                state = peer.receive_json()
                assert state["slot"] == slot and len(state["slots"]) == i+1
        sockets[1].send_json({"type": "queue_join"})
        assert sockets[1].receive_json()["type"] == "error"
        for i, ws in enumerate(sockets):
            ws.send_json({"type": "room_pick", "fkind": i, "costume": 0, "ready": True})
            for peer in sockets:
                assert peer.receive_json()["slots"][i]["ready"]
        sockets[0].send_json({"type": "room_start"})
        for ws in sockets:
            assert ws.receive_json()["started"]
            launch = ws.receive_json()
            assert launch["type"] == "room_launch"
        path = f"/v1/matches/{launch['match_id']}/result"
        payload = dict(winner_slot=2, stocks=[0, 0, 2], end_reason="stocks", final_tick=999, final_full_hash="feedface")
        for i in (3, 0, 1, 2):
            response = client.post(path, json=payload, headers={"Authorization": f"Bearer {accounts[i][1]}"})
            if i == 3:
                assert response.status_code == 403
            else:
                assert response.json()["status"] == ("verified" if i == 2 else "pending_opponent")
        for ws in sockets:
            assert ws.receive_json()["open"]
        sockets[0].close()
        for ws in sockets[1:]:
            assert ws.receive_json()["type"] == "room_closed"


def test_opt_in_uploads_enforced(tmp_path: Path) -> None:
    app = create_app(make_settings(tmp_path), start_udp=False)
    with TestClient(app) as client:
        _, tok = register_user(client, "KIRBY")
        headers = {"Authorization": f"Bearer {tok}"}

        # Default OFF -> 403 Forbidden
        r_denied = client.post("/v1/uploads/replay", files={"file": ("m.ssb64r", b"replay-bytes")}, headers=headers)
        assert r_denied.status_code == 403

        # Opt-in ON -> 200 OK and stored on disk
        seen = client.get("/v1/me", headers=headers).json()["opt_in_replays_id"]
        me = client.patch("/v1/me/privacy", json={"opt_in_replays": True, "opt_in_replays_id": seen}, headers=headers).json()
        allowed = headers | {"X-Sloppi-Permission": me["opt_in_replays_id"]}
        r_ok = client.post("/v1/uploads/replay", files={"file": ("m.ssb64r", b"replay-bytes")}, headers=allowed)
        assert r_ok.status_code == 200 and r_ok.json()["sha256"] == hashlib.sha256(b"replay-bytes").hexdigest()
        assert (tmp_path / "uploads" / "replay" / f"{r_ok.json()['upload_id']}.bin").read_bytes() == b"replay-bytes"

        # Debug still OFF -> 403
        assert client.post("/v1/uploads/debug", files={"file": ("d.log", b"log")}, headers=allowed).status_code == 403


def test_udp_rendezvous_and_relay_forwarding() -> None:
    async def scenario() -> None:
        loop = asyncio.get_running_loop()
        proto = SloppiUDPProtocol()
        transport, _ = await loop.create_datagram_endpoint(lambda: proto, local_addr=("127.0.0.1", 0))
        srv_addr = transport.get_extra_info("sockname")
        token = 0x1122334455667788
        proto.register_session(token)

        s0 = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        s1 = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        s0.bind(("127.0.0.1", 0))
        s1.bind(("127.0.0.1", 0))
        s0.settimeout(2.0)
        s1.settimeout(2.0)

        try:
            # Both peers send HELLO -> server replies PEER_INFO to both with each other's public endpoint
            s0.sendto(HELLO_STRUCT.pack(MAGIC, PKT_HELLO, 0, 7000, token, socket.inet_aton("192.168.1.10")), srv_addr)
            s1.sendto(HELLO_STRUCT.pack(MAGIC, PKT_HELLO, 1, 7001, token, socket.inet_aton("192.168.1.20")), srv_addr)
            await asyncio.sleep(0.05)

            d0, _ = s0.recvfrom(1024)
            d1, _ = s1.recvfrom(1024)
            m0, t0, peer_slot0, peer_port0, tok0, pub0, lan0, lport0 = PEER_INFO_STRUCT.unpack_from(d0)
            m1, t1, peer_slot1, peer_port1, tok1, pub1, lan1, lport1 = PEER_INFO_STRUCT.unpack_from(d1)
            assert m0 == MAGIC and t0 == PKT_PEER_INFO and peer_slot0 == 1 and peer_port0 == s1.getsockname()[1]
            assert m1 == MAGIC and t1 == PKT_PEER_INFO and peer_slot1 == 0 and peer_port1 == s0.getsockname()[1]
            assert tok0 == token and tok1 == token and lport0 == 7001 and lport1 == 7000

            # Relay fallback: s0 sends RELAY_DATA -> server forwards straight to s1
            payload = b"GEKKO_INPUT_FRAME_42"
            relay_pkt = RELAY_HDR_STRUCT.pack(MAGIC, PKT_RELAY_DATA, 0, 0, token) + payload
            s0.sendto(relay_pkt, srv_addr)
            await asyncio.sleep(0.05)

            forwarded, _ = s1.recvfrom(1024)
            assert forwarded[RELAY_HDR_STRUCT.size :] == payload
        finally:
            s0.close()
            s1.close()
            transport.close()

    asyncio.run(scenario())


def test_glicko2_reference_vector() -> None:
    """Verify Glicko-2 against Mark Glickman's 2013 paper example (Section 4)."""
    from sloppi_server.glicko2 import Glicko2Rating, rank_tier, update_rating

    player = Glicko2Rating(rating=1500.0, rd=200.0, volatility=0.06)
    outcomes = [
        (Glicko2Rating(rating=1400.0, rd=30.0), 1.0),
        (Glicko2Rating(rating=1550.0, rd=100.0), 0.0),
        (Glicko2Rating(rating=1700.0, rd=300.0), 0.0),
    ]
    updated = update_rating(player, outcomes, tau=0.5)
    assert abs(updated.rating - 1464.06) < 0.1
    assert abs(updated.rd - 151.52) < 0.1
    assert abs(updated.volatility - 0.05999) < 0.0002
    assert rank_tier(1500.0, 4) == "Unranked"
    assert rank_tier(1550.0, 5) == "Platinum"
    assert rank_tier(2150.0, 10) == "Grandmaster"


def test_tournament_bracket_lifecycle(tmp_path: Path) -> None:
    app = create_app(make_settings(tmp_path), start_udp=False)
    with TestClient(app) as client:
        users = []
        for tag in ("PONE", "PTWO", "PTHR"):
            r = client.post("/v1/auth/register", json={"tag": tag, "password": "password123"})
            assert r.status_code == 200
            users.append((r.json()["user"]["friend_code"], {"Authorization": f"Bearer {r.json()['access_token']}"}))

        # Create 4-player bracket (3 join -> 1 BYE auto-advances PTHR)
        cr = client.post("/v1/tournaments", json={"name": "Friday Smash", "max_players": 4}, headers=users[0][1])
        assert cr.status_code == 200
        tid = cr.json()["id"]

        assert client.post(f"/v1/tournaments/{tid}/join", headers=users[1][1]).status_code == 200
        assert client.post(f"/v1/tournaments/{tid}/join", headers=users[2][1]).status_code == 200

        st = client.post(f"/v1/tournaments/{tid}/start", headers=users[0][1])
        assert st.status_code == 200
        detail = st.json()
        assert detail["status"] == "active"
        # R1M1 is ready (PONE vs PTWO), R1M2 auto-completed via BYE for PTHR
        r1m1 = next(m for m in detail["matches"] if m["id"] == "R1M1")
        r1m2 = next(m for m in detail["matches"] if m["id"] == "R1M2")
        assert r1m1["status"] == "ready"
        assert r1m2["status"] == "complete" and r1m2["winner"] == users[2][0]

        # Report R1M1 winner -> Finals R2M1 becomes ready
        rep1 = client.post(
            f"/v1/tournaments/{tid}/report",
            json={"match_id": "R1M1", "winner_code": users[0][0]},
            headers=users[0][1],
        )
        assert rep1.status_code == 200
        r2m1 = next(m for m in rep1.json()["matches"] if m["id"] == "R2M1")
        assert r2m1["status"] == "ready"
        assert r2m1["p1"] == users[0][0] and r2m1["p2"] == users[2][0]

        # Report Finals winner -> Tournament completes with champion
        rep2 = client.post(
            f"/v1/tournaments/{tid}/report",
            json={"match_id": "R2M1", "winner_code": users[2][0]},
            headers=users[0][1],
        )
        assert rep2.status_code == 200
        assert rep2.json()["status"] == "complete"
        assert rep2.json()["champion"] == users[2][0]

