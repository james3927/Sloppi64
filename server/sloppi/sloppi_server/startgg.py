"""start.gg OAuth, shared request budget, and event synchronization."""
from __future__ import annotations

import asyncio
import json
import math
import re
import secrets
import sqlite3
import time
import uuid
from collections import deque
from urllib.parse import quote, urlencode, urljoin

import httpx
from cryptography.fernet import Fernet, InvalidToken

from .config import Settings
from .db import hash_token
from .bracket import parse_bracket_node, save_bracket
from .startgg_sets import BracketSet, cache_sets, game_data, needs_to, parse_set

SCOPES = "user.identity tournament.manager tournament.reporter"
ALPHABET = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789"
LINK_TTL = 600
WEB_STATE_PREFIX = "web."  # A dot cannot occur in a legacy token_urlsafe state.
PAGE_SIZE = 40
IDENTITY = "query Identity { currentUser { id player { gamerTag } } }"
EVENT = """
query EventSets($slug: String!, $page: Int!, $perPage: Int!) {
  event(slug: $slug) {
    id name tournament { id owner { id } admins { id } }
    sets(page: $page, perPage: $perPage, filters: {hideEmpty: true, entrantSize: [1]}) {
      pageInfo { totalPages }
      nodes {
        id state fullRoundText round identifier winnerId
        phaseGroup { id displayIdentifier phase { id name phaseOrder } }
        slots {
          entrant { id name participants { user { id } player { gamerTag } } }
          standing { stats { score { value } } }
        }
      }
    }
  }
}
"""
REPORT = """
mutation Report($setId: ID!, $winnerId: ID!, $gameData: [BracketSetGameDataInput]) {
  reportBracketSet(setId: $setId, winnerId: $winnerId, gameData: $gameData) { id state }
}
"""


class StartGGError(Exception):
    """Safe to display. Never include upstream response bodies or credentials."""

    def __init__(self, message: str, status: int = 502):
        self.status = status
        super().__init__(message)


class TokenBucket:
    """Shared by OAuth, imports, sync and reports on the app's event loop."""

    def __init__(self, limit: int, clock=time.monotonic, sleep=asyncio.sleep):
        if not 1 <= limit <= 80:
            raise ValueError("SLOPPI_STARTGG_RATE_LIMIT must be in 1..80")
        self.limit = limit
        self.clock, self.sleep = clock, sleep
        self.tokens = float(limit)
        self.last = clock()
        self.calls = deque()
        self.blocked_until = 0.0

    async def acquire(self):
        while True:
            now = self.clock()
            if now < self.blocked_until:
                raise StartGGError("start.gg rate limited requests. Try again later.", 429)
            self.tokens = min(self.limit, self.tokens + (now - self.last) * self.limit / 60)
            self.last = now
            # Even a full initial bucket plus refills must stay under the
            # provider's rolling one-minute maximum.
            while self.calls and self.calls[0] <= now - 60:
                self.calls.popleft()
            if len(self.calls) >= 80:
                await self.sleep(max(0.001, self.calls[0] + 60 - now))
            elif self.tokens < 1:
                await self.sleep(max(0.001, (1 - self.tokens) * 60 / self.limit))
            else:
                self.tokens -= 1
                self.calls.append(now)
                return

    def backoff(self, retry_after: str | None):
        seconds = int(retry_after) if retry_after and re.fullmatch(r"[0-9]{1,8}", retry_after) else 60
        self.blocked_until = max(self.blocked_until, self.clock() + max(1, seconds))


def event_slug(value: str) -> str:
    match = re.fullmatch(
        r"(?:(?:https?://)?(?:www\.)?start\.gg/|/)?(tournament/[^/?#\s]+/event/[^/?#\s]+)(?:[/?#].*)?",
        value.strip(),
    )
    if not match:
        raise StartGGError("Enter a start.gg event URL or tournament/<name>/event/<name>.", 400)
    return match[1]


class StartGG:
    def __init__(self, conn: sqlite3.Connection, cfg: Settings, transport=None):
        self.conn, self.cfg = conn, cfg
        self.http = httpx.AsyncClient(transport=transport, timeout=12, trust_env=False)
        self.limiter = TokenBucket(cfg.startgg_rate_limit)
        self.cipher = Fernet(cfg.token_enc_key.encode()) if cfg.token_enc_key else None
        self.refresh_lock = asyncio.Lock()
        self.sync_lock = asyncio.Lock()

    async def _post(self, url: str, body: dict, access: str | None = None) -> dict:
        await self.limiter.acquire()
        headers = {"Authorization": f"Bearer {access}"} if access else {}
        try:
            response = await self.http.post(url, json=body, headers=headers)
        except (httpx.HTTPError, UnicodeError):
            raise StartGGError("Could not reach start.gg.") from None
        if response.status_code == 429:
            self.limiter.backoff(response.headers.get("Retry-After"))
            raise StartGGError("start.gg rate limited requests. Try again later.", 429)
        if response.status_code in (401, 403):
            raise StartGGError("start.gg denied access.", 403)
        if not response.is_success:
            raise StartGGError("start.gg request failed.")
        try:
            data = response.json()
        except ValueError:
            raise StartGGError("Invalid start.gg response.") from None
        if not isinstance(data, dict):
            raise StartGGError("Invalid start.gg response.")
        if data.get("success") is False and "rate limit" in str(data.get("message")).lower():
            self.limiter.backoff(None)
            raise StartGGError("start.gg rate limited requests. Try again later.", 429)
        return data

    async def graphql(self, access: str, query: str, **variables) -> dict:
        body = await self._post(self.cfg.startgg_api_url, dict(query=query, variables=variables), access)
        if body.get("errors"):
            errors = str(body["errors"]).lower()
            if any(word in errors for word in ("permission", "admin", "forbidden", "unauthor", "access denied")):
                raise StartGGError("start.gg denied access.", 403)
            raise StartGGError("start.gg rejected the GraphQL request.")
        if not isinstance(body.get("data"), dict):
            raise StartGGError("Invalid start.gg response.")
        return body["data"]

    def _require_oauth(self):
        cfg = self.cfg
        if not all((self.cipher, cfg.public_base_url, cfg.startgg_client_id,
                    cfg.startgg_client_secret, cfg.startgg_redirect_uri)):
            raise StartGGError("start.gg OAuth is not configured.", 503)

    def start_link(self, uid: str) -> dict:
        self._require_oauth()
        with self.conn:
            self.conn.execute("DELETE FROM startgg_link_codes WHERE user_id=? OR expires_at<=?", (uid, time.time()))
            while True:
                code = "".join(secrets.choice(ALPHABET) for _ in range(6))
                if self.conn.execute("INSERT OR IGNORE INTO startgg_link_codes(code,user_id,expires_at) VALUES(?,?,?)",
                                     (code, uid, time.time() + LINK_TTL)).rowcount:
                    break
        return dict(code=code, url=f"{self.cfg.public_base_url}/link?code={code}", expires_in=LINK_TTL)

    def authorize(self, code: str) -> str:
        state = secrets.token_urlsafe(32)
        with self.conn:
            ok = self.conn.execute(
                "UPDATE startgg_link_codes SET state_hash=? WHERE code=? AND expires_at>? AND state_hash IS NULL",
                (hash_token(state), code.upper(), time.time()),
            ).rowcount
        if not ok:
            raise StartGGError("Unknown, used or expired link code.", 400)
        return self._authorize_url(state)

    def authorize_web(self, uid: str, session: str) -> str:
        self._require_oauth()
        state = WEB_STATE_PREFIX + secrets.token_urlsafe(32)
        now = time.time()
        with self.conn:
            self.conn.execute("DELETE FROM startgg_web_states WHERE expires_at<=?", (now,))
            created = self.conn.execute("""
                INSERT OR REPLACE INTO startgg_web_states(user_id,session_hash,state_hash,expires_at)
                SELECT user_id,token_hash,?,MIN(expires_at,?) FROM auth_tokens
                WHERE user_id=? AND token_hash=? AND revoked_at IS NULL AND expires_at>?
            """, (hash_token(state), now + LINK_TTL, uid, hash_token(session), now)).rowcount
        if not created:
            raise StartGGError("Sign in again to link start.gg.", 401)
        return self._authorize_url(state)

    def _authorize_url(self, state: str) -> str:
        params = dict(response_type="code", client_id=self.cfg.startgg_client_id, scope=SCOPES,
                      redirect_uri=self.cfg.startgg_redirect_uri, state=state)
        return self.cfg.startgg_oauth_authorize_url + "?" + urlencode(params, quote_via=quote)

    async def _exchange(self, *, code=None, refresh=None) -> dict:
        url = self.cfg.startgg_oauth_token_url
        body = dict(client_id=self.cfg.startgg_client_id, client_secret=self.cfg.startgg_client_secret,
                    scope=SCOPES, redirect_uri=self.cfg.startgg_redirect_uri)
        if refresh:
            url = urljoin(url, "refresh")
            body.update(grant_type="refresh_token", refresh_token=refresh)
        else:
            body.update(grant_type="authorization_code", code=code)
        data = await self._post(url, body)
        try:
            expires = float(data["expires_in"])
            if (not math.isfinite(expires) or expires <= 0 or not isinstance(data["access_token"], str)
                    or not data["access_token"]):
                raise ValueError
            if "scope" in data and "tournament.reporter" not in data["scope"].split():
                raise StartGGError("Missing start.gg reporting scope.", 403)
            return dict(access_token=data["access_token"], refresh_token=data.get("refresh_token") or refresh,
                        expires_at=time.time() + expires)
        except (KeyError, ValueError, AttributeError, TypeError):
            raise StartGGError("Invalid OAuth token response.") from None

    def save_link(self, uid: str, external_id: int, tag: str, credentials: dict):
        if not self.cipher:
            raise StartGGError("Token encryption is not configured.", 503)
        if self.status(uid)["startgg_user_id"] not in (None, external_id):
            raise StartGGError("Unlink the previous start.gg account first.", 409)
        encrypted = self.cipher.encrypt(json.dumps(credentials).encode())
        try:
            with self.conn:
                self.conn.execute("""
                    INSERT INTO startgg_links(user_id,startgg_user_id,gamer_tag,credentials) VALUES(?,?,?,?)
                    ON CONFLICT(user_id) DO UPDATE SET startgg_user_id=excluded.startgg_user_id,
                        gamer_tag=excluded.gamer_tag, credentials=excluded.credentials
                """, (uid, external_id, tag, encrypted))
                self.conn.execute("DELETE FROM startgg_link_codes WHERE user_id=?", (uid,))
                self.conn.execute("DELETE FROM startgg_web_states WHERE user_id=?", (uid,))
        except sqlite3.IntegrityError:
            raise StartGGError("This start.gg account is already linked.", 409) from None

    async def callback(self, code: str, state: str, *, session: str = "") -> str:
        digest = hash_token(state)
        web = state.startswith(WEB_STATE_PREFIX)
        table = "startgg_web_states" if web else "startgg_link_codes"
        # Claim before the first await. Reissuing or deleting the link while the
        # exchange is in flight also invalidates this claim.
        with self.conn:
            claim = "used-" + digest
            sql = f"UPDATE {table} SET state_hash=? WHERE state_hash=? AND expires_at>?"
            args = (claim, digest, time.time())
            if web:
                sql += " AND session_hash=?"
                args += (hash_token(session),)
            pending = self.conn.execute(sql + " RETURNING user_id", args).fetchone()
        if not pending:
            raise StartGGError("Unknown, used or expired OAuth state.", 400)
        try:
            if not code:
                raise StartGGError("Authorization was cancelled.", 400)
            credentials = await self._exchange(code=code)
            data = await self.graphql(credentials["access_token"], IDENTITY)
            try:
                external_id = int(data["currentUser"]["id"])
                tag = data["currentUser"]["player"]["gamerTag"]
                if not isinstance(tag, str) or not tag:
                    raise ValueError
            except (KeyError, ValueError, TypeError):
                raise StartGGError("Missing start.gg identity.") from None
            if not self.conn.execute(f"SELECT 1 FROM {table} WHERE state_hash=? AND expires_at>?",
                                     (claim, time.time())).fetchone():
                raise StartGGError("Link cancelled or expired.", 400)
            self.save_link(pending["user_id"], external_id, tag, credentials)
            return tag
        finally:
            with self.conn:
                self.conn.execute(f"DELETE FROM {table} WHERE state_hash=?", (claim,))

    def status(self, uid: str) -> dict:
        link = self.conn.execute("SELECT gamer_tag,startgg_user_id FROM startgg_links WHERE user_id=?", (uid,)).fetchone()
        pending = self.conn.execute("SELECT 1 FROM startgg_link_codes WHERE user_id=? AND expires_at>?",
                                    (uid, time.time())).fetchone()
        return dict(linked=bool(link), gamer_tag=link["gamer_tag"] if link else None,
                    startgg_user_id=link["startgg_user_id"] if link else None, pending=bool(pending))

    def unlink(self, uid: str):
        with self.conn:
            self.conn.execute("DELETE FROM startgg_links WHERE user_id=?", (uid,))
            self.conn.execute("DELETE FROM startgg_link_codes WHERE user_id=?", (uid,))
            self.conn.execute("DELETE FROM startgg_web_states WHERE user_id=?", (uid,))

    def attention(self, event_id: str, uid: str) -> list[dict]:
        self.owned(event_id, uid)
        rows = self.conn.execute("SELECT set_id, round_text, tag1, tag2, score1, score2, status, last_error "
                                 "FROM startgg_sets WHERE event_id=? AND status='needs_to'", (event_id,))
        return [dict(r) for r in rows]

    async def access(self, uid: str) -> tuple[int, str]:
        # Avoid simultaneous refreshes of a rotating refresh token.
        async with self.refresh_lock:
            row = self.conn.execute("SELECT * FROM startgg_links WHERE user_id=?", (uid,)).fetchone()
            if not row or not self.cipher:
                raise StartGGError("Link your start.gg account first.", 403)
            try:
                creds = json.loads(self.cipher.decrypt(row["credentials"]))
            except InvalidToken:
                raise StartGGError("Cannot decrypt link. Link start.gg again.", 403) from None
            if creds["expires_at"] is not None and creds["expires_at"] <= time.time():
                if not creds.get("refresh_token"):
                    raise StartGGError("Link expired. Link start.gg again.", 403)
                creds = await self._exchange(refresh=creds["refresh_token"])
                with self.conn:
                    updated = self.conn.execute(
                        "UPDATE startgg_links SET credentials=? WHERE user_id=? AND credentials=?",
                        (self.cipher.encrypt(json.dumps(creds).encode()), uid, row["credentials"]),
                    ).rowcount
                if not updated:
                    raise StartGGError("Link changed during refresh.", 403)
            return row["startgg_user_id"], creds["access_token"]

    async def _snapshot(self, uid: str, slug: str):
        external_id, token = await self.access(uid)
        page = 1
        snapshot, bracket = {}, {}
        while True:
            data = await self.graphql(token, EVENT, slug=slug, page=page, perPage=PAGE_SIZE)
            event = data.get("event")
            if not event:
                raise StartGGError("Event not found or inaccessible.", 403)
            try:
                tournament = event.get("tournament") or {}
                staff = [tournament.get("owner"), *(tournament.get("admins") or [])]
                if not any(str(a["id"]) == str(external_id) for a in staff if a):
                    raise StartGGError("Tournament reporting permission required.", 403)
                sets = event["sets"]
                for node in sets["nodes"]:
                    parsed = parse_set(node)
                    if parsed:
                        snapshot[parsed["set_id"]] = parsed
                    drawn = parse_bracket_node(node)
                    if drawn:
                        bracket[drawn["set_id"]] = drawn
                if page >= int(sets["pageInfo"]["totalPages"]):
                    break
                page += 1
            except (KeyError, TypeError, ValueError, AttributeError):
                raise StartGGError("Malformed start.gg event.") from None
        if not event.get("id") or not event.get("name"):
            raise StartGGError("Missing event details.")
        if self.status(uid)["startgg_user_id"] != external_id:
            raise StartGGError("Link changed during sync.", 403)
        return event, snapshot, list(bracket.values())

    def owned(self, event_id: str, uid: str) -> sqlite3.Row:
        row = self.conn.execute("SELECT * FROM startgg_events WHERE id=? AND importer_id=?", (event_id, uid)).fetchone()
        if not row:
            raise StartGGError("Import not found.", 404)
        return row

    def events(self, uid: str) -> list[dict]:
        return [dict(row) for row in self.conn.execute("""
            SELECT e.id,e.name,e.slug,e.last_error,COUNT(s.set_id) AS sets
            FROM startgg_events e LEFT JOIN startgg_sets s ON s.event_id=e.id
            WHERE e.importer_id=? GROUP BY e.id
        """, (uid,))]

    async def sync(self, uid: str, *, event_id: str | None = None, slug="", rules=None):
        async with self.sync_lock:
            existing = self.owned(event_id, uid) if event_id else None
            if existing:
                slug = existing["slug"]
            try:
                event, snapshot, drawn = await self._snapshot(uid, slug)
                remote_id = str(event["id"])
                with self.conn:
                    if existing:
                        if self.owned(event_id, uid)["startgg_event_id"] != remote_id:
                            raise StartGGError("Event ID changed.", 409)
                        self.conn.execute("UPDATE startgg_events SET name=?,last_error=NULL WHERE id=?",
                                          (event["name"], event_id))
                    else:
                        event_id = str(uuid.uuid4())
                        self.conn.execute("INSERT INTO startgg_events(id,startgg_event_id,slug,name,importer_id,ruleset) "
                                          "VALUES(?,?,?,?,?,?)",
                                          (event_id, remote_id, slug, event["name"], uid, json.dumps(rules)))
                    changed = cache_sets(self.conn, event_id, snapshot)
                    save_bracket(self.conn, event_id, drawn)
                count = self.conn.execute("SELECT COUNT(*) FROM startgg_sets WHERE event_id=?", (event_id,)).fetchone()[0]
                return dict(id=event_id, name=event["name"], sets=count), changed
            except sqlite3.IntegrityError:
                raise StartGGError("Event or set already imported.", 409) from None
            except StartGGError as exc:
                if existing:
                    with self.conn:
                        self.conn.execute("UPDATE startgg_events SET last_error=? WHERE id=?", (str(exc), event_id))
                raise

    async def report(self, bracket: BracketSet):
        sid = bracket.set_id
        games = game_data(self.conn, bracket)
        try:
            if not games or len(games) != sum(bracket.scores):
                raise StartGGError("Incomplete verified game history.")
            _, token = await self.access(bracket.row["importer_id"])
            data = await self.graphql(token, REPORT, setId=sid, winnerId=games[-1]["winnerId"], gameData=games)
            updated = data.get("reportBracketSet")
            if not isinstance(updated, list) or not any(
                isinstance(s, dict) and str(s.get("id")) == sid and s.get("state") == 3 for s in updated
            ):
                raise StartGGError("start.gg did not confirm the set.")
        except StartGGError as exc:
            with self.conn:
                if self.conn.execute("SELECT 1 FROM startgg_sets WHERE set_id=? AND event_id=?",
                                     (sid, bracket.row["event_id"])).fetchone():
                    needs_to(self.conn, sid, f"Report failed. {exc}")
        else:
            with self.conn:
                self.conn.execute("UPDATE startgg_sets SET reported=1,state=3 WHERE set_id=? AND event_id=?",
                                  (sid, bracket.row["event_id"]))
