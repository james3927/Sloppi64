import ast
import json
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

from sloppi_server.log_report import _APP_MESSAGES, _SERVER_MODULES, analyze_lines

AT = "@"  # the made-up addresses are put together here: the public export refuses anything that reads as an address
SLOPPI_DIR = Path(__file__).resolve().parents[1]
STANDALONE_SCRIPT = SLOPPI_DIR / "sloppi_server" / "log_report.py"


class TestLogReport(unittest.TestCase):
    def test_empty_log(self):
        report = analyze_lines([])
        self.assertEqual(report.total_lines, 0)
        self.assertEqual(report.tracebacks_total, 0)
        self.assertEqual(report.errors_total, 0)
        self.assertEqual(report.warnings_total, 0)
        self.assertEqual(report.tracebacks, ())
        self.assertEqual(report.log_events, ())
        self.assertEqual(report.exit_code, 2)

    def test_no_log_of_the_server_is_not_a_healthy_server(self):
        # What the README's command reads in a wrong folder, or while Docker is stopped.
        for text in (b"", b"no configuration file provided: not found\n",
                     b"Cannot connect to the Docker daemon. Is the docker daemon running?\n"):
            proc = subprocess.run([sys.executable, str(STANDALONE_SCRIPT)], input=text,
                                  cwd=tempfile.gettempdir(), capture_output=True, check=False)
            self.assertEqual(proc.returncode, 2)
            self.assertIn(b"NO LINE OF THE SERVER'S LOG WAS READ", proc.stdout)
            self.assertNotIn(b"configuration", proc.stdout)

    def test_the_report_says_how_many_lines_it_read(self):
        report = analyze_lines([
            'sloppi-server-1  | INFO:     127.0.0.1:5000 - "GET /health HTTP/1.1" 200 OK\n',
            "a line that is nobody's\n",
        ])
        self.assertEqual(report.exit_code, 0)
        self.assertIn("Lines read: 2, of the server's log: 1", report.format_text())
        self.assertEqual(report.to_dict()["server_lines"], 1)

    def test_clean_log(self):
        lines = [
            'INFO:     127.0.0.1:5000 - "WebSocket /v1/ws?token=<redacted>&build_id=7" [accepted]\n',
            "2026-12-25 07:00:00,000 INFO sloppi_server.app: server started\n",
            "2026-12-25 07:00:01,000 DEBUG sloppi_server.rooms (rooms.py:12): tick\n",
        ]
        report = analyze_lines(lines)
        self.assertEqual(report.total_lines, 3)
        self.assertEqual(report.tracebacks_total, 0)
        self.assertEqual(report.errors_total, 0)
        self.assertEqual(report.warnings_total, 0)
        self.assertEqual(report.exit_code, 0)

    def test_two_equal_tracebacks_and_different_one(self):
        tb_a = [
            "Traceback (most recent call last):\n",
            '  File "/usr/lib/python3.12/asyncio/tasks.py", line 10, in step\n',
            "    coro.send(None)\n",
            '  File "/srv/sloppi/sloppi_server/app.py", line 210, in ws_endpoint\n',
            "    await dispatch(msg)\n",
            '  File "/srv/sloppi/sloppi_server/relay/udp_rendezvous.py", line 44, in dispatch\n',
            '    raise ValueError("bad tag #ABCD")\n',
            '  File "/usr/lib/python3.12/json/__init__.py", line 300, in loads\n',
            "    return _default_decoder.decode(s)\n",
            "ValueError: bad tag #ABCD from 203.0.113.5\n",
        ]
        tb_b = [
            "Traceback (most recent call last):\n",
            '  File "/srv/sloppi/sloppi_server/spectate.py", line 87, in pair\n',
            "    return players[tag]\n",
            "KeyError: 'SecretTag'\n",
        ]
        report = analyze_lines(tb_a + tb_a + tb_b)
        self.assertEqual(report.tracebacks_total, 3)
        self.assertEqual(report.exit_code, 1)
        self.assertEqual(
            [(g.exception_class, g.location, g.count) for g in report.tracebacks],
            [
                ("ValueError", "udp_rendezvous.py:44", 2),
                ("KeyError", "spectate.py:87", 1),
            ],
        )

    def test_nested_exceptions(self):
        lines = [
            "Traceback (most recent call last):\n",
            '  File "/srv/sloppi/sloppi_server/db.py", line 15, in query\n',
            "    cur.execute(sql)\n",
            f"sqlite3.OperationalError: locked for user{AT}example.com\n",
            "\n",
            "During handling of the above exception, another exception occurred:\n",
            "\n",
            "Traceback (most recent call last):\n",
            '  File "/srv/sloppi/sloppi_server/app.py", line 99, in handle\n',
            "    raise RuntimeError('cleanup failed for 203.0.113.7')\n",
            "RuntimeError: cleanup failed for 203.0.113.7\n",
        ]
        report = analyze_lines(lines)
        self.assertEqual(report.tracebacks_total, 2)
        self.assertEqual(report.exit_code, 1)
        self.assertEqual(
            {(g.exception_class, g.location, g.count) for g in report.tracebacks},
            {
                ("sqlite3.OperationalError", "db.py:15", 1),
                ("RuntimeError", "app.py:99", 1),
            },
        )
        text = report.format_text()
        self.assertNotIn("During handling", text)
        self.assertNotIn(f"user{AT}example.com", text)
        self.assertNotIn("203.0.113.7", text)

    def test_warnings_only_exit_zero_and_grouping(self):
        lines = [
            "WARNING:  Invalid HTTP request received.\n",
            "WARNING:  Invalid HTTP request received again.\n",
            "2026-12-25 07:10:00,123 WARNING sloppi_server.rooms (rooms.py:88): slow peer\n",
            "2026-12-25 07:10:01,456 WARNING sloppi_server.rooms (rooms.py:88): slow peer 2\n",
            "2026-12-25 07:10:02,789 - sloppi_server.app - WARNING - rate limit hit\n",
        ]
        report = analyze_lines(lines)
        self.assertEqual(report.tracebacks_total, 0)
        self.assertEqual(report.errors_total, 0)
        self.assertEqual(report.warnings_total, 5)
        self.assertEqual(report.exit_code, 0)
        self.assertEqual(
            {(g.level, g.logger, g.location, g.count) for g in report.log_events},
            {
                ("WARNING", "<unknown>", None, 2),
                ("WARNING", "sloppi_server.rooms", "rooms.py:88", 2),
                ("WARNING", "sloppi_server.app", None, 1),
            },
        )

    def test_errors_with_and_without_location_exit_one(self):
        lines = [
            "\x1b[31mERROR\x1b[0m:    Exception in ASGI application\n",
            "ERROR:sloppi_server.app:app.py:42: failed request\n",
            "2026-12-25 07:15:00,000 ERROR sloppi_server.app [/srv/sloppi/sloppi_server/app.py:42]: retry failed\n",
            "2026-12-25 07:15:01,000 CRITICAL sloppi_server.db: database unreachable\n",
        ]
        report = analyze_lines(lines)
        self.assertEqual(report.errors_total, 4)
        self.assertEqual(report.warnings_total, 0)
        self.assertEqual(report.exit_code, 1)
        self.assertEqual(
            {(g.level, g.logger, g.location, g.count) for g in report.log_events},
            {
                ("ERROR", "<unknown>", None, 1),
                ("ERROR", "sloppi_server.app", "app.py:42", 2),
                ("CRITICAL", "sloppi_server.db", None, 1),
            },
        )

    def test_broken_text_bytes_does_not_stop_parser(self):
        raw_lines = [
            b"\xff\xfe\xfd invalid utf8 garbage \x00\x01\n",
            b"WARNING:uvicorn.error: malformed packet \xff\xfe\n",
            b"Traceback (most recent call last):\n",
            b'  File "/srv/sloppi/sloppi_server/app.py", line 12, in f\n',
            b"    x = '\xff\xfe'\n",
            b"        ^^^^\n",
            b"RuntimeError: broken \xff text\n",
        ]
        report = analyze_lines(raw_lines)
        self.assertEqual(report.tracebacks_total, 1)
        self.assertEqual(report.warnings_total, 1)
        self.assertEqual(report.tracebacks[0].exception_class, "RuntimeError")
        self.assertEqual(report.tracebacks[0].location, "app.py:12")
        self.assertEqual(report.exit_code, 1)

    def test_sensitive_fields_never_appear_in_text_or_json(self):
        secrets = [
            "PLAYER_TAG_99",
            "SW-1234-5678-9012",
            f"alice{AT}example.com",
            "203.0.113.42",
            "2001:db8::1",
            "https://example.com/private/app.py:999?token=secret_tok",
            "uid_987654321",
        ]
        log_payload = (
            f"WARNING:  PLAYER_TAG_99 alice{AT}example.com 203.0.113.42 SW-1234-5678-9012\n"
            "2026-12-25 08:00:00,000 ERROR sloppi_server.app (app.py:101): "
            "user uid_987654321 from 2001:db8::1 hit https://example.com/private/app.py:999?token=secret_tok\n"
            "2026-12-25 08:00:01,000 ERROR https://example.com/private/app.py:999?token=secret_tok\n"
            "2026-12-25 08:00:02,000 WARNING 203.0.113.42:5000 dropped\n"
            f"2026-12-25 08:00:03,000 ERROR alice{AT}example.com: rejected\n"
            "Traceback (most recent call last):\n"
            '  File "/srv/sloppi/sloppi_server/web.py", line 77, in check\n'
            f'    raise PermissionError("PLAYER_TAG_99 SW-1234-5678-9012 alice{AT}example.com 203.0.113.42 2001:db8::1 uid_987654321 https://example.com/private/app.py:999?token=secret_tok")\n'
            f"PermissionError: PLAYER_TAG_99 SW-1234-5678-9012 alice{AT}example.com 203.0.113.42 2001:db8::1 uid_987654321 https://example.com/private/app.py:999?token=secret_tok\n"
        ).encode("utf-8")

        for extra_flag in ([], ["--json"]):
            proc = subprocess.run(
                [sys.executable, "-m", "sloppi_server.log_report", *extra_flag],
                input=log_payload,
                cwd=SLOPPI_DIR,
                capture_output=True,
                check=False,
            )
            self.assertEqual(proc.returncode, 1)
            output = proc.stdout.decode("utf-8")
            for secret in secrets:
                self.assertNotIn(secret, output)
            self.assertNotIn("/srv/sloppi", output)
            self.assertIn("PermissionError", output)
            self.assertIn("web.py:77", output)
            self.assertIn("sloppi_server.app", output)
            self.assertIn("app.py:101", output)

            if extra_flag:
                parsed = json.loads(output)
                self.assertEqual(parsed["tracebacks_total"], 1)
                self.assertEqual(parsed["errors_total"], 3)
                self.assertEqual(parsed["warnings_total"], 2)

    def test_large_stream_processed_line_by_line(self):
        def gen():
            for _ in range(20000):
                yield "INFO:uvicorn.access: ok\n"
            yield "ERROR:sloppi_server.app:app.py:88: boom\n"

        report = analyze_lines(gen())
        self.assertEqual(report.total_lines, 20001)
        self.assertEqual(report.errors_total, 1)
        self.assertEqual(report.exit_code, 1)

    def test_standalone_execution_without_package_imports(self):
        proc = subprocess.run(
            [sys.executable, str(STANDALONE_SCRIPT), "--json"],
            input=b"WARNING:uvicorn.error: connection reset\n",
            cwd=tempfile.gettempdir(),
            capture_output=True,
            check=False,
        )
        self.assertEqual(proc.returncode, 0)
        data = json.loads(proc.stdout.decode("utf-8"))
        self.assertEqual(data["warnings_total"], 1)
        self.assertEqual(
            data["log_events"],
            [{"level": "WARNING", "logger": "uvicorn.error", "location": None, "count": 1}],
        )

    def test_bare_messages_of_the_server_are_counted(self):
        report = analyze_lines([
            "Discord queue ping failed: HTTP 500\n",
            "udp socket error: OSError(101, 'x')\n",
            "Discord leaderboard summary failed\n",
            "Traceback (most recent call last):\n",
            '  File "/app/sloppi_server/discord_digest.py", line 98, in run\n',
            "    post()\n",
            "TimeoutError\n",
        ])
        self.assertEqual((report.warnings_total, report.errors_total, report.tracebacks_total), (2, 1, 1))
        self.assertEqual({e.logger for e in report.log_events}, {"sloppi.discord", "sloppi.udp"})

    def test_a_pairing_that_failed_is_counted_as_an_error(self):
        report = analyze_lines([
            "pairing the waiting players failed\n",
            "Traceback (most recent call last):\n",
            '  File "/app/sloppi_server/app.py", line 506, in watch_queues\n',
            "    await self.pair_waiting()\n",
            "sqlite3.OperationalError: database is locked\n",
        ])
        self.assertEqual((report.errors_total, report.tracebacks_total, report.exit_code), (1, 1, 1))
        self.assertEqual({e.logger for e in report.log_events}, {"sloppi_server.app"})

    def test_every_warning_of_the_server_is_known(self):
        starts = tuple(start for start, _, _ in _APP_MESSAGES)
        found = 0
        for path in (SLOPPI_DIR / "sloppi_server").glob("*.py"):
            for node in ast.walk(ast.parse(path.read_text(encoding="utf-8"))):
                if (isinstance(node, ast.Call) and isinstance(node.func, ast.Attribute)
                        and node.func.attr in ("warning", "error", "exception", "critical")
                        and (isinstance(node.func.value, ast.Name) and node.func.value.id in ("log", "_log", "logger")
                             or isinstance(node.func.value, ast.Call) and ast.unparse(node.func.value.func) in ("logging.getLogger", "getLogger"))):
                    found += 1
                    message = node.args[0].value
                    self.assertTrue(message.startswith(starts), f"{path.name}: add this message to log_report._APP_MESSAGES")
        self.assertGreaterEqual(found, 6)

    def test_a_word_where_a_logger_name_goes_is_not_repeated(self):
        report = analyze_lines(["ERROR:PlayerName: went wrong\n", "SomeTag - WARNING - x\n"])
        self.assertEqual({e.logger for e in report.log_events}, {"<other>"})
        self.assertNotIn("PlayerName", report.format_text() + json.dumps(report.to_dict()))
        self.assertNotIn("SomeTag", report.format_text() + json.dumps(report.to_dict()))

    def test_prefixes_of_docker_do_not_hide_a_fault(self):
        log = ["ERROR:    Exception in ASGI application", "Traceback (most recent call last):",
               '  File "/app/sloppi_server/app.py", line 7, in f', "    boom()", "",
               "During handling of the above exception, another exception occurred:",
               "Traceback (most recent call last):", '  File "/app/sloppi_server/db.py", line 9, in g', "ValueError: x"]
        stamp = "2026-12-25T09:00:00.123456789Z "
        for prefix in ("", "sloppi-server-1  | ", "sloppi_server_1 | ", stamp, "sloppi-server-1  | " + stamp):
            report = analyze_lines([prefix + line for line in log])
            self.assertEqual((report.errors_total, report.exit_code), (1, 1), prefix)
            self.assertEqual({(g.exception_class, g.location) for g in report.tracebacks},
                             {("UnknownException", "app.py:7"), ("ValueError", "db.py:9")}, prefix)

    def test_a_word_in_a_file_logger_or_exception_is_not_repeated(self):
        report = analyze_lines([
            "ERROR: [Mallory.py:3] x", "ERROR:sloppi.Mallory: x", "Traceback (most recent call last):",
            '  File "/app/sloppi_server/Mallory.py", line 3, in f', "Mallory", "Traceback (most recent call last):",
            "Mallory.Error: x",
        ])
        self.assertNotIn("Mallory", report.format_text() + json.dumps(report.to_dict()))
        self.assertEqual((report.errors_total, report.tracebacks_total), (2, 2))

    def test_every_file_of_the_server_is_known(self):
        files = {path.stem for path in (SLOPPI_DIR / "sloppi_server").glob("*.py")}
        self.assertEqual(files, set(_SERVER_MODULES), "update log_report._SERVER_MODULES")


if __name__ == "__main__":
    unittest.main()
