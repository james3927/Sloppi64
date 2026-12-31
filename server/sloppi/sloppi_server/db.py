"""SQLite persistence + Argon2id/scrypt password hashing + friend codes + match reconciliation."""
from __future__ import annotations

import hashlib
import hmac
import json
import os
import re
import secrets
import sqlite3
import threading
import time
import uuid
from pathlib import Path
from typing import Any

from .bracket import SCHEMA as BRACKET_SCHEMA
from .glicko2 import Glicko2Rating, rank_tier, update_rating
from .startgg_sets import finish_game

try:
    from argon2 import PasswordHasher  # type: ignore
    from argon2.exceptions import VerifyMismatchError  # type: ignore
    _ARGON2 = PasswordHasher(time_cost=3, memory_cost=65536, parallelism=1)
except ImportError:
    _ARGON2 = None
    VerifyMismatchError = Exception  # type: ignore


TAG_RE = re.compile(r"^[A-Za-z0-9]{2,8}$")
# The account u lets the server owner watch the replays that it has uploaded since u.owner_view_since (Database.update_privacy).
OWNER_MAY_WATCH = "u.deleted_at IS NULL AND u.opt_in_replays = 1 AND u.owner_view_id = u.opt_in_replays_id AND u.owner_view_id != ''"
# Tags a player could pass off as staff.
RESERVED_TAGS = frozenset({"ADMIN", "ADMINS", "SLOPPI", "SLOPPI64", "MOD", "MODS", "STAFF", "SUPPORT", "OFFICIAL",
                           "DELETED", "SYSTEM"})
RECOVERY_GROUPS = 3  # recovery code: three groups of four from RECOVERY_ALPHABET, e.g. K7QM-2XPA-R9TW
# Early test builds registered every account with one shared password. A server that still has such accounts names
# it in SLOPPI_REFUSED_PASSWORD, so it is refused from now on and reset_leaderboard can find them.
SHARED_GAME_PASSWORD = os.getenv("SLOPPI_REFUSED_PASSWORD", "").strip() or "shared-test-password"
RECOVERY_ALPHABET = "ABCDEFGHJKMNPQRSTUVWXYZ23456789"  # no 0/O/1/I/L
# Device sign-in codes are read off the game's screen and typed elsewhere, so also none of the pairs that look alike in the
# game's font: 8/B, 5/S, 2/Z, 6/G, U/V. Nor Q, which reads as O. 20 characters: 64 million codes.
PAIR_ALPHABET = "ACDEFHJKMNPRTWXY3479"
PAIR_TTL_SECONDS = 600
# Quick Play regions: separate queues and separate rating ladders.
REGIONS = ("global", "us", "au")


def normalize_region(value: Any) -> str:
    """A client's region, or Global for anything unknown (old clients send "default")."""
    region = str(value or "").strip().lower()
    return region if region in REGIONS else "global"


def rating_key(mode: str, region: str) -> str:
    """ratings.mode of a region's ladder: the existing "ranked" rows are Global."""
    region = normalize_region(region)
    return mode if region == "global" else f"{mode}:{region}"


def normalize_pair_code(code: str) -> str:
    return "".join(ch for ch in code.upper() if ch.isalnum())


def clean_pair_code(code: str) -> str:
    """A device sign-in code as the game shows it ("ABC-DEF"), or "" for anything else."""
    text = normalize_pair_code(code[:16])
    return f"{text[:3]}-{text[3:]}" if len(text) == 6 and all(ch in PAIR_ALPHABET for ch in text) else ""


def hash_password(password: str) -> str:
    if _ARGON2 is not None:
        return "argon2:" + _ARGON2.hash(password)
    salt = secrets.token_bytes(16)
    dk = hashlib.scrypt(password.encode("utf-8"), salt=salt, n=16384, r=8, p=1, dklen=32)
    return f"scrypt:{salt.hex()}:{dk.hex()}"


def verify_password(password: str, stored: str) -> bool:
    if stored.startswith("argon2:") and _ARGON2 is not None:
        try:
            return _ARGON2.verify(stored[7:], password)
        except VerifyMismatchError:
            return False
    if stored.startswith("scrypt:"):
        _, salt_hex, dk_hex = stored.split(":", 2)
        salt = bytes.fromhex(salt_hex)
        expected = bytes.fromhex(dk_hex)
        actual = hashlib.scrypt(password.encode("utf-8"), salt=salt, n=16384, r=8, p=1, dklen=32)
        return hmac.compare_digest(actual, expected)
    return False


def normalize_recovery_code(code: str) -> str:
    """Recovery codes as typed: any case, spaces and dashes ignored."""
    return re.sub(r"[^A-Z0-9]", "", code.upper())


def hash_token(token: str) -> str:
    return hashlib.sha256(token.encode("utf-8")).hexdigest()


class _Rows:
    """Rows fetched while the lock was held (a cursor read later could interleave with another thread)."""

    def __init__(self, cur: sqlite3.Cursor) -> None:
        self.rowcount = cur.rowcount
        self.lastrowid = cur.lastrowid
        self._rows = cur.fetchall() if cur.description is not None else []

    def fetchone(self):
        return self._rows.pop(0) if self._rows else None

    def fetchall(self):
        rows, self._rows = self._rows, []
        return rows

    def __iter__(self):
        return iter(self.fetchall())


NEW_ID = "lower(hex(randomblob(16)))"  # SQL: 128 random bits


class _LockedConnection:
    """One sqlite3 connection shared by the event loop and FastAPI's thread pool (sync routes and require_user).

    Unlocked, concurrent use let a valid token resolve to None (401s when a room's players all post results at
    once). Every call holds one re-entrant lock; `with conn:` holds it for the whole transaction."""

    def __init__(self, conn: sqlite3.Connection) -> None:
        self._conn = conn
        self._lock = threading.RLock()

    def execute(self, sql: str, params=()):
        with self._lock:
            return _Rows(self._conn.execute(sql, params))

    def executemany(self, sql: str, seq):
        with self._lock:
            return _Rows(self._conn.executemany(sql, seq))

    def executescript(self, script: str):
        with self._lock:
            return self._conn.executescript(script)

    def commit(self) -> None:
        with self._lock:
            self._conn.commit()

    def rollback(self) -> None:
        with self._lock:
            self._conn.rollback()

    def close(self) -> None:
        with self._lock:
            self._conn.close()

    def __enter__(self):
        self._lock.acquire()
        try:
            self._conn.__enter__()
        except BaseException:
            self._lock.release()
            raise
        return self

    def __exit__(self, *exc):
        try:
            return self._conn.__exit__(*exc)
        finally:
            self._lock.release()

    def __getattr__(self, name: str):
        return getattr(self._conn, name)


class Database:
    def __init__(self, path: Path) -> None:
        self.path = path
        path.parent.mkdir(parents=True, exist_ok=True)
        raw = sqlite3.connect(str(path), check_same_thread=False)
        raw.row_factory = sqlite3.Row
        self.conn = _LockedConnection(raw)
        self.conn.execute("PRAGMA journal_mode=WAL;")
        self.conn.execute("PRAGMA foreign_keys=ON;")
        self._init_schema()

    def close(self) -> None:
        self.conn.close()

    def _init_schema(self) -> None:
        self.conn.executescript(
            """
            CREATE TABLE IF NOT EXISTS users (
                id TEXT PRIMARY KEY,
                tag TEXT NOT NULL,
                discr INTEGER NOT NULL,
                friend_code TEXT NOT NULL UNIQUE,
                email TEXT,
                password_hash TEXT NOT NULL,
                opt_in_replays INTEGER NOT NULL DEFAULT 0,
                opt_in_debug INTEGER NOT NULL DEFAULT 0,
                opt_in_replays_id TEXT NOT NULL DEFAULT '',
                opt_in_debug_id TEXT NOT NULL DEFAULT '',
                created_at REAL NOT NULL,
                deleted_at REAL
            );
            CREATE TABLE IF NOT EXISTS auth_tokens (
                token_hash TEXT PRIMARY KEY,
                user_id TEXT NOT NULL REFERENCES users(id) ON DELETE CASCADE,
                expires_at REAL NOT NULL,
                revoked_at REAL
            );
            CREATE TABLE IF NOT EXISTS ratings (
                user_id TEXT NOT NULL REFERENCES users(id) ON DELETE CASCADE,
                mode TEXT NOT NULL,
                rating REAL NOT NULL DEFAULT 1500.0,
                rd REAL NOT NULL DEFAULT 350.0,
                volatility REAL NOT NULL DEFAULT 0.06,
                wins INTEGER NOT NULL DEFAULT 0,
                losses INTEGER NOT NULL DEFAULT 0,
                updated_at REAL NOT NULL,
                PRIMARY KEY (user_id, mode)
            );
            CREATE TABLE IF NOT EXISTS matches (
                id TEXT PRIMARY KEY,
                mode TEXT NOT NULL,
                p1_user_id TEXT NOT NULL,
                p2_user_id TEXT NOT NULL,
                build_id INTEGER NOT NULL,
                stage_kind INTEGER NOT NULL,
                status TEXT NOT NULL DEFAULT 'active',
                winner_user_id TEXT,
                created_at REAL NOT NULL,
                ended_at REAL
            );
            CREATE TABLE IF NOT EXISTS match_reports (
                match_id TEXT NOT NULL REFERENCES matches(id) ON DELETE CASCADE,
                user_id TEXT NOT NULL,
                winner_slot INTEGER NOT NULL,
                end_reason TEXT NOT NULL,
                final_tick INTEGER NOT NULL,
                final_full_hash TEXT NOT NULL,
                stocks_p1 INTEGER NOT NULL,
                stocks_p2 INTEGER NOT NULL,
                reported_at REAL NOT NULL,
                PRIMARY KEY (match_id, user_id)
            );
            CREATE TABLE IF NOT EXISTS match_players (
                match_id TEXT NOT NULL REFERENCES matches(id) ON DELETE CASCADE,
                slot INTEGER NOT NULL,
                user_id TEXT NOT NULL,
                PRIMARY KEY (match_id, slot),
                UNIQUE (match_id, user_id)
            );
            CREATE TABLE IF NOT EXISTS match_fighters (
                match_id TEXT NOT NULL REFERENCES matches(id) ON DELETE CASCADE,
                user_id TEXT NOT NULL,
                fkind INTEGER NOT NULL,
                PRIMARY KEY (match_id, user_id)
            );
            CREATE INDEX IF NOT EXISTS match_fighters_by_user ON match_fighters(user_id);
            CREATE TABLE IF NOT EXISTS uploads (
                id TEXT PRIMARY KEY,
                match_id TEXT,
                user_id TEXT NOT NULL REFERENCES users(id) ON DELETE CASCADE,
                kind TEXT NOT NULL,
                storage_key TEXT NOT NULL,
                size_bytes INTEGER NOT NULL,
                sha256 TEXT NOT NULL,
                created_at REAL NOT NULL
            );
            -- The random ids of accounts that were deleted, and nothing else. A backup from before an account existed knows nothing of its
            -- deletion, and a later backup still has the account. So prepare_backup.py hands these on from one database to the next.
            CREATE TABLE IF NOT EXISTS deleted_users (id TEXT PRIMARY KEY);
            CREATE TABLE IF NOT EXISTS startgg_links (
                user_id TEXT PRIMARY KEY REFERENCES users(id) ON DELETE CASCADE,
                startgg_user_id INTEGER UNIQUE NOT NULL,
                gamer_tag TEXT NOT NULL,
                credentials BLOB NOT NULL
            );
            CREATE TABLE IF NOT EXISTS device_pairings (
                device_hash TEXT PRIMARY KEY,
                user_code TEXT NOT NULL UNIQUE,
                expires_at REAL NOT NULL,
                user_id TEXT REFERENCES users(id) ON DELETE CASCADE,
                claimed_at REAL
            );
            CREATE TABLE IF NOT EXISTS startgg_link_codes (
                code TEXT PRIMARY KEY,
                user_id TEXT UNIQUE NOT NULL REFERENCES users(id) ON DELETE CASCADE,
                expires_at REAL NOT NULL,
                state_hash TEXT UNIQUE
            );
            CREATE TABLE IF NOT EXISTS startgg_web_states (
                user_id TEXT PRIMARY KEY REFERENCES users(id) ON DELETE CASCADE,
                session_hash TEXT NOT NULL REFERENCES auth_tokens(token_hash) ON DELETE CASCADE,
                state_hash TEXT UNIQUE NOT NULL,
                expires_at REAL NOT NULL
            );
            CREATE TABLE IF NOT EXISTS startgg_events (
                id TEXT PRIMARY KEY,
                startgg_event_id TEXT UNIQUE NOT NULL,
                slug TEXT UNIQUE NOT NULL,
                name TEXT NOT NULL,
                importer_id TEXT NOT NULL REFERENCES users(id) ON DELETE CASCADE,
                ruleset TEXT NOT NULL,
                last_error TEXT
            );
            CREATE TABLE IF NOT EXISTS startgg_sets (
                set_id TEXT PRIMARY KEY,
                event_id TEXT NOT NULL REFERENCES startgg_events(id) ON DELETE CASCADE,
                entrant1 INTEGER NOT NULL, entrant2 INTEGER NOT NULL,
                user1 INTEGER NOT NULL, user2 INTEGER NOT NULL,
                tag1 TEXT NOT NULL, tag2 TEXT NOT NULL,
                round_text TEXT NOT NULL, state INTEGER NOT NULL,
                score1 INTEGER NOT NULL DEFAULT 0, score2 INTEGER NOT NULL DEFAULT 0,
                stage_picker INTEGER,
                status TEXT NOT NULL DEFAULT 'callable',
                reported INTEGER NOT NULL DEFAULT 0,
                last_error TEXT
            );
            CREATE INDEX IF NOT EXISTS startgg_by_event ON startgg_sets(event_id);
            CREATE INDEX IF NOT EXISTS startgg_by_user1 ON startgg_sets(user1);
            CREATE INDEX IF NOT EXISTS startgg_by_user2 ON startgg_sets(user2);
            """
        )
        self.conn.executescript(BRACKET_SCHEMA)
        # Upgrade in place without rebuilding matches or their reports.
        user_columns = {r["name"] for r in self.conn.execute("PRAGMA table_info(users)")}
        if "recovery_hash" not in user_columns:
            self.conn.execute("ALTER TABLE users ADD COLUMN recovery_hash TEXT")
        if "allow_watching" not in user_columns:
            self.conn.execute("ALTER TABLE users ADD COLUMN allow_watching INTEGER NOT NULL DEFAULT 1")
        # That the server owner may watch this player's replays (update_privacy): under which id of the replay setting, and since when.
        if "owner_view_id" not in user_columns:
            self.conn.execute("ALTER TABLE users ADD COLUMN owner_view_id TEXT NOT NULL DEFAULT ''")
        if "owner_view_since" not in user_columns:
            self.conn.execute("ALTER TABLE users ADD COLUMN owner_view_since REAL")
        # Accounts that were deleted before still have the number of their friend code, which is one of 100 to 999.
        self.conn.execute("UPDATE users SET discr = CAST(substr(friend_code, 5) AS INTEGER) WHERE deleted_at IS NOT NULL AND friend_code LIKE 'DEL#%' "
                          "AND discr < 1000")
        for name in ("opt_in_replays", "opt_in_debug"):  # what players have chosen so far stays as it is
            if f"{name}_id" not in user_columns:
                self.conn.execute(f"ALTER TABLE users ADD COLUMN {name}_id TEXT NOT NULL DEFAULT ''")
            # The database itself gives the setting a new id with every change and every "off" (update_privacy). So none is missed, whoever
            # makes it, and older server code that runs with this database can't bring an id back either.
            self.conn.execute(f"DROP TRIGGER IF EXISTS {name}_counts")  # of a test version
            self.conn.execute(f"UPDATE users SET {name}_id = {NEW_ID} WHERE {name}_id = ''")
            self.conn.execute(f"CREATE TRIGGER IF NOT EXISTS {name}_changes AFTER UPDATE OF {name} ON users "
                              f"WHEN NOT (OLD.{name} AND NEW.{name}) BEGIN UPDATE users SET {name}_id = {NEW_ID} WHERE id = NEW.id; END")
            self.conn.execute(f"CREATE TRIGGER IF NOT EXISTS {name}_begins AFTER INSERT ON users "
                              f"BEGIN UPDATE users SET {name}_id = {NEW_ID} WHERE id = NEW.id; END")
        self.conn.commit()
        columns = {r["name"] for r in self.conn.execute("PRAGMA table_info(matches)")}
        if "set_id" not in columns:
            self.conn.execute("ALTER TABLE matches ADD COLUMN set_id TEXT REFERENCES startgg_sets(set_id) ON DELETE SET NULL")
        if "game_number" not in columns:
            self.conn.execute("ALTER TABLE matches ADD COLUMN game_number INTEGER")
        if "room_id" not in columns:
            self.conn.execute("ALTER TABLE matches ADD COLUMN room_id TEXT")
        if "player_count" not in columns:
            self.conn.execute("ALTER TABLE matches ADD COLUMN player_count INTEGER NOT NULL DEFAULT 2")
        if "region" not in columns:
            self.conn.execute("ALTER TABLE matches ADD COLUMN region TEXT NOT NULL DEFAULT 'global'")
        # Which program each player had: two that calculate the same share a build id. NULL: a match from before the server knew.
        for name in ("p1_exact_id", "p2_exact_id"):
            if name not in columns:
                self.conn.execute(f"ALTER TABLE matches ADD COLUMN {name} INTEGER")
        if "exact_id" not in {r["name"] for r in self.conn.execute("PRAGMA table_info(match_players)")}:
            self.conn.execute("ALTER TABLE match_players ADD COLUMN exact_id INTEGER")
        report_columns = {r["name"] for r in self.conn.execute("PRAGMA table_info(match_reports)")}
        if "stocks_json" not in report_columns:
            self.conn.execute("ALTER TABLE match_reports ADD COLUMN stocks_json TEXT")
        if "netcode_json" not in report_columns:
            # A single increasing cursor covers both kinds of data, including pre-upgrade
            # uploads. AUTOINCREMENT prevents reuse even after pruning the whole queue.
            self.conn.executescript("""
                BEGIN;
                ALTER TABLE match_reports ADD COLUMN slot INTEGER;
                ALTER TABLE match_reports ADD COLUMN netcode_json TEXT;
                CREATE UNIQUE INDEX report_slot ON match_reports(match_id, slot);
                CREATE INDEX report_expiry ON match_reports(reported_at) WHERE netcode_json IS NOT NULL;
                CREATE INDEX uploads_storage ON uploads(storage_key);
                CREATE INDEX uploads_created ON uploads(created_at);
                CREATE TABLE telemetry_queue (
                    id INTEGER PRIMARY KEY AUTOINCREMENT,
                    upload_id TEXT UNIQUE REFERENCES uploads(id) ON DELETE CASCADE,
                    match_id TEXT,
                    slot INTEGER,
                    UNIQUE(match_id, slot),
                    FOREIGN KEY(match_id, slot) REFERENCES match_reports(match_id, slot) ON DELETE CASCADE
                );
                INSERT INTO telemetry_queue(upload_id) SELECT id FROM uploads ORDER BY created_at, id;
                CREATE TRIGGER queue_upload AFTER INSERT ON uploads BEGIN
                    INSERT INTO telemetry_queue(upload_id) VALUES (NEW.id);
                END;
                COMMIT;
            """)
        if "ranked" not in columns:
            # Make the column and backfill atomic, including for pending reports.
            self.conn.execute("BEGIN")
            self.conn.execute("ALTER TABLE matches ADD COLUMN ranked INTEGER NOT NULL DEFAULT 0 CHECK (ranked IN (0, 1))")
            if "mode" in columns:
                self.conn.execute("UPDATE matches SET ranked = 1 WHERE mode = 'ranked' AND set_id IS NULL")
            # Keep historical ratings intact. Returning players need a ranked row too.
            self.conn.execute(
                "INSERT OR IGNORE INTO ratings (user_id, mode, updated_at) "
                "SELECT id, 'ranked', created_at FROM users WHERE deleted_at IS NULL"
            )
        self.conn.execute("CREATE UNIQUE INDEX IF NOT EXISTS game_in_set ON matches(set_id, game_number)")
        self.conn.commit()

    # -- Users & Auth ---------------------------------------------------------
    def create_user(self, tag: str, password: str, email: str | None = None) -> dict[str, Any]:
        clean_tag = tag.strip().upper()
        if not TAG_RE.match(clean_tag):
            raise ValueError("Tag must be 2-8 alphanumeric characters.")
        if clean_tag in RESERVED_TAGS:
            raise ValueError("That tag is reserved. Pick another.")
        if len(password) < 8:
            raise ValueError("Password must be at least 8 characters.")
        if password == SHARED_GAME_PASSWORD:
            raise ValueError("Choose a different password.")

        now = time.time()
        uid = str(uuid.uuid4())
        pw_hash = hash_password(password)

        for _ in range(32):
            discr = secrets.randbelow(900) + 100  # 100..999
            code = f"{clean_tag}#{discr}"
            try:
                self.conn.execute(
                    "INSERT INTO users (id, tag, discr, friend_code, email, password_hash, created_at) "
                    "VALUES (?, ?, ?, ?, ?, ?, ?)",
                    (uid, clean_tag, discr, code, email, pw_hash, now),
                )
                self.conn.execute(
                    "INSERT INTO ratings (user_id, mode, updated_at) VALUES (?, 'ranked', ?)",
                    (uid, now),
                )
                self.conn.commit()
                return self.get_user_by_id(uid)  # type: ignore[return-value]
            except sqlite3.IntegrityError:
                continue
        raise ValueError("That tag is full. Try another.")

    @staticmethod
    def _user(row: sqlite3.Row) -> dict[str, Any]:
        """A player's own record as the API returns it: the watch setting is true or false, never 1 or 0."""
        return {**dict(row), "allow_watching": bool(row["allow_watching"])}

    def get_user_by_id(self, user_id: str) -> dict[str, Any] | None:
        row = self.conn.execute(
            "SELECT id, tag, discr, friend_code, opt_in_replays, opt_in_debug, opt_in_replays_id, opt_in_debug_id, allow_watching, created_at "
            "FROM users WHERE id = ? AND deleted_at IS NULL",
            (user_id,),
        ).fetchone()
        return self._user(row) if row else None

    def get_user_by_code(self, friend_code: str) -> dict[str, Any] | None:
        # Tags alone are sufficient only if unambiguous. Never guess a discriminator.
        if "#" not in friend_code:
            rows = self.conn.execute(
                "SELECT friend_code FROM users WHERE tag = ? AND deleted_at IS NULL LIMIT 2",
                (friend_code.strip().upper(),),
            ).fetchall()
            if len(rows) != 1:
                return None
            friend_code = rows[0]["friend_code"]
        row = self.conn.execute(
            "SELECT id, tag, discr, friend_code, password_hash, opt_in_replays, opt_in_debug "
            "FROM users WHERE UPPER(friend_code) = UPPER(?) AND deleted_at IS NULL",
            (friend_code.strip(),),
        ).fetchone()
        return dict(row) if row else None

    def issue_token(self, user_id: str, ttl_seconds: int) -> str:
        raw = secrets.token_urlsafe(32)
        self.conn.execute(
            "INSERT INTO auth_tokens (token_hash, user_id, expires_at) VALUES (?, ?, ?)",
            (hash_token(raw), user_id, time.time() + ttl_seconds),
        )
        self.conn.commit()
        return raw

    def resolve_token(self, raw_token: str) -> dict[str, Any] | None:
        row = self.conn.execute(
            "SELECT u.id, u.tag, u.discr, u.friend_code, u.opt_in_replays, u.opt_in_debug, u.opt_in_replays_id, u.opt_in_debug_id, u.allow_watching "
            "FROM auth_tokens t JOIN users u ON u.id = t.user_id "
            "WHERE t.token_hash = ? AND t.revoked_at IS NULL AND t.expires_at > ? AND u.deleted_at IS NULL",
            (hash_token(raw_token), time.time()),
        ).fetchone()
        return self._user(row) if row else None

    def revoke_token(self, raw_token: str) -> None:
        digest = hash_token(raw_token)
        with self.conn:
            self.conn.execute("DELETE FROM startgg_web_states WHERE session_hash = ?", (digest,))
            self.conn.execute("UPDATE auth_tokens SET revoked_at = ? WHERE token_hash = ?", (time.time(), digest))

    # -- Device sign-in (the game shows a code; the website approves it) -------
    def start_pairing(self) -> tuple[str, str]:
        """New pairing: (device secret for the game, user code to type on the website)."""
        now = time.time()
        self.conn.execute("DELETE FROM device_pairings WHERE expires_at < ?", (now - 3600,))
        device = secrets.token_urlsafe(32)
        for _ in range(32):
            code = "".join(secrets.choice(PAIR_ALPHABET) for _ in range(6))
            try:
                self.conn.execute(
                    "INSERT INTO device_pairings (device_hash, user_code, expires_at) VALUES (?, ?, ?)",
                    (hash_token(device), code, now + PAIR_TTL_SECONDS),
                )
                self.conn.commit()
                return device, code
            except sqlite3.IntegrityError:
                continue
        raise RuntimeError("Could not allocate a sign-in code.")

    def approve_pairing(self, user_code: str, user_id: str) -> bool:
        """Website side: attach a signed-in user to a live, unapproved code."""
        cur = self.conn.execute(
            "UPDATE device_pairings SET user_id = ? WHERE user_code = ? AND user_id IS NULL AND expires_at > ?",
            (user_id, normalize_pair_code(user_code), time.time()),
        )
        self.conn.commit()
        return cur.rowcount == 1

    def poll_pairing(self, device: str) -> tuple[str, str | None]:
        """Game side: ("pending"|"expired"|"approved", user_id). An approval is handed out once."""
        digest = hash_token(device)
        row = self.conn.execute(
            "SELECT user_id, expires_at, claimed_at FROM device_pairings WHERE device_hash = ?", (digest,)
        ).fetchone()
        if row is None or row["claimed_at"] is not None:
            return "expired", None
        if row["user_id"] is None:
            return ("pending" if row["expires_at"] > time.time() else "expired"), None
        cur = self.conn.execute(
            "UPDATE device_pairings SET claimed_at = ? WHERE device_hash = ? AND claimed_at IS NULL", (time.time(), digest)
        )
        self.conn.commit()
        return ("approved", row["user_id"]) if cur.rowcount == 1 else ("expired", None)

    def update_privacy(self, user_id: str, opt_in_replays: bool | None, opt_in_debug: bool | None,
                       replays_id: str | None = None, debug_id: str | None = None, owner_may_watch: bool = False) -> bool:
        """Turn uploads on or off. False if something was not turned on, because the player had not seen the latest state.

        A request can arrive long after the player made it, and after a newer one. So each setting has an id, 128 random bits, and gets a new
        one with every change and with every "off", also a repeated one (_init_schema). "On" has to name the id that belongs to what the player
        saw, and is refused if that is not the current one; where it is on already it changes nothing, and that is no conflict. "Off" always
        counts. The id that an "on" leads to is the permission: every upload has to name it (record_upload). All of it is one transaction.

        `owner_may_watch`: the player was told that the server owner can watch the replays too. That counts only where this turns replays on,
        for the uploads from then on, and as long as the setting keeps the id that it gets here. So any "off" ends it, and turning replays on
        without that text (in the game, or on a page from before) does not bring it back."""
        stored, now = True, time.time()
        with self.conn:
            if opt_in_replays and owner_may_watch:
                self.conn.execute("UPDATE users SET owner_view_since = ? WHERE id = ? AND deleted_at IS NULL AND opt_in_replays = 0 "
                                  "AND opt_in_replays_id = ? AND opt_in_replays_id != ''", (now, user_id, replays_id))
            for name, on, seen in (("opt_in_replays", opt_in_replays, replays_id), ("opt_in_debug", opt_in_debug, debug_id)):
                if on:
                    stored &= self.conn.execute(
                        f"UPDATE users SET {name} = 1 WHERE id = ? AND deleted_at IS NULL "
                        f"AND ({name} = 1 OR ({name}_id = ? AND {name}_id != ''))", (user_id, seen)).rowcount == 1
                elif on is not None:
                    self.conn.execute(f"UPDATE users SET {name} = 0 WHERE id = ?", (user_id,))
            if opt_in_replays and owner_may_watch:
                self.conn.execute("UPDATE users SET owner_view_id = opt_in_replays_id WHERE id = ? AND opt_in_replays = 1 "
                                  "AND owner_view_since = ?", (user_id, now))
        return stored

    def owner_may_watch(self, user_id: str) -> bool:
        return self.conn.execute(f"SELECT 1 FROM users u WHERE u.id = ? AND {OWNER_MAY_WATCH}", (user_id,)).fetchone() is not None

    def set_allow_watching(self, user_id: str, allow_watching: bool) -> None:
        """Set whether others may watch this player's matches."""
        with self.conn:
            self.conn.execute(
                "UPDATE users SET allow_watching = ? WHERE id = ? AND deleted_at IS NULL",
                (1 if allow_watching else 0, user_id),
            )

    def after_a_backup(self, deleted: list[str], private: list[str] = ()) -> dict[str, int]:
        """What prepare_backup.py does with a backup before the server uses it, in one transaction: nobody is signed in, no start.gg account is
        linked, no upload is allowed and every setting has a new id. `deleted` are all accounts that the replaced database knows as deleted.
        Those that this one has are deleted again. The others are noted too: this one may be replaced by a backup that has them.
        `private` are the accounts that don't let others watch there: they don't here either."""
        counted = {}
        with self.conn:
            counted["on"] = self.conn.execute("SELECT COUNT(*) FROM users WHERE opt_in_replays OR opt_in_debug").fetchone()[0]
            counted["deleted"] = sum(self.get_user_by_id(uid) is not None for uid in deleted)
            for uid in deleted:
                if self.get_user_by_id(uid):
                    self.remove_user(uid)
            self.conn.executemany("INSERT OR IGNORE INTO deleted_users VALUES (?)", [(uid,) for uid in deleted])
            counted["private"] = self.conn.executemany("UPDATE users SET allow_watching = 0 WHERE id = ? AND deleted_at IS NULL",
                                                       [(uid,) for uid in private]).rowcount
            counted["links"] = self.conn.execute("DELETE FROM startgg_links").rowcount
            self.conn.execute("UPDATE users SET opt_in_replays = 0, opt_in_debug = 0")  # and with that new ids
            counted["sessions"] = self.conn.execute("UPDATE auth_tokens SET revoked_at = ? WHERE revoked_at IS NULL", (time.time(),)).rowcount
            for waiting in ("device_pairings", "startgg_link_codes", "startgg_web_states"):  # a sign-in or a link that was not finished
                self.conn.execute(f"DELETE FROM {waiting}")
        return counted

    # -- Recovery codes (a lost password without email) -------------------------
    def new_recovery_code(self, user_id: str) -> str:
        """A fresh one-time recovery code for the account; the old one stops working. Shown once, stored hashed."""
        code = "-".join("".join(secrets.choice(RECOVERY_ALPHABET) for _ in range(4)) for _ in range(RECOVERY_GROUPS))
        with self.conn:
            self.conn.execute("UPDATE users SET recovery_hash = ? WHERE id = ? AND deleted_at IS NULL",
                              (hash_password(normalize_recovery_code(code)), user_id))
        return code

    def has_recovery_code(self, user_id: str) -> bool:
        row = self.conn.execute("SELECT recovery_hash FROM users WHERE id = ?", (user_id,)).fetchone()
        return bool(row and row["recovery_hash"])

    def recover_account(self, friend_code: str, code: str, new_password: str) -> tuple[str, str] | None:
        """Set a new password with the recovery code: signs out every session and issues the next code.
        Returns (user id, new recovery code), or None when the friend code or recovery code is wrong."""
        if len(new_password) < 8:
            raise ValueError("Password must be at least 8 characters.")
        if new_password == SHARED_GAME_PASSWORD:
            raise ValueError("Choose a different password.")
        row = self.get_user_by_code(friend_code) if "#" in friend_code else None  # full code only: no guessing
        clean = normalize_recovery_code(code)
        if row is None or len(clean) != 4 * RECOVERY_GROUPS:
            return None
        stored = self.conn.execute("SELECT recovery_hash FROM users WHERE id = ?", (row["id"],)).fetchone()
        if not stored or not stored["recovery_hash"] or not verify_password(clean, stored["recovery_hash"]):
            return None
        with self.conn:
            self.conn.execute("UPDATE users SET password_hash = ?, recovery_hash = NULL WHERE id = ?",
                              (hash_password(new_password), row["id"]))
            self.conn.execute("UPDATE auth_tokens SET revoked_at = ? WHERE user_id = ? AND revoked_at IS NULL",
                              (time.time(), row["id"]))
        return row["id"], self.new_recovery_code(row["id"])

    def delete_user(self, user_id: str) -> None:
        with self.conn:
            self.remove_user(user_id)

    def remove_user(self, user_id: str) -> None:
        """delete_user, as a part of the caller's transaction."""
        now = time.time()
        while True:
            number = secrets.randbelow(900000) + 100000  # not the one of the friend code: replay lists show it with the tag
            anon_code = f"DEL#{number}"
            if not self.conn.execute("SELECT 1 FROM users WHERE friend_code = ?", (anon_code,)).fetchone():
                break
        self.conn.execute("INSERT OR IGNORE INTO deleted_users VALUES (?)", (user_id,))
        self.conn.execute("DELETE FROM auth_tokens WHERE user_id = ?", (user_id,))
        self.conn.execute("DELETE FROM startgg_link_codes WHERE user_id = ?", (user_id,))
        self.conn.execute("DELETE FROM device_pairings WHERE user_id = ?", (user_id,))
        self.conn.execute("DELETE FROM startgg_links WHERE user_id = ?", (user_id,))
        self.conn.execute("DELETE FROM startgg_events WHERE importer_id = ?", (user_id,))
        self.conn.execute("DELETE FROM ratings WHERE user_id = ?", (user_id,))
        self.conn.execute(
            "UPDATE users SET tag = 'DELETED', discr = ?, email = NULL, password_hash = '', recovery_hash = NULL, "
            "friend_code = ?, opt_in_replays = 0, opt_in_debug = 0, owner_view_id = '', owner_view_since = NULL, allow_watching = 1, "
            "deleted_at = ? WHERE id = ?",
            (number, anon_code, now, user_id),
        )

    # -- Matches, Results & Leaderboard ---------------------------------------
    def player_ratings(self, user_id: str) -> list[sqlite3.Row]:
        return self.conn.execute(
            "SELECT mode, rating, wins, losses FROM ratings WHERE user_id = ? ORDER BY updated_at DESC",
            (user_id,),
        ).fetchall()

    def active_matches(self, max_age_seconds: float = 1200.0) -> dict[str, dict[str, Any]]:
        """Players in a match that started recently and has no result yet: user id -> match, mode and opponent."""
        rows = self.conn.execute(
            "SELECT id, mode, p1_user_id, p2_user_id, created_at FROM matches "
            "WHERE status = 'active' AND created_at > ? ORDER BY created_at",
            (time.time() - max_age_seconds,),
        ).fetchall()
        out: dict[str, dict[str, Any]] = {}
        for r in rows:  # oldest first, so a player's newest match wins
            out[r["p1_user_id"]] = {"match_id": r["id"], "mode": r["mode"], "opponent": r["p2_user_id"]}
            out[r["p2_user_id"]] = {"match_id": r["id"], "mode": r["mode"], "opponent": r["p1_user_id"]}
        return out

    def create_match(
        self, mode: str, p1_id: str, p2_id: str, build_id: int, stage_kind: int,
        set_id: str | None = None, game_number: int | None = None,
        *, room_id: str | None = None, players: list[str] | None = None, region: str = "global",
        exact_ids: list[int] | None = None,
    ) -> str:
        """`exact_ids`: which program each player has, in the order of the players."""
        match_id = str(uuid.uuid4())
        exact = exact_ids or [None] * len(players or (p1_id, p2_id))
        if len(exact) != len(players or (p1_id, p2_id)):
            raise ValueError("Every player needs an exact id")
        ranked = mode == "ranked" and set_id is None
        with self.conn:
            self.conn.execute(
                "INSERT INTO matches (id, mode, ranked, p1_user_id, p2_user_id, build_id, stage_kind, "
                "created_at, set_id, game_number, region, p1_exact_id, p2_exact_id) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)",
                (match_id, mode, ranked, p1_id, p2_id, build_id, stage_kind, time.time(), set_id, game_number,
                 normalize_region(region), exact[0], exact[1]),
            )
            if room_id:
                if (mode != "friendly" or set_id or not players or not 2 <= len(players) <= 4
                        or players[:2] != [p1_id, p2_id]):
                    raise ValueError("Invalid room roster")
                self.conn.execute("UPDATE matches SET room_id=?, player_count=? WHERE id=?",
                                  (room_id, len(players), match_id))
                self.conn.executemany("INSERT INTO match_players (match_id, slot, user_id, exact_id) VALUES (?, ?, ?, ?)",
                                      [(match_id, i, uid, exact[i]) for i, uid in enumerate(players)])
            if set_id:
                self.conn.execute("UPDATE startgg_sets SET status = 'in_progress' WHERE set_id = ?", (set_id,))
        return match_id

    def abort_room_match(self, match_id: str) -> None:
        with self.conn:
            self.conn.execute("UPDATE matches SET status='disconnected', ended_at=? "
                              "WHERE id=? AND room_id IS NOT NULL AND status='active'", (time.time(), match_id))

    def decline_match(self, match_id: str) -> None:
        """A player said no to a slow connection before the match began: it has no result and counts for nobody."""
        with self.conn:
            self.conn.execute("UPDATE matches SET status='declined', ended_at=? WHERE id=? AND status='active' "
                              "AND NOT EXISTS (SELECT 1 FROM match_reports WHERE match_id=?)",
                              (time.time(), match_id, match_id))

    def _room_result(self, match: sqlite3.Row, uid: str, winner: int, reason: str, tick: int,
                     full_hash: str, stocks: list[int] | None) -> dict[str, Any]:
        mid = match["id"]
        players = [p["user_id"] for p in self.conn.execute(
            "SELECT user_id FROM match_players WHERE match_id=? ORDER BY slot", (mid,))]
        if uid not in players:
            raise PermissionError("Not a participant in this match.")
        if not -1 <= winner < len(players) or not stocks or len(stocks) != len(players) or any(
                not 0 <= s <= 99 for s in stocks):
            raise ValueError("Invalid winner or stocks for this roster.")
        if match["status"] != "active":
            return dict(match_id=mid, status=match["status"], winner_user_id=match["winner_user_id"])

        # First submission wins. A retry cannot change the report or finish a later game.
        now = time.time()
        with self.conn:
            self.conn.execute(
                "INSERT OR IGNORE INTO match_reports (match_id, user_id, winner_slot, end_reason, final_tick, "
                "final_full_hash, stocks_p1, stocks_p2, reported_at, stocks_json) VALUES (?,?,?,?,?,?,?,?,?,?)",
                (mid, uid, winner, reason, tick, full_hash.lower(), *stocks[:2], now, json.dumps(stocks)),
            )
            reports = self.conn.execute(
                "SELECT winner_slot, end_reason, final_tick, final_full_hash, stocks_json "
                "FROM match_reports WHERE match_id=?", (mid,)).fetchall()
            if len(reports) < len(players):
                return dict(match_id=mid, status="pending_opponent")
            first = reports[0]
            agree = all(r == first for r in reports) and first["end_reason"] in ("time", "stocks")
            status = "verified" if agree else "desync"
            slot = first["winner_slot"]
            winner_id = players[slot] if agree and slot >= 0 else None
            self.conn.execute("UPDATE matches SET status=?, winner_user_id=?, ended_at=? WHERE id=?",
                              (status, winner_id, now, mid))
            return dict(match_id=mid, status=status, winner_user_id=winner_id, room_id=match["room_id"])

    def record_fighter(self, match_id: str, user_id: str, fkind: int) -> bool:
        """The fighter a participant played in a match (their own report), for each player's "main"."""
        m = self.conn.execute("SELECT p1_user_id, p2_user_id FROM matches WHERE id = ?", (match_id,)).fetchone()
        if m is None:
            return False
        member = user_id in (m["p1_user_id"], m["p2_user_id"]) or self.conn.execute(
            "SELECT 1 FROM match_players WHERE match_id = ? AND user_id = ?", (match_id, user_id)
        ).fetchone() is not None
        if not member:
            return False
        self.conn.execute(
            "INSERT INTO match_fighters (match_id, user_id, fkind) VALUES (?, ?, ?) "
            "ON CONFLICT(match_id, user_id) DO UPDATE SET fkind = excluded.fkind",
            (match_id, user_id, fkind),
        )
        self.conn.commit()
        return True

    def submit_result(
        self,
        match_id: str,
        user_id: str,
        winner_slot: int,
        end_reason: str,
        final_tick: int,
        final_full_hash: str,
        stocks_p1: int,
        stocks_p2: int,
        stocks: list[int] | None = None,
    ) -> dict[str, Any]:
        m = self.conn.execute("SELECT * FROM matches WHERE id = ?", (match_id,)).fetchone()
        if m is None:
            raise KeyError("Match not found.")
        if m["room_id"]:
            return self._room_result(m, user_id, winner_slot, end_reason, final_tick, final_full_hash, stocks)
        if winner_slot not in (-1, 0, 1):
            raise ValueError("Invalid winner for a two-player match.")
        if user_id not in (m["p1_user_id"], m["p2_user_id"]):
            raise PermissionError("Not a participant in this match.")
        if m["status"] != "active":
            return {"match_id": match_id, "status": m["status"], "winner_user_id": m["winner_user_id"]}

        now = time.time()
        # For bracket games keep the first submission and its original deadline.
        # Update in place so a result retry cannot discard a queued netcode report.
        conflict = "DO NOTHING" if m["set_id"] else (
            "DO UPDATE SET winner_slot=excluded.winner_slot, end_reason=excluded.end_reason, "
            "final_tick=excluded.final_tick, final_full_hash=excluded.final_full_hash, "
            "stocks_p1=excluded.stocks_p1, stocks_p2=excluded.stocks_p2, "
            "reported_at=CASE WHEN slot IS NULL THEN excluded.reported_at ELSE reported_at END"
        )
        self.conn.execute(
            "INSERT INTO match_reports "
            "(match_id, user_id, winner_slot, end_reason, final_tick, final_full_hash, stocks_p1, stocks_p2, reported_at) "
            f"VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?) ON CONFLICT(match_id, user_id) {conflict}",
            (match_id, user_id, winner_slot, end_reason, final_tick, final_full_hash.lower(), stocks_p1, stocks_p2, now),
        )
        reports = self.conn.execute(
            "SELECT * FROM match_reports WHERE match_id = ?", (match_id,)
        ).fetchall()

        agree = len(reports) == 2 and (
            reports[0]["winner_slot"] == reports[1]["winner_slot"]
            and reports[0]["final_full_hash"] == reports[1]["final_full_hash"]
            and reports[0]["winner_slot"] in (-1, 0, 1)
        )
        if m["set_id"]:
            # Commit the game decision and score together. Only this first terminal
            # transition asks the caller to broadcast or report to start.gg.
            with self.conn:
                return finish_game(self.conn, m, reports, agree, now)

        self.conn.commit()
        if len(reports) < 2:
            return {"match_id": match_id, "status": "pending_opponent"}

        r0 = reports[0]
        if not agree:
            self.conn.execute(
                "UPDATE matches SET status = 'disputed', ended_at = ? WHERE id = ?",
                (now, match_id),
            )
            self.conn.commit()
            return {"match_id": match_id, "status": "disputed", "winner_user_id": None}

        slot = r0["winner_slot"]
        winner_id = None if slot == -1 else (m["p1_user_id"], m["p2_user_id"])[slot]
        with self.conn:
            self.conn.execute(
                "UPDATE matches SET status = 'verified', winner_user_id = ?, ended_at = ? WHERE id = ?",
                (winner_id, now, match_id),
            )
            if m["ranked"]:
                p1_score = {-1: 0.5, 0: 1.0, 1: 0.0}[slot]
                self._apply_glicko2(m["p1_user_id"], m["p2_user_id"], rating_key(m["mode"], m["region"]),
                                    p1_score, now)
        return {"match_id": match_id, "status": "verified", "winner_user_id": winner_id}

    def _apply_glicko2(self, p1_id: str, p2_id: str, mode: str, p1_score: float, now: float) -> None:
        for uid in (p1_id, p2_id):
            self.conn.execute(
                "INSERT OR IGNORE INTO ratings (user_id, mode, updated_at) VALUES (?, ?, ?)",
                (uid, mode, now),
            )
        r1_row = self.conn.execute(
            "SELECT rating, rd, volatility, wins, losses FROM ratings WHERE user_id = ? AND mode = ?",
            (p1_id, mode),
        ).fetchone()
        r2_row = self.conn.execute(
            "SELECT rating, rd, volatility, wins, losses FROM ratings WHERE user_id = ? AND mode = ?",
            (p2_id, mode),
        ).fetchone()
        g1 = Glicko2Rating(r1_row["rating"], r1_row["rd"], r1_row["volatility"])
        g2 = Glicko2Rating(r2_row["rating"], r2_row["rd"], r2_row["volatility"])
        n1 = update_rating(g1, [(g2, p1_score)])
        n2 = update_rating(g2, [(g1, 1.0 - p1_score)])

        for uid, nr, score in ((p1_id, n1, p1_score), (p2_id, n2, 1.0 - p1_score)):
            w_inc = 1 if score == 1.0 else 0
            l_inc = 1 if score == 0.0 else 0
            self.conn.execute(
                "UPDATE ratings SET rating = ?, rd = ?, volatility = ?, wins = wins + ?, losses = losses + ?, "
                "updated_at = ? WHERE user_id = ? AND mode = ?",
                (nr.rating, nr.rd, nr.volatility, w_inc, l_inc, now, uid, mode),
            )

    def get_leaderboard(self, mode: str = "ranked", limit: int = 50, region: str = "global") -> list[dict[str, Any]]:
        mode = rating_key(mode, region)
        rows = self.conn.execute(
            "SELECT u.friend_code, r.rating, r.rd, r.wins, r.losses, "
            "(SELECT f.fkind FROM match_fighters f WHERE f.user_id = r.user_id "
            " GROUP BY f.fkind ORDER BY COUNT(*) DESC, MAX(f.rowid) DESC LIMIT 1) AS main_fkind "
            "FROM ratings r JOIN users u ON u.id = r.user_id "
            "WHERE r.mode = ? AND u.deleted_at IS NULL "
            "ORDER BY r.rating DESC, r.wins DESC LIMIT ?",
            (mode, limit),
        ).fetchall()
        out = []
        for r in rows:
            d = dict(r)
            d["tier"] = rank_tier(d["rating"], d["wins"] + d["losses"])
            if d["main_fkind"] is None:
                d["main_fkind"] = -1  # no reported matches yet
            out.append(d)
        return out

    # -- Uploads --------------------------------------------------------------
    def daily_upload_bytes(self, user_id: str) -> int:
        row = self.conn.execute(
            "SELECT COALESCE(SUM(size_bytes), 0) AS total FROM uploads WHERE user_id = ? AND created_at > ?",
            (user_id, time.time() - 86400.0),
        ).fetchone()
        return int(row["total"]) if row else 0

    @staticmethod
    def upload_consent(kind: str) -> str:
        """The setting that allows this kind of upload."""
        return "opt_in_replays" if kind == "replay" else "opt_in_debug"

    def _permitted(self, user_id: str, token: str, kind: str, permission: str) -> tuple[str, tuple]:
        """FROM and WHERE of the account, if it allows this upload now: the setting is on, under exactly the permission that the upload names,
        and the session that sends it has not ended."""
        name = self.upload_consent(kind)
        return (f"FROM users u JOIN auth_tokens t ON t.user_id = u.id WHERE u.id = ? AND u.deleted_at IS NULL AND u.{name} = 1 "
                f"AND u.{name}_id = ? AND u.{name}_id != '' AND t.token_hash = ? AND t.revoked_at IS NULL AND t.expires_at > ?",
                (user_id, permission, hash_token(token), time.time()))

    def upload_permitted(self, user_id: str, token: str, kind: str, permission: str) -> bool:
        where, values = self._permitted(user_id, token, kind, permission)
        return self.conn.execute(f"SELECT 1 {where}", values).fetchone() is not None

    def record_upload(self, upload_id: str, user_id: str, token: str, permission: str, match_id: str | None, kind: str,
                      storage_key: str, size_bytes: int, sha256: str) -> str | None:
        """The id under which this upload is stored, or None if the player does not allow it (any more). It is not `upload_id` if the same
        upload has come before. One statement asks and stores, so that turning uploads off comes either before it or after it."""
        where, values = self._permitted(user_id, token, kind, permission)
        same = "SELECT id FROM uploads WHERE user_id = ? AND match_id IS ? AND kind = ? AND sha256 = ?"
        twin = (user_id, match_id, kind, sha256)
        with self.conn:
            if self.conn.execute(
                "INSERT INTO uploads (id, match_id, user_id, kind, storage_key, size_bytes, sha256, created_at) "
                f"SELECT ?, ?, u.id, ?, ?, ?, ?, ? {where} AND NOT EXISTS ({same})",
                (upload_id, match_id, kind, storage_key, size_bytes, sha256, time.time(), *values, *twin),
            ).rowcount:
                return upload_id
            row = self.conn.execute(same, twin).fetchone() if self.upload_permitted(user_id, token, kind, permission) else None
        return row["id"] if row else None
