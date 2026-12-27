# ROOMS server

ROOMS uses Jay-Day's [mupen-rollback-lobby](https://github.com/Jay-Day/mupen-rollback-lobby), with permission from its
author (see [THIRD_PARTY_NOTICES.md](../../THIRD_PARTY_NOTICES.md)). Its source is not in this repository.

```sh
python fetch.py              # downloads the exact version into ./src and applies sloppi64.patch
echo "LOBBY_PUBLIC_IP=<this server's public IP>" > .env
docker compose up -d --build
```
Start `server/sloppi` first: this joins its Docker network, and its Caddy serves the lobby at `/lobby/ws`. Open UDP 6364.
Rooms live in memory, so a restart empties the list.

Without Docker, with Go 1.26: `cd src && go build ./cmd/lobby-server`, and `go test ./...` for its tests.

The patch lets Sloppi64 clients through the server's version check, and keeps two versions of Sloppi64 that can't play each other out
of one room. After an update of this repository, delete `src` and run `fetch.py` again if `sloppi64.patch` changed.

Never point Sloppi64 at Jay-Day's own live server.
