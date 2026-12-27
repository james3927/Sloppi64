"""Quick Play lobbies: a paired couple stays together, keeps picks between games, and plays rated two-player rows."""
import asyncio
import socket
import unittest

from sloppi_server.app import QueueEntry
from sloppi_server.udp_rendezvous import HELLO_STRUCT, MAGIC, PKT_HELLO, PKT_RELAY_DATA, RELAY_HDR_STRUCT, ROOM_KEY
from tests import test_rooms


class QuickLobbyTests(unittest.TestCase):
    command = test_rooms.RoomTests.command

    def setUp(self):
        test_rooms.RoomTests.setUp(self)
        with self.db.conn:  # Ratings reference real users.
            self.db.conn.executemany(
                "INSERT INTO users (id, tag, discr, friend_code, password_hash, created_at) VALUES (?, ?, 1, ?, 'x', 0)",
                [(uid, uid.upper(), uid.upper() + "#123") for uid in "ab"])

    def open(self, mode, stages=(None, None)):
        entries = [QueueEntry(uid, 1, 1, "default", fkind, 0, 0, stage, True)
                   for uid, fkind, stage in (("a", 3, stages[0]), ("b", 5, stages[1]))]
        asyncio.run(self.rooms.open_quick(mode, entries))
        return self.clients["b"].inbox[-1]

    def ready_both(self, **pick):
        self.command("a", "pick", fkind=3, costume=0, ready=True, **pick)
        return self.command("b", "pick", fkind=5, costume=1, ready=True)

    def report(self, mid, uid, winner=0):
        result = self.db.submit_result(mid, uid, winner_slot=winner, end_reason="stocks", final_tick=900,
                                       final_full_hash="deadbeef", stocks_p1=2, stocks_p2=0)
        self.assertNotIn("room_id", result)
        asyncio.run(self.rooms.quick_finished(mid, result["status"]))
        return result["status"]

    def test_ranked_lobby_plays_rated_games_and_keeps_picks(self):
        state = self.open("ranked")
        self.assertEqual((state["type"], state["mode"], state["stage_kind"], state["code"]),
                         ("room_state", "ranked", 6, ""))
        self.assertEqual([s["fkind"] for s in state["slots"]], [3, 5])
        self.assertNotIn("", self.rooms.by_code)
        self.assertEqual(self.command("a", "rules", stage_kind=49, stocks=3, minutes=2)["type"], "error")
        self.assertEqual(self.command("a", "start", shared_settings=[])["type"], "error")

        for game in range(2):
            launch = self.ready_both()
            self.assertEqual((launch["type"], launch["mode"], launch["stage_kind"], launch["shared_settings"]),
                             ("room_launch", "ranked", 6, []))
            row = self.db.conn.execute("SELECT mode, ranked, room_id FROM matches WHERE id=?",
                                       (launch["match_id"],)).fetchone()
            self.assertEqual(tuple(row), ("ranked", 1, None))
            self.assertEqual(self.report(launch["match_id"], "a"), "pending_opponent")
            self.assertEqual(self.report(launch["match_id"], "b"), "verified")
            state = self.clients["a"].inbox[-1]
            self.assertEqual((state["type"], state["open"], state["last_result"]), ("room_state", True, "verified"))
            self.assertEqual([(s["fkind"], s["ready"]) for s in state["slots"]], [(3, False), (5, False)])
        wins = self.db.conn.execute("SELECT wins FROM ratings WHERE user_id='a' AND mode='ranked'").fetchone()[0]
        self.assertEqual(wins, 2)

    def test_unranked_lobby_uses_one_of_the_two_stage_picks(self):
        state = self.open("unranked", (49, 16))
        self.assertEqual([s["stage_pick"] for s in state["slots"]], [49, 16])
        self.assertEqual(self.command("a", "pick", fkind=3, costume=0, ready=False, stage_kind=7)["type"], "error")
        launch = self.ready_both(stage_kind=16)
        self.assertEqual((launch["mode"], launch["stage_kind"]), ("unranked", 16))
        row = self.db.conn.execute("SELECT ranked FROM matches WHERE id=?", (launch["match_id"],)).fetchone()
        self.assertEqual(row[0], 0)

    def status(self, mid):
        return self.db.conn.execute("SELECT status FROM matches WHERE id=?", (mid,)).fetchone()[0]

    def test_passing_on_a_slow_connection_counts_for_nobody_and_keeps_the_two_apart(self):
        self.open("ranked")
        launch = self.ready_both()
        mid = launch["match_id"]
        asyncio.run(self.rooms.message("a", dict(type="room_leave", declined=mid)))
        self.assertEqual(self.clients["a"].inbox[-1]["reason"], "left")
        self.assertEqual(self.clients["b"].inbox[-1]["reason"], "declined")
        self.assertEqual(self.status(mid), "declined")
        self.assertEqual(self.rooms.members, {})
        self.assertEqual(self.rooms.by_match, {})
        self.assertNotIn(int(launch["session_token"]), self.udp.sessions)
        self.assertEqual(sorted(self.rooms.hub.keep_apart.call_args.args), ["a", "b"])
        # A report afterwards changes nothing: there is no rating to win.
        result = self.db.submit_result(mid, "b", winner_slot=1, end_reason="disconnect", final_tick=1,
                                       final_full_hash="deadbeef", stocks_p1=0, stocks_p2=4)
        self.assertEqual(result["status"], "declined")
        self.assertIsNone(self.db.conn.execute("SELECT winner_user_id FROM matches WHERE id=?", (mid,)).fetchone()[0])

    def test_no_passing_once_the_game_runs(self):
        for late, data in ((True, False), (False, True)):
            self.open("ranked")
            mid = self.ready_both()["match_id"]
            if late:
                self.rooms.members["a"].started -= 3600
            if data:
                self.rooms.hub.spectate.live[mid].first_data = 1.0
            asyncio.run(self.rooms.message("a", dict(type="room_leave", declined=mid)))
            # An ordinary leave: the row waits for the other player's report.
            self.assertEqual(self.status(mid), "active")
            self.assertEqual(self.clients["b"].inbox[-1]["reason"], "opponent_left")
        self.rooms.hub.keep_apart.assert_not_called()

    def test_leaving_closes_the_lobby_for_both(self):
        self.open("ranked")
        launch = self.ready_both()
        asyncio.run(self.rooms.leave("a"))
        self.assertEqual(self.clients["a"].inbox[-1], dict(type="room_closed", room_id=launch["room_id"], reason="left"))
        self.assertEqual(self.clients["b"].inbox[-1]["reason"], "opponent_left")
        self.assertEqual(self.rooms.members, {})
        self.assertEqual(self.rooms.by_match, {})
        self.assertNotIn(int(launch["session_token"]), self.udp.sessions)
        # The row stays active so the remaining player's own report settles it.
        status = self.db.conn.execute("SELECT status FROM matches WHERE id=?", (launch["match_id"],)).fetchone()[0]
        self.assertEqual(status, "active")

    def relay_reaches_b(self, token):
        """P1 sends one relayed packet; True when it is forwarded to P2."""
        packet = RELAY_HDR_STRUCT.pack(MAGIC, PKT_RELAY_DATA, 0, 1, token) + b"input"
        self.udp.transport.sendto.reset_mock()
        self.udp.datagram_received(packet, ("127.0.0.1", 9000))
        return self.udp.transport.sendto.call_args_list == [((packet, ("127.0.0.1", 9001)),)]

    def play_relayed_game(self):
        launch = self.ready_both()
        token = int(launch["session_token"])
        for slot, uid in enumerate("ab"):
            hello = HELLO_STRUCT.pack(MAGIC, PKT_HELLO, slot, 7000 + slot, token, socket.inet_aton("192.168.1.1"))
            key = int(self.clients[uid].inbox[-1]["slot_key"])
            self.udp.datagram_received(hello + ROOM_KEY.pack(key), ("127.0.0.1", 9000 + slot))
        self.assertTrue(self.relay_reaches_b(token))
        self.report(launch["match_id"], "a")
        self.assertEqual(self.report(launch["match_id"], "b"), "verified")
        return token

    def test_relay_stays_up_after_the_result_until_the_next_game_or_a_leave(self):
        self.open("ranked")
        first = self.play_relayed_game()
        self.assertTrue(self.relay_reaches_b(first))  # results screen, character select and rematches use it
        second = self.play_relayed_game()
        self.assertFalse(self.relay_reaches_b(first))
        self.assertTrue(self.relay_reaches_b(second))
        asyncio.run(self.rooms.leave("b"))
        self.assertFalse(self.relay_reaches_b(second))
        self.assertEqual(self.udp.sessions, {})

    def test_a_relay_in_use_outlives_the_hourly_prune(self):
        self.open("ranked")
        token = self.play_relayed_game()
        self.udp.sessions[token].created_at -= 7200
        self.udp.register_session(99)
        self.assertTrue(self.relay_reaches_b(token))
        for peer in self.udp.sessions[token].peers.values():
            peer.last_seen -= 7200
        self.udp.register_session(100)
        self.assertNotIn(token, self.udp.sessions)


if __name__ == "__main__":
    unittest.main()
