"""Token lookups must not fail while other threads use the same Database.

FastAPI runs sync routes and the sync require_user dependency on its thread pool, all sharing one sqlite3
connection. In a room every player posts the result at once; an unlocked shared connection let a valid token
resolve to None (401 "Invalid or expired token", seen in the room_4p E2E).
"""
import tempfile
import threading
import unittest
from pathlib import Path

from sloppi_server.db import Database


class SharedConnectionThreads(unittest.TestCase):
    def test_tokens_resolve_under_concurrent_writes(self):
        with tempfile.TemporaryDirectory() as d:
            db = Database(Path(d) / "t.db")
            users = [db.create_user(f"T{i}", "pw-123456") for i in range(8)]
            tokens = [db.issue_token(u["id"], 3600) for u in users]
            misses: list[int] = []
            stop = threading.Event()

            def reader(tok: str) -> None:
                for _ in range(400):
                    if db.resolve_token(tok) is None:
                        misses.append(1)

            def writer(uid: str) -> None:
                while not stop.is_set():
                    db.update_privacy(uid, True, None, db.get_user_by_id(uid)["opt_in_replays_id"])
                    db.issue_token(uid, 3600)

            writers = [threading.Thread(target=writer, args=(u["id"],)) for u in users[:4]]
            readers = [threading.Thread(target=reader, args=(t,)) for t in tokens]
            for t in writers + readers:
                t.start()
            for t in readers:
                t.join()
            stop.set()
            for t in writers:
                t.join()
            db.close()
            self.assertEqual(misses, [], f"{len(misses)} valid-token lookups returned None")


if __name__ == "__main__":
    unittest.main()
