# The replay page

REPLAYS in the game opens this page in the player's own browser. Everything runs on the player's PC: the game hands out the page, the engine
and its own data on 127.0.0.1 (`client/port/netplay/viewer_server.cpp`), and nothing goes to a server.

| Path | What it is |
| --- | --- |
| `page` | The page: timeline, moments, tools, list of replays. It holds no game code |
| `engine` | What the page asks an engine for, the real game behind those calls, the reader for replay files, and a made-up game for the tests |
| `web` | The changes that make the game an engine for the browser, how it is compiled, and the check that it calculates like the desktop game |
| `test` | Tests with Chrome. `test_game.mjs` needs a built engine, your own game folder and a replay |
| `serve.mjs` | The page without the game, for working on it: `node viewer/serve.mjs` |

`python game/build.py --package NAME --viewer EMSDK` builds the engine and packs it with the game: [docs/building.md](../docs/building.md).
