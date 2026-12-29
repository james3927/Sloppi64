# The game as an engine for the replay page
The same source as `Sloppi64.exe`, compiled to WebAssembly. The page drives it through `viewer/engine/game.mjs`.

    python viewer/web/build.py TREE GAME WORK --emsdk EMSDK [--play-id ID]    # WORK/engine: sloppi64.js and .wasm, about 10 MB
    node viewer/serve.mjs 8640 --game PLAY --wasm WORK/engine                    # the page with real replays, on this computer only
    node viewer/web/check.mjs TRACES --game PLAY --wasm WORK/engine --jumps      # is every step the same as in the desktop game?

- **TREE** is the patched source in the build folder of `game/build.py`, and **GAME** the folder `game` that belongs to it. There the original game's tables are already emptied, so the engine holds nothing from a ROM. It fills them from the player's game archive when it starts, as `Sloppi64.exe` does. `game/build.py --package NAME --viewer EMSDK` does all of this for a package.
- **PLAY** is a Sloppi64 folder of the same version that was opened once with the player's ROM.
- **EMSDK** is Emscripten 6.0.13. The first build takes about half an hour, most of it SDL's own checks; later ones two minutes.
- **ID** is the play id: `stamp` in the start-up line of the release's log. `game/build.py` works it out from `Sloppi64.exe`. The engine then plays that release's replays. Give it only after `check.mjs` found no difference.

| File | Holds |
|---|---|
| `port.patch` | the changes to the game's source for a browser, on top of all other patches. **The desktop program never sees it**; the replay page in the players' download is made with it |
| `build.py` | applies it and compiles; also changes a few declarations in our C files, because WebAssembly checks a function's type at every call |
| `check.mjs` | plays recordings in a hidden Chrome and compares each step with what the desktop game wrote |

## How it works
- **The page sets the pace.** The game sleeps between two steps. The page wakes it for as many steps as it wants, with or without a picture (`port/viewer_control.cpp`).
- **Going back uses the game's own rollback snapshots** (`decomp/src/sys/viewer.c`): about 6 MB per place, 3 ms to keep, 3 ms to go back. They also hold the game's threads, so places before "GO" work too. Beside the snapshot, each place also keeps which text layer draws what (for the music title).
- **The match never leaves for the results screen.** One could not come back from there.
- **All memory lies above 0x10000000.** The drawing code knows N64 addresses by their size, and a small pointer would be taken for one.
- No network: the online code is compiled in, because it reads a replay's rules, but it has nothing to connect with.

About half of `port.patch` is the WebAssembly port by Thomas Dimson (turtlesoupy) for BattleShip and libultraship, August and September 2026, MIT. `THIRD_PARTY_NOTICES.md` names each commit and part.
