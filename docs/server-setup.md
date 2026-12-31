# Running your own server

You need a Linux machine with Docker, a domain name pointing at it, and these ports open: TCP 80 and 443 (website and
game API), UDP 7400 (player connections and relay) and, for ROOMS, UDP 6364.

## 1. The main server
```sh
cd server/sloppi
cp .env.example .env        # then edit it
docker compose --profile vps up -d --build
```
Set at least these in `.env`:

| Setting | Example | Why |
| --- | --- | --- |
| `SLOPPI_DOMAIN` | `sloppi.example.com` | Caddy gets the HTTPS certificate for it. One name only |
| `SLOPPI_OLD_DOMAIN`, `SLOPPI_WWW_DOMAIN` | `old.example.com` | Optional. Web pages move to `SLOPPI_DOMAIN`; games that use the old address keep working |
| `SLOPPI_PUBLIC_UDP_HOST` | `sloppi.example.com` | Where games send UDP |
| `SLOPPI_PUBLIC_BASE_URL` | `https://sloppi.example.com` | Turns on secure cookies |
| `FORWARDED_ALLOW_IPS` | `*` | Per-player rate limits behind Caddy. Safe only while port 8080 is bound to 127.0.0.1, the default |

Never commit `.env`. Check it with `curl https://sloppi.example.com/health`. Data lives in the `sloppi_data` volume as
SQLite: back that up. Run one server process per database.

Optional: start.gg, Discord posts, download link and build ids. See [server/sloppi/README.md](../server/sloppi/README.md).

## 2. The rooms server
See [server/rooms/README.md](../server/rooms/README.md). Start the main server first; the rooms server joins its network.

## 3. Your own name on the site
The website's text names `sloppi64.com`, its contact address and our download page on GitHub. Change `CONTACT`,
`RELEASES` and the `/pair` links in `server/sloppi/sloppi_server/web.py`. `SLOPPI_BETA_INVITE` in `.env` says who answers questions: a name on
Discord, or an `https://` link.

## 4. Pointing the game at it
The game uses `https://sloppi64.analogueone.com` unless told otherwise. The setting `gSloppi.ServerUrl` in the game's
config file changes the main server, and `gRmgk.LobbyUrl` changes the rooms server (`wss://<domain>/lobby/ws`). Players
on different servers can't meet.

If you run a public server you are responsible for the personal data on it. [PRIVACY.md](../PRIVACY.md) lists what is
stored.
