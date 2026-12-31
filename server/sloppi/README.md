# Sloppi64 online server

The Sloppi server hosts the Sloppi64 website and game API. It handles friend codes
(`TAG#NNN`), WebSocket presence, Direct pairing, Quick Play, UDP rendezvous and relay
(`UDP :7400`), match verification, ratings and opt-in replay and debug uploads.

Quick Play defaults to Ranked on Dream Land. Unranked players can request
Dream Land, Battlefield or Final Destination. Only verified Ranked games
affect Glicko-2 and W-L. See the [Quick Play protocol](../../docs/quick-play-protocol.md)
for pairing, results and compatibility with older clients.

## Local testing (no Docker required)
```bash
cd server/sloppi
python -m pip install --require-hashes -r requirements-dev.txt
python -m pytest -v
uvicorn sloppi_server.app:app --host 127.0.0.1 --port 8080
```

## Player website

Open [the local home page](http://127.0.0.1:8080/) in a browser. Create an
account at `/register` or sign in at `/login` with your tag and password. Use the full friend code if multiple
players share a tag. The game itself signs in with a code from `/pair`.
At `/account` you can see your friend code, ratings and results, change upload
preferences, turn off that others watch your matches, manage start.gg or delete your account. Deletion asks for the
password again and signs out all sessions. The public `/leaderboard` shows
up to 50 ranked players, with tabs for Global, US and AU. The old Unranked and Direct boards have no tab:
open them with `?mode=unranked` or `?mode=direct`.
The tournament desk at `/to` uses the same sign-in, and so does `/live`, the list of matches that are being played now (without the ones
that a player hides; a tournament match shows only to the player who imported its event).

After a release, set `SLOPPI_DOWNLOAD_URL` to its download page and `SLOPPI_CURRENT_BUILD_ID` to its
netplay build ids, comma-separated (decimal or `0x` hex). A build has a second id when its RMG-K netcode is on
(`SSB64_NET_CORE=rmgk`), so list both. On a build mismatch, the player on any other build
is told a newer Sloppi64 is out, with the URL. With only the URL set, both players are pointed at it.
With both set, Quick Play, friend codes, friend rooms and start.gg sets also refuse any other build, with the same link, instead of letting
it wait forever.

Two programs can share a build id once tests have shown that they calculate every fight the same, for example a Linux and a
Windows version. Which program each player had is stored with every match: `matches.p1_exact_id` and `p2_exact_id`, and
`match_players.exact_id` for friend rooms. NULL means a match from before the server knew. If such a pair turns out not to match after
all, put the exact id of one of them into `SLOPPI_SEPARATE_EXACT_IDS` (same form, its `rmgk` form too) and restart: from then on it is
matched only with itself, in Quick Play, by friend code, in friend rooms and in start.gg sets.

`SLOPPI_OWNER_ID` (off by default) is the `users.id` of the server's owner. That account gets a list of recordings at `/recordings`, linked
under My account; any other signed-in player gets a 404, and a guest is sent to sign in. With it set, the website's question about replay uploads says that the owner
can watch them. Only players who turn replay uploads on with that text are in the list, with what they upload from then on, until they turn
uploads off. Turning them on in the game does not count: its text does not say it. The other players in such a match may not have agreed: they
are named only if they did, and otherwise "another player". Matches of anyone who has "Let others watch my matches" off, or who has deleted their account, are left out. Delete your own copies when you
no longer need them. Publish the privacy page that says so first.

The players' agreements are in the database and belong to whoever `SLOPPI_OWNER_ID` names. So changing the id, or clearing it and setting it
again, hands over the earlier agreements. When the owner becomes another person, clear them before you set the new id. Players then agree
again by turning replay uploads off and on:

```sh
docker compose stop sloppi-server
docker compose run --rm --no-deps sloppi-server python -c "import sqlite3; from sloppi_server.config import Settings; c = sqlite3.connect(Settings.from_env().db_path); print(c.execute(\"UPDATE users SET owner_view_id = '', owner_view_since = NULL WHERE owner_view_id != ''\").rowcount, 'cleared'); c.commit()"
# now set the new SLOPPI_OWNER_ID in .env
docker compose up -d sloppi-server
```

Behind Caddy, set `FORWARDED_ALLOW_IPS=*` in `.env` (read by uvicorn) so the server sees each player's IP
from `X-Forwarded-For`. Without it every request comes from Caddy's container, and the per-IP limits (web
sign-in, `/pair`, `/v1/device/start`: 10 codes per IP and 300 in total per minute) act as one shared limit.
Only do this while port 8080 is bound to 127.0.0.1, or anyone could pick their own IP.

Discord queue ping (off by default): set `SLOPPI_DISCORD_WEBHOOK` to a channel webhook URL, and the server posts
once when a player has waited `SLOPPI_DISCORD_QUEUE_WAIT_SECONDS` (default 30) in a Quick Play queue (queue and
tag, no friend code). Leaving, matching or re-joining before then posts nothing for that wait. Optional
`SLOPPI_DISCORD_MENTION=<@&ROLE_ID>` pings that role; tags can never ping or format.
With the webhook set, the server also posts a daily ranked summary at `SLOPPI_DISCORD_DIGEST_TIME` (default
`20:00`) in `SLOPPI_DISCORD_DIGEST_TZ` (default `Europe/London`): the top 10 with rank moves since the last
summary, new ranked players and the number of verified ranked matches. No post on a day without ranked matches.
Set the time to empty to turn only the summary off.

Set `SLOPPI_PUBLIC_BASE_URL` to the public HTTPS origin in production, even
when start.gg is disabled. This enables Secure cookies behind the proxy.
The HttpOnly, SameSite=Lax cookie holds a random session ID. SQLite stores
its hash and uses `SLOPPI_TOKEN_TTL_SECONDS` for expiry. Signing out revokes
that session. Web forms carry a session-bound CSRF token. Reload any open
forms after a server restart. The game API still uses bearer authorization.

Uploads need the player's consent, which each account sets for replays and debug logs. The database gives each setting a new random id with
every change (`db.py`, `update_privacy`), and an upload has to name the id under which its match was played.

**Before an update of the server, stop every old one that uses this database.** Older server code can't check these ids.

**A backup of the database that you put back** is out of date: it says "on" for players who have turned uploads off since, and old sign-ins, old
start.gg links and accounts that were deleted since are back. `prepare_backup` deals with these on a copy, before the server sees it:
```bash
docker compose stop sloppi-server && docker compose run --rm --no-deps sloppi-server sh -c '
  set -e; cd /var/lib/sloppi; test ! -e replaced; rm -f restored.db*; cp backups/NAME.db restored.db
  cd /app; python -m sloppi_server.prepare_backup /var/lib/sloppi/restored.db --replaced /var/lib/sloppi/sloppi.db
  cd /var/lib/sloppi; mkdir replaced; mv sloppi.db* replaced/; mv restored.db sloppi.db' && docker compose up -d sloppi-server
```
The server starts only if every step worked. If one did not, read what it says; everything up to `mkdir` can be done again. Afterwards uploads
are off for every account, everybody has to sign in again, and the accounts are deleted again that the replaced database knows as deleted.
"Let others watch my matches" stays off for every account that has it off in the replaced database.

**No start.gg account is linked any more.** Organisers have to link theirs again under My account before results go to start.gg. Tell them.

The server keeps the random ids of deleted accounts in a list, and `prepare_backup` hands it on from the replaced database to the copy. So put
backups back only with these steps, also if you try one after the other. If the replaced database can't be read, or if you undo a deletion on
purpose, say `--without-replaced` instead of `--replaced ...`: then accounts that were deleted since the backup are back, and later backups can
bring back others that only the replaced database knew as deleted. Then nobody knows either who has turned watching off since the backup.

**Everything else is as in the backup, so other older data comes back:** for example passwords that were changed since, and start.gg events that
were removed since. Move all files that begin with `sloppi.db`, as here: SQLite can keep the newest changes in a second one. `replaced` still
has the old data. Delete it once you don't need it any more.

The web forms allow five password checks per account and 20 per client IP
in a rolling minute. These counters live in the server process. Behind a
reverse proxy, configure Uvicorn to trust forwarded addresses only from
that proxy so players have separate IP limits.

## Local Docker (localhost-only, safe internal test)
```bash
cp .env.example .env
docker compose up -d --build
curl http://127.0.0.1:8080/health
```

## VPS deployment (automatic HTTPS via Caddy)
1. Point your domain (e.g. `sloppi.example.com`) at the VPS IP.
2. Open `TCP 80/443` and `UDP 7400` in the VPS firewall.
3. Set `SLOPPI_DOMAIN` and `SLOPPI_PUBLIC_UDP_HOST` in `.env`, then run:
```bash
docker compose --profile vps up -d --build
```

## Reports

Two read-only programs for a look at a running server. Neither prints a name, a friend code, an address or a message of the log.
From this folder:

```bash
docker compose exec -T sloppi-server python -m sloppi_server.day_report --db /var/lib/sloppi/sloppi.db --since 24
docker compose logs --since 24h sloppi-server 2>&1 | python3 sloppi_server/log_report.py
```

`day_report` counts accounts, matches and uploads, and lists up to ten match ids per problem. `log_report` counts tracebacks, errors and
warnings, and says how many lines of the server's log it read. Each exits with 1 when something needs a look. `log_report` exits with 2
when it read no line of the server's log at all, which says nothing about the server: look at the folder and at Docker.

## start.gg tournaments

Run one Sloppi process per database. Presence, readiness, the UDP relay, and
the shared start.gg request budget live in that process. Ordinary Sloppi
matches work without configuring start.gg.

1. Register the public callback path `/v1/startgg/oauth/callback` in the
   [start.gg OAuth application](https://developer.start.gg/docs/oauth/oauth-overview/).
   Set `SLOPPI_PUBLIC_BASE_URL` to the public HTTPS origin and
   `SLOPPI_STARTGG_REDIRECT_URI` to the full registered callback URL.
2. Supply `SLOPPI_STARTGG_CLIENT_ID`, `SLOPPI_STARTGG_CLIENT_SECRET` and
   `SLOPPI_TOKEN_ENC_KEY` through the server environment. Generate the Fernet
   key once with `cryptography.fernet.Fernet.generate_key()` and keep it
   across restarts. Losing the key requires relinking. Keep callback and
   WebSocket query strings out of access logs.
3. On `/account`, choose **LINK START.GG** and approve access in the same
   browser within ten minutes. Sloppi requests
   `user.identity tournament.manager tournament.reporter` and returns you
   to your account. Use **UNLINK** to remove the stored tokens. Older game
   clients can still use the device-code endpoints.
4. Open `/to` as the organizer. Import a start.gg event URL
   or `tournament/<t>/event/<e>`, then review the set counts and attention
   list. The linked organizer must appear as the tournament owner or in
   its admin list. Only the importer can manage that import.

Sloppi polls every 30 seconds by default (`SLOPPI_STARTGG_SYNC_SECONDS`).
`SLOPPI_STARTGG_RATE_LIMIT` controls the shared token bucket, default 60
requests per minute, maximum 80. A 429 pauses upstream requests for
`Retry-After` seconds or one minute. Only complete snapshots replace cached
bracket data. The server pairs singles with two known start.gg users.

The first stage in the list opens the set. The previous loser chooses each
subsequent stage. Only matching game reports with a winner advance the score.
On completion Sloppi submits each verified game's entrant ID and remaining
stocks using the importer's account. Check `/to` before manually reporting
a failed or interrupted submission. Sloppi never retries a potentially
successful mutation automatically. A missing second report goes to the
organizer after 90 seconds. With no reports, the deadline is the configured
game length plus 90 seconds from pairing.

### Local start.gg mock

From `server/sloppi/tests`, run `python -m uvicorn mock_startgg:app --port 8091`.
The default fixture is `fixtures/startgg_event.json`. Set `MOCK_STARTGG_FIXTURE`
to a different JSON file to replace it. Configure Sloppi with these local endpoints.

| Variable | Local endpoint |
| --- | --- |
| `SLOPPI_STARTGG_API_URL` | `http://127.0.0.1:8091/gql/alpha` |
| `SLOPPI_STARTGG_OAUTH_AUTHORIZE_URL` | `http://127.0.0.1:8091/oauth/authorize` |
| `SLOPPI_STARTGG_OAUTH_TOKEN_URL` | `http://127.0.0.1:8091/oauth/access_token` |

Use a separate local database and Fernet key. For local OAuth supply dummy
client settings and point the public base and callback at local Sloppi.
The mock issues identities for user 1001. For two clients, enable
`SLOPPI_STARTGG_TEST_LINK=1` **only on an isolated test server**. With each
Sloppi bearer token, POST `startgg_user_id`, `gamer_tag` and a dummy
`access_token` as JSON to `/v1/startgg/test/link`. This bypasses identity
verification. Link users 1001 and 1002, then use 1001 or separate organizer
1000 to import `tournament/remix-weekly/event/singles`. Inspect the mock's
`GET /_mock/reported` for set `s1`. The automated suite injects transports
and needs no running server or live credentials.
