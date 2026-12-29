"""Friend Code rooms, including durable N-player reports and per-slot UDP registration."""
import asyncio
import socket
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import AsyncMock, Mock

from sloppi_server.db import Database
from sloppi_server.spectate import SpectateHub
from sloppi_server.rooms import Rooms
from sloppi_server.udp_rendezvous import (
    HELLO_STRUCT, MAGIC, PEER_INFO_STRUCT, PKT_HELLO, PKT_RELAY_DATA, RELAY_HDR_STRUCT, ROOM_KEY, SloppiUDPProtocol,
)


class RoomTests(unittest.TestCase):
    def setUp(self):
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.db = Database(Path(directory.name) / "rooms.db")
        self.addCleanup(self.db.close)
        self.udp = SloppiUDPProtocol()
        self.udp.transport = Mock()
        self.clients = {}
        for uid in "abcde":
            user = dict(id=uid, tag=uid.upper(), friend_code=uid.upper() + "#123")
            self.clients[uid] = SimpleNamespace(user=user, build_id=1, exact_id=1, inbox=[])

        async def send(peer, msg):
            peer.inbox.append(msg)

        hub = SimpleNamespace(can_meet=lambda a, b: a.build_id == b.build_id, db=self.db, udp=self.udp, online=self.clients, by_code={}, send=send, leave_queues=Mock(),
                              outdated=lambda build_id: False, keep_apart=Mock(),
                              sets=SimpleNamespace(busy=lambda uid: False, joined={}),
                              settings=SimpleNamespace(public_udp_host="127.0.0.1", udp_port=7400),
                              mismatch_message=lambda build, other, base: base,
                              spectate=SpectateHub(AsyncMock()))
        self.rooms = Rooms(hub)

    def command(self, uid, action, **args):
        asyncio.run(self.rooms.message(uid, dict(type="room_" + action, **args)))
        return self.clients[uid].inbox[-1]

    def host(self, n):
        state = self.command("a", "host", max_players=n)
        self.assertEqual((state["code"], state["stage_kind"], state["max_players"]), ("A#123", 6, n))
        for uid in "bcd"[:n - 1]:
            state = self.command(uid, "join", code="a#123")
            self.assertEqual(state["type"], "room_state")
        return state

    def launch(self, n):
        self.host(n)
        self.command("a", "rules", stage_kind=49, stocks=3, minutes=2)
        for i, uid in enumerate("abcd"[:n]):
            self.command(uid, "pick", fkind=i, costume=i, ready=True, tap_jump_disabled=i % 2)
        return self.command("a", "start", shared_settings=[1, 2])

    def test_each_pair_of_a_bigger_room_gets_a_secret_of_its_own(self):
        for n in (2, 3, 4):
            self.setUp()
            self.launch(n)
            told = {}
            for i, uid in enumerate("abcd"[:n]):
                launch = next(m for m in self.clients[uid].inbox if m["type"] == "room_launch")
                if n == 2:  # only the other one has the session token, so it says who sent a packet
                    self.assertNotIn("pair_keys", launch)
                    continue
                told[i] = launch["pair_keys"]
                self.assertEqual((len(told[i]), told[i][i]), (n, "0"))
                self.assertNotIn(launch["session_token"], told[i])
            shared = []
            for i in told:
                for j in range(i + 1, n):
                    self.assertEqual(told[i][j], told[j][i])
                    shared.append(told[i][j])
            self.assertEqual((len(set(shared)), "0" in shared), (len(shared), False))

    def test_admission_compaction_and_close(self):
        for cap in (1, 5, "3"):
            self.assertEqual(self.command("a", "host", max_players=cap)["type"], "error")
        self.assertEqual(self.command("b", "join", code="a#123")["type"], "error")
        self.host(3)
        self.assertEqual(self.command("c", "host", max_players=2)["type"], "error")
        self.assertIn("full", self.command("d", "join", code="a#123")["message"])
        self.command("c", "pick", fkind=6, costume=2, ready=True)
        self.assertEqual(self.command("b", "leave")["type"], "room_closed")
        self.assertEqual(self.clients["c"].inbox[-1]["slot"], 1)
        self.clients["b"].build_id = 2
        self.assertIn("mismatch", self.command("b", "join", code="a#123")["message"])
        state = self.command("d", "join", code="A#123")
        self.assertEqual([(p["slot"], p["user_id"]) for p in state["slots"]], list(enumerate("acd")))
        self.assertEqual(state["slots"][1]["fkind"], 6)
        self.command("a", "leave")
        self.assertFalse(self.rooms.members)
        self.assertFalse(self.rooms.by_code)
        for uid in "cd":
            self.assertEqual(self.clients[uid].inbox[-1]["type"], "room_closed")

    def test_start_constraints(self):
        self.command("a", "host", max_players=4)
        self.command("a", "pick", fkind=1, costume=0, ready=True)
        self.assertEqual(self.command("a", "start")["type"], "error")
        self.command("b", "join", code="A#123")
        self.assertEqual(self.command("a", "start")["type"], "error")
        for uid, stage, stocks, minutes in [("a", 49, 0, 1), ("a", 49, 4, 9), ("a", -1, 4, 8), ("b", 16, 4, 8)]:
            self.assertEqual(self.command(uid, "rules", stage_kind=stage, stocks=stocks, minutes=minutes)["type"], "error")
        self.assertEqual(self.command("b", "pick", fkind=256, costume=0, ready=True)["type"], "error")
        self.command("b", "pick", fkind=2, costume=0, ready=True)
        self.assertEqual(self.command("b", "start")["type"], "error")
        launch = self.command("a", "start")
        self.assertEqual(launch["type"], "room_launch")
        self.assertEqual(self.command("c", "join", code="A#123")["type"], "error")
        self.assertEqual(self.command("a", "start")["type"], "error")
        self.assertEqual(self.command("b", "pick", fkind=3, costume=0, ready=True)["type"], "error")
        self.command("b", "leave")
        self.assertFalse(self.udp.sessions)
        self.assertTrue(self.clients["a"].inbox[-1]["open"])
        self.assertEqual(self.db.conn.execute("SELECT status FROM matches").fetchone()[0], "disconnected")

    def report(self, mid, uid, n, **changes):
        fields = dict(winner_slot=n-1, end_reason="stocks", final_tick=900, final_full_hash="deadbeef",
                      stocks=[0]*(n-1) + [2], stocks_p1=0, stocks_p2=0)
        result = self.db.submit_result(mid, uid, **(fields | changes))
        if "room_id" in result:
            asyncio.run(self.rooms.finished(uid, mid, result["status"]))
        return result["status"]

    def test_launch_results_and_rematch(self):
        for n in (2, 3, 4):
            with self.subTest(n=n):
                launch = self.launch(n)
                mid = launch["match_id"]
                players = "abcd"[:n]
                self.assertEqual((launch["stage_kind"], launch["stocks"], launch["minutes"]), (49, 3, 2))
                self.assertEqual([p["fkind"] for p in launch["slots"]], list(range(n)))
                keys = set()
                for i, uid in enumerate(players):
                    state, msg = self.clients[uid].inbox[-2:]
                    self.assertTrue(state["started"] and not state["open"])
                    self.assertEqual(msg["type"], "room_launch")
                    for key in ("session_token", "match_id", "rng_seed", "slots", "shared_settings", "room_id"):
                        self.assertEqual(msg[key], launch[key])
                    keys.add(msg["slot_key"])
                    self.assertEqual(msg["slot"], i)
                    self.assertEqual(msg["peers"], [j for j in range(n) if j != i])
                    self.assertEqual((msg["udp_host"], msg["udp_port"]), ("127.0.0.1", 7400))
                self.assertEqual(len(keys), n)
                with self.assertRaises(PermissionError):
                    self.report(mid, "e", n)
                with self.assertRaises(ValueError):
                    self.report(mid, "a", n, stocks=[1])
                with self.assertRaises(ValueError):
                    self.report(mid, "a", n, winner_slot=n)
                for uid in players[:-1]:
                    self.assertEqual(self.report(mid, uid, n), "pending_opponent")
                    self.assertEqual(self.report(mid, uid, n, winner_slot=0), "pending_opponent")
                self.assertEqual(self.report(mid, players[-1], n), "verified")
                row = self.db.conn.execute("SELECT * FROM matches WHERE id=?", (mid,)).fetchone()
                self.assertEqual((row["mode"], row["player_count"], row["winner_user_id"]), ("friendly", n, players[-1]))
                self.assertFalse(self.udp.sessions)
                for uid in players:
                    state = self.clients[uid].inbox[-1]
                    self.assertTrue(state["open"])
                    self.assertEqual(state["slots"], [dict(p, ready=False) for p in launch["slots"]])
                for i, uid in enumerate(players):
                    self.command(uid, "pick", fkind=i, costume=i, ready=True)
                second = self.command("a", "start")
                self.assertNotEqual(second["match_id"], mid)
                self.assertEqual(second["room_id"], launch["room_id"])
                self.assertEqual(self.report(mid, "a", n), "verified")
                self.assertIn(int(second["session_token"]), self.udp.sessions)
                for uid in players[:-1]:
                    self.report(second["match_id"], uid, n)
                change = {"stocks": [0]*n} if n == 3 else {"final_full_hash": "cafebabe"}
                self.assertEqual(self.report(second["match_id"], players[-1], n, **change), "desync")
                self.assertTrue(self.clients["a"].inbox[-1]["open"])
                self.assertEqual(self.db.conn.execute("SELECT COUNT(*) FROM ratings").fetchone()[0], 0)
                self.command("a", "leave")

    def test_rendezvous_and_relay_isolation(self):
        launch = self.launch(4)
        token = int(launch["session_token"])
        addresses = [("127.0.0.1", 9000+i) for i in range(5)]
        send = self.udp.transport.sendto
        for i, uid in enumerate("abcd"):
            hello = HELLO_STRUCT.pack(MAGIC, PKT_HELLO, i, 7000+i, token, socket.inet_aton("192.168.1.1"))
            key = int(self.clients[uid].inbox[-1]["slot_key"])
            self.udp.datagram_received(hello + ROOM_KEY.pack(key), addresses[i])
            self.udp.datagram_received(hello + ROOM_KEY.pack(0), addresses[4])
        self.assertEqual(send.call_count, 12)
        self.assertEqual({(dst, PEER_INFO_STRUCT.unpack(pkt)[2]) for ((pkt, dst), _) in send.call_args_list},
                         {(addresses[i], j) for i in range(4) for j in range(4) if i != j})
        send.reset_mock()
        packet = RELAY_HDR_STRUCT.pack(MAGIC, PKT_RELAY_DATA, 1, 3, token) + b"data"
        self.udp.datagram_received(packet, addresses[1])
        send.assert_called_once_with(packet, addresses[3])
        send.reset_mock()
        self.udp.register_session(token+1, (11, 22))
        for source, target, session, addr in [(1, 3, token, 4), (1, 3, token, 2), (4, 3, token, 4),
                                               (1, 4, token, 1), (1, 1, token, 1), (1, 0, token+1, 1)]:
            bad = RELAY_HDR_STRUCT.pack(MAGIC, PKT_RELAY_DATA, source, target, session) + b"bad"
            self.udp.datagram_received(bad, addresses[addr])
        self.command("a", "leave")
        self.udp.datagram_received(packet, addresses[1])
        send.assert_not_called()

    def test_disconnect_and_rehost_do_not_reuse_game(self):
        launch = self.launch(4)
        del self.clients["a"]
        asyncio.run(self.rooms.leave("a"))
        self.assertFalse(self.udp.sessions)
        self.assertFalse(self.rooms.members)
        for uid in "bcd":
            self.assertEqual(self.clients[uid].inbox[-1]["reason"], "host_left")
        state = self.command("b", "host", max_players=3)
        self.assertNotEqual(state["room_id"], launch["room_id"])
        self.assertEqual(self.report(launch["match_id"], "b", 4), "disconnected")
        self.assertEqual(self.clients["b"].inbox[-1], state)

    def test_tie_and_explicit_desync(self):
        for reason, expected in (("time", "verified"), ("desync", "desync")):
            mid = self.launch(3)["match_id"]
            for uid in "abc":
                status = self.report(mid, uid, 3, winner_slot=-1, end_reason=reason, stocks=[1, 1, 1])
            self.assertEqual(status, expected)
            self.assertIsNone(self.db.conn.execute("SELECT winner_user_id FROM matches WHERE id=?", (mid,)).fetchone()[0])
            self.command("a", "leave")
