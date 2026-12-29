"""Summarize faults from a sloppi_server log stream without retaining message text."""
from __future__ import annotations

import argparse
import builtins
from collections import Counter
from dataclasses import dataclass
import json
import re
import sys
from typing import BinaryIO, Iterable, TextIO

_ANSI_RE = re.compile(r"\x1b\[[0-9;?]*[A-Za-z]")
_TIMESTAMP_PREFIX_RE = re.compile(
    r"^(?:"
    r"\d{4}-\d{2}-\d{2}[T ]\d{2}:\d{2}:\d{2}(?:[.,]\d+)?(?:Z|[+-]\d{2}:?\d{2})?"
    r"|[A-Z][a-z]{2}\s+\d{1,2}\s+\d{2}:\d{2}:\d{2}\s+\S+(?:\s+\S+\[\d+\]:)?"
    r")\s+"
)
# What "docker compose logs" and "docker logs -t" put in front of every line, the indented lines of a traceback included.
_COMPOSE_PREFIX_RE = re.compile(r"^[A-Za-z0-9][A-Za-z0-9_.-]*[_-]\d+ *\| ?")
_DOCKER_TIME_RE = re.compile(r"^\d{4}-\d{2}-\d{2}T\d{2}:\d{2}:\d{2}\.\d{9}Z ?")
_TRACEBACK_START_RE = re.compile(
    r"^(?:\s|\|)*(?:\+\s+)?(?:Exception Group )?Traceback \(most recent call last\):\s*$"
)
_FRAME_RE = re.compile(r'^(?:\s|\|)*File "([^"]+)", line (\d+)(?:, in .*)?$')
_REPEAT_RE = re.compile(r"^\s*\[Previous line repeated \d+ more times\]\s*$")
_CHAIN_CONNECTOR_RE = re.compile(
    r"^(?:\s|\|)*(?:"
    r"During handling of the above exception, another exception occurred:"
    r"|The above exception was the direct cause of the following exception:"
    r")\s*$"
)
_EXC_LINE_RE = re.compile(
    r"^(?:\s|\|)*([A-Za-z_][A-Za-z0-9_]*(?:\.[A-Za-z_][A-Za-z0-9_]*)*)(?::\s*.*)?$"
)
_LOGGER_NAME_RE = re.compile(
    r"^[A-Za-z_][A-Za-z0-9_-]*(?:\.[A-Za-z_][A-Za-z0-9_-]*)*$"
)
_CODE_LOC_RE = re.compile(r"^(.+\.py):(\d+)$")

_LEVEL_TOKEN = r"(?:DEBUG|INFO|WARN|WARNING|ERROR|CRITICAL|FATAL)"
_LOG_LEVEL_LINE_RE = re.compile(rf"^(?:\[)?{_LEVEL_TOKEN}(?:\])?(?::|\s|$)")

_COLON_LEVEL_RE = re.compile(rf"^(?P<level>{_LEVEL_TOKEN}):(?P<after>.*)$")
_LEVEL_FIRST_RE = re.compile(
    rf"^(?:\[(?P<blevel>{_LEVEL_TOKEN})\]|(?P<plevel>{_LEVEL_TOKEN}))"
    r"(?:\s+-\s+|\s+)(?P<after>.*)$"
)
_LOGGER_DASH_LEVEL_RE = re.compile(
    r"^(?P<logger>[A-Za-z_][A-Za-z0-9_-]*(?:\.[A-Za-z_][A-Za-z0-9_-]*)*)"
    rf"\s+-\s+(?P<level>{_LEVEL_TOKEN})(?:\s+-\s+|\s*:?\s*)(?P<after>.*)$"
)
_LOGGER_SPACE_LEVEL_RE = re.compile(
    r"^(?:\[(?P<blogger>[^\]]+)\]|(?P<plogger>[A-Za-z_][A-Za-z0-9_-]*(?:\.[A-Za-z_][A-Za-z0-9_-]*)*))"
    r"(?:\s+(?:\[(?P<loc1>[^\]]+)\]|\((?P<loc2>[^)]+)\)))?"
    rf"\s+(?:\[(?P<blevel>{_LEVEL_TOKEN})\]|(?P<plevel>{_LEVEL_TOKEN}))"
    r"(?::|\s+-\s+|\s+)(?P<after>.*)$"
)

_HEADER_LOGGER_LOC_COLON_RE = re.compile(
    r"^(?P<logger>[A-Za-z_][A-Za-z0-9_-]*(?:\.[A-Za-z_][A-Za-z0-9_-]*)*)"
    r"(?:"
    r":(?:\[(?P<loc_b1>[^\]]+)\]|\((?P<loc_p1>[^)]+)\)|(?P<loc_bare1>[^\s:]+\.py:\d+))(?=:|\s|$)"
    r"|:(?!//)"
    r"|\s+(?:\[(?P<loc_b2>[^\]]+)\]|\((?P<loc_p2>[^)]+)\)|(?P<loc_bare2>[^\s:]+\.py:\d+))(?::|\s+-\s+|\s|$)"
    r"|\s+-\s+(?:(?:\[(?P<loc_b3>[^\]]+)\]|\((?P<loc_p3>[^)]+)\)|(?P<loc_bare3>[^\s:]+\.py:\d+))(?:\s+-\s+|\s*:|\s|$))?"
    r")"
)
_HEADER_BRACKET_LOGGER_RE = re.compile(r"^\[(?P<inner>[^\]]+)\](?::|\s+-\s+|\s|$)")
_HEADER_LOC_ONLY_RE = re.compile(
    r"^(?:\[(?P<loc_b>[^\]]+)\]|\((?P<loc_p>[^)]+)\)|(?P<loc_bare>[^\s:]+\.py:\d+))(?::|\s+-\s+|\s|$)"
)

_LEVEL_MAP = {
    "WARN": "WARNING",
    "WARNING": "WARNING",
    "ERROR": "ERROR",
    "CRITICAL": "CRITICAL",
    "FATAL": "CRITICAL",
}
_LEVEL_SORT_ORDER = {"CRITICAL": 0, "ERROR": 1, "WARNING": 2}
_LEVEL_NAMES = {"DEBUG", "INFO", "WARN", "WARNING", "ERROR", "CRITICAL", "FATAL"}
# The server's own loggers have no handler, so Python prints their warnings and errors as the bare message: no level, no name.
# test_log_report.py fails when the server logs a warning or an error that is not in this list.
_APP_MESSAGES = (
    ("Discord queue ping failed", "WARNING", "sloppi.discord"),
    ("Discord leaderboard summary failed", "ERROR", "sloppi.discord"),
    ("udp socket error", "WARNING", "sloppi.udp"),
    ("udp hello from", "WARNING", "sloppi.udp"),
    ("pairing the waiting players failed", "ERROR", "sloppi_server.app"),
)
# A file, a logger and an exception class are read out of the line, so any other word there could be somebody's text.
# Only known ones are repeated. test_log_report.py fails when a file of the server is missing here.
_SERVER_MODULES = frozenset((
    "__init__ app bracket config day_report db discord_digest discord_ping glicko2 live log_report prepare_backup replays "
    "reset_leaderboard rooms spectate startgg startgg_play startgg_routes startgg_sets telemetry tournaments "
    "udp_rendezvous web"
).split())
_KNOWN_LOGGERS = frozenset((
    "sloppi", "sloppi_server", "sloppi.discord", "sloppi.udp", "uvicorn", "uvicorn.error", "uvicorn.access",
    "uvicorn.asgi", "asyncio", "websockets", "websockets.server", "websockets.client",
)) | {f"sloppi_server.{name}" for name in _SERVER_MODULES}
_EXCEPTION_PACKAGES = frozenset((
    "anyio asyncio concurrent cryptography fastapi httpcore httpx json pydantic pydantic_core sloppi_server socket "
    "sqlite3 ssl starlette uvicorn websockets"
).split())
_OTHER_LOGGER = "<other>"
_EXTERNAL_LOCATION = "<external>"
_UNKNOWN_LOGGER = "<unknown>"
_UNKNOWN_EXCEPTION = "UnknownException"


@dataclass(frozen=True)
class TracebackGroup:
    """Count of tracebacks sharing an exception class and last sloppi_server location."""

    exception_class: str
    location: str | None
    count: int


@dataclass(frozen=True)
class LogEventGroup:
    """Count of error/warning lines grouped by level, logger, and optional code location."""

    level: str
    logger: str
    location: str | None
    count: int


@dataclass(frozen=True)
class LogReport:
    """Aggregated privacy-preserving fault summary for a server log."""

    total_lines: int
    tracebacks: tuple[TracebackGroup, ...]
    log_events: tuple[LogEventGroup, ...] = ()
    # Lines in the server's own form: a level, or the start of a traceback. Docker's own messages have neither.
    server_lines: int = 0

    @property
    def tracebacks_total(self) -> int:
        return sum(item.count for item in self.tracebacks)

    @property
    def errors_total(self) -> int:
        return sum(item.count for item in self.log_events if item.level in ("ERROR", "CRITICAL"))

    @property
    def warnings_total(self) -> int:
        return sum(item.count for item in self.log_events if item.level == "WARNING")

    @property
    def has_faults(self) -> bool:
        return self.tracebacks_total > 0 or self.errors_total > 0

    @property
    def exit_code(self) -> int:
        if self.has_faults:
            return 1
        # Nothing to judge is not a healthy server: a wrong folder or a stopped Docker reads like this.
        return 0 if self.server_lines else 2

    def to_dict(self) -> dict[str, object]:
        return {
            "total_lines": self.total_lines,
            "server_lines": self.server_lines,
            "tracebacks_total": self.tracebacks_total,
            "errors_total": self.errors_total,
            "warnings_total": self.warnings_total,
            "tracebacks": [
                {
                    "exception_class": item.exception_class,
                    "location": item.location,
                    "count": item.count,
                }
                for item in self.tracebacks
            ],
            "log_events": [
                {
                    "level": item.level,
                    "logger": item.logger,
                    "location": item.location,
                    "count": item.count,
                }
                for item in self.log_events
            ],
        }

    def format_text(self) -> str:
        lines = [f"Tracebacks: {self.tracebacks_total}"]
        if not self.tracebacks:
            lines.append("  (none)")
        else:
            for item in self.tracebacks:
                loc = item.location if item.location is not None else _EXTERNAL_LOCATION
                lines.append(f"  {item.count}x {item.exception_class} @ {loc}")

        lines.append("")
        lines.append(
            f"Errors and warnings: {self.errors_total} error(s), {self.warnings_total} warning(s)"
        )
        if not self.log_events:
            lines.append("  (none)")
        else:
            for item in self.log_events:
                suffix = f" @ {item.location}" if item.location is not None else ""
                lines.append(f"  {item.count}x {item.level} {item.logger}{suffix}")

        lines.append("")
        lines.append(f"Lines read: {self.total_lines}, of the server's log: {self.server_lines}")
        if not self.server_lines:
            lines.append("NO LINE OF THE SERVER'S LOG WAS READ: this report says nothing about the server.")
        return "\n".join(lines)


def _clean_line(raw: str | bytes) -> str:
    if isinstance(raw, bytes):
        text = raw.decode("utf-8", errors="replace")
    else:
        text = raw
    text = text.rstrip("\r\n")
    if "\x1b" in text:
        text = _ANSI_RE.sub("", text)
    return _DOCKER_TIME_RE.sub("", _COMPOSE_PREFIX_RE.sub("", text, count=1), count=1)


def _strip_timestamp(line: str) -> str:
    return _TIMESTAMP_PREFIX_RE.sub("", line, count=1)


def _extract_sloppi_location(raw_path: str, lineno: str) -> str | None:
    parts = [part for part in raw_path.replace("\\", "/").split("/") if part]
    if len(parts) < 2 or "sloppi_server" not in parts[:-1]:
        return None
    return _server_location(parts[-1], lineno)


def _server_location(filename: str, lineno: str) -> str | None:
    name, dot, ending = filename.rpartition(".")
    return f"{filename}:{lineno}" if dot and ending == "py" and name in _SERVER_MODULES else None


def _exception_class(name: str) -> str:
    package, dot, _ = name.partition(".")
    if dot:
        return name if package in _EXCEPTION_PACKAGES else _UNKNOWN_EXCEPTION
    found = getattr(builtins, name, None)
    return name if isinstance(found, type) and issubclass(found, BaseException) else _UNKNOWN_EXCEPTION


def _extract_code_location(token: str | None) -> str | None:
    if not token:
        return None
    cleaned = token.strip()
    if (cleaned.startswith("(") and cleaned.endswith(")")) or (
        cleaned.startswith("[") and cleaned.endswith("]")
    ):
        cleaned = cleaned[1:-1].strip()
    match = _CODE_LOC_RE.match(cleaned)
    if not match:
        return None
    raw_path, lineno = match.group(1), match.group(2)
    if "://" in raw_path:
        return None
    return _server_location(raw_path.replace("\\", "/").split("/")[-1], lineno)


def _valid_logger(candidate: str | None) -> str | None:
    if not candidate:
        return None
    name = candidate.strip()
    if name.upper() in _LEVEL_NAMES:
        return None
    if not _LOGGER_NAME_RE.match(name):
        return None
    return name


def _parse_logger_and_loc(after: str, allow_bare_logger_colon: bool) -> tuple[str, str | None]:
    stripped = after.lstrip()
    if not stripped:
        return _UNKNOWN_LOGGER, None

    bracket_match = _HEADER_BRACKET_LOGGER_RE.match(stripped)
    if bracket_match:
        inner = bracket_match.group("inner").strip()
        loc_only = _extract_code_location(inner)
        if loc_only is not None:
            rem = stripped[bracket_match.end() :].lstrip()
            rem_match = _HEADER_LOGGER_LOC_COLON_RE.match(rem)
            if rem_match and _valid_logger(rem_match.group("logger")):
                return rem_match.group("logger"), loc_only
            return _UNKNOWN_LOGGER, loc_only
        if ":" in inner:
            maybe_logger, maybe_loc = inner.split(":", 1)
            logger = _valid_logger(maybe_logger)
            loc = _extract_code_location(maybe_loc)
            if logger and loc:
                return logger, loc
        logger = _valid_logger(inner)
        if logger:
            rem = stripped[bracket_match.end() :].lstrip()
            loc_match = _HEADER_LOC_ONLY_RE.match(rem)
            loc = None
            if loc_match:
                loc = _extract_code_location(
                    loc_match.group("loc_b")
                    or loc_match.group("loc_p")
                    or loc_match.group("loc_bare")
                )
            return logger, loc

    if allow_bare_logger_colon:
        lm = _HEADER_LOGGER_LOC_COLON_RE.match(stripped)
        if lm:
            logger = _valid_logger(lm.group("logger"))
            if logger:
                loc_token = (
                    lm.group("loc_b1")
                    or lm.group("loc_p1")
                    or lm.group("loc_bare1")
                    or lm.group("loc_b2")
                    or lm.group("loc_p2")
                    or lm.group("loc_bare2")
                    or lm.group("loc_b3")
                    or lm.group("loc_p3")
                    or lm.group("loc_bare3")
                )
                return logger, _extract_code_location(loc_token)

    loc_match = _HEADER_LOC_ONLY_RE.match(stripped)
    if loc_match:
        loc = _extract_code_location(
            loc_match.group("loc_b")
            or loc_match.group("loc_p")
            or loc_match.group("loc_bare")
        )
        if loc is not None:
            return _UNKNOWN_LOGGER, loc

    return _UNKNOWN_LOGGER, None


def _parse_log_event(line: str) -> tuple[str, str, str | None] | None:
    rest = _strip_timestamp(line).lstrip()
    for start, level, logger in _APP_MESSAGES:
        if rest.startswith(start):
            return level, logger, None
    if rest.startswith("- "):
        rest = rest[2:].lstrip()
    if not rest:
        return None

    colon_match = _COLON_LEVEL_RE.match(rest)
    if colon_match:
        norm_level = _LEVEL_MAP.get(colon_match.group("level"))
        if norm_level is None:
            return None
        after = colon_match.group("after")
        if not after or after[0].isspace():
            loc_match = _HEADER_LOC_ONLY_RE.match(after.lstrip())
            loc = None
            if loc_match and (loc_match.group("loc_b") or loc_match.group("loc_p")):
                loc = _extract_code_location(
                    loc_match.group("loc_b") or loc_match.group("loc_p")
                )
            return norm_level, _UNKNOWN_LOGGER, loc
        logger, loc = _parse_logger_and_loc(after, allow_bare_logger_colon=True)
        return norm_level, logger, loc

    first_match = _LEVEL_FIRST_RE.match(rest)
    if first_match:
        raw_level = first_match.group("blevel") or first_match.group("plevel")
        norm_level = _LEVEL_MAP.get(raw_level)
        if norm_level is None:
            return None
        logger, loc = _parse_logger_and_loc(
            first_match.group("after"),
            allow_bare_logger_colon=True,
        )
        return norm_level, logger, loc

    dash_match = _LOGGER_DASH_LEVEL_RE.match(rest)
    if dash_match:
        norm_level = _LEVEL_MAP.get(dash_match.group("level"))
        if norm_level is None:
            return None
        logger = _valid_logger(dash_match.group("logger")) or _UNKNOWN_LOGGER
        loc_match = _HEADER_LOC_ONLY_RE.match(dash_match.group("after").lstrip())
        loc = None
        if loc_match:
            loc = _extract_code_location(
                loc_match.group("loc_b")
                or loc_match.group("loc_p")
                or loc_match.group("loc_bare")
            )
        return norm_level, logger, loc

    space_match = _LOGGER_SPACE_LEVEL_RE.match(rest)
    if space_match:
        raw_level = space_match.group("blevel") or space_match.group("plevel")
        norm_level = _LEVEL_MAP.get(raw_level)
        if norm_level is None:
            return None
        logger = (
            _valid_logger(space_match.group("blogger") or space_match.group("plogger"))
            or _UNKNOWN_LOGGER
        )
        loc = _extract_code_location(
            space_match.group("loc1") or space_match.group("loc2")
        )
        if loc is None:
            loc_match = _HEADER_LOC_ONLY_RE.match(space_match.group("after").lstrip())
            if loc_match:
                loc = _extract_code_location(
                    loc_match.group("loc_b")
                    or loc_match.group("loc_p")
                    or loc_match.group("loc_bare")
                )
        return norm_level, logger, loc

    return None


def _is_traceback_start(line: str) -> bool:
    stripped = _strip_timestamp(line)
    return bool(_TRACEBACK_START_RE.match(stripped))


def _looks_like_log_header(line: str) -> bool:
    if _TIMESTAMP_PREFIX_RE.match(line):
        return True
    return bool(_LOG_LEVEL_LINE_RE.match(line))


def analyze_lines(lines: Iterable[str | bytes]) -> LogReport:
    """Parse log lines incrementally and return aggregated fault counts."""
    total_lines = 0
    server_lines = 0
    traceback_counts: Counter[tuple[str, str | None]] = Counter()
    event_counts: Counter[tuple[str, str, str | None]] = Counter()

    in_traceback = False
    seen_frame = False
    last_sloppi_loc: str | None = None

    def finish_traceback(exc_class: str) -> None:
        nonlocal in_traceback, seen_frame, last_sloppi_loc
        exc_class = _exception_class(exc_class)
        traceback_counts[(exc_class, last_sloppi_loc)] += 1
        in_traceback = False
        seen_frame = False
        last_sloppi_loc = None

    for raw in lines:
        total_lines += 1
        line = _clean_line(raw)

        if _is_traceback_start(line):
            server_lines += 1
            if in_traceback:
                finish_traceback(_UNKNOWN_EXCEPTION)
            in_traceback = True
            seen_frame = False
            last_sloppi_loc = None
            continue

        if in_traceback:
            frame_match = _FRAME_RE.match(line)
            if frame_match:
                seen_frame = True
                loc = _extract_sloppi_location(frame_match.group(1), frame_match.group(2))
                if loc is not None:
                    last_sloppi_loc = loc
                continue

            if _REPEAT_RE.match(line):
                continue

            stripped = line.strip()
            if not stripped:
                continue

            # Source lines and Python 3.11+ caret lines are indented; wait for the
            # unindented exception class line.
            if line[0] in (" ", "\t") or line.lstrip().startswith("|"):
                continue

            if _CHAIN_CONNECTOR_RE.match(line):
                finish_traceback(_UNKNOWN_EXCEPTION)
                continue

            if _looks_like_log_header(line):
                finish_traceback(_UNKNOWN_EXCEPTION)
                # Fall through to check whether this new line is an error/warning event.
            else:
                exc_match = _EXC_LINE_RE.match(line)
                if exc_match and seen_frame:
                    finish_traceback(exc_match.group(1))
                    continue
                if exc_match and not seen_frame:
                    finish_traceback(exc_match.group(1))
                    continue
                finish_traceback(_UNKNOWN_EXCEPTION)
                continue

        # Ignore chain connectors between nested tracebacks without emitting anything.
        if _CHAIN_CONNECTOR_RE.match(line):
            continue

        event = _parse_log_event(line)
        if event is not None or _LOG_LEVEL_LINE_RE.match(_strip_timestamp(line)):
            server_lines += 1
        if event is not None:
            level, logger, location = event
            if logger != _UNKNOWN_LOGGER and logger not in _KNOWN_LOGGERS:
                logger = _OTHER_LOGGER
            event_counts[(level, logger, location)] += 1

    if in_traceback:
        finish_traceback(_UNKNOWN_EXCEPTION)

    sorted_tracebacks = tuple(
        TracebackGroup(exception_class=exc_cls, location=loc, count=count)
        for (exc_cls, loc), count in sorted(
            traceback_counts.items(),
            key=lambda kv: (-kv[1], kv[0][0], kv[0][1] or ""),
        )
    )
    sorted_events = tuple(
        LogEventGroup(level=level, logger=logger, location=loc, count=count)
        for (level, logger, loc), count in sorted(
            event_counts.items(),
            key=lambda kv: (
                -kv[1],
                _LEVEL_SORT_ORDER.get(kv[0][0], 99),
                kv[0][1],
                kv[0][2] or "",
            ),
        )
    )
    return LogReport(
        total_lines=total_lines,
        tracebacks=sorted_tracebacks,
        log_events=sorted_events,
        server_lines=server_lines,
    )


def _iter_stdin_lines(stream: BinaryIO | TextIO | None = None) -> Iterable[str | bytes]:
    if stream is None:
        buf = getattr(sys.stdin, "buffer", None)
        if buf is not None:
            return buf
        return sys.stdin
    buf = getattr(stream, "buffer", None)
    if buf is not None:
        return buf
    return stream


def main(argv: list[str] | None = None, stdin: BinaryIO | TextIO | None = None) -> int:
    parser = argparse.ArgumentParser(
        prog="log_report",
        description="Count tracebacks, errors, and warnings in server logs without message text.",
    )
    parser.add_argument(
        "--json",
        action="store_true",
        dest="as_json",
        help="Emit report as JSON.",
    )
    args = parser.parse_args(argv)

    report = analyze_lines(_iter_stdin_lines(stdin))
    if args.as_json:
        print(json.dumps(report.to_dict(), indent=2, sort_keys=False))
    else:
        print(report.format_text())
    return report.exit_code


if __name__ == "__main__":
    raise SystemExit(main())
