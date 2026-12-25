# Client

Sloppi64's online code. `game/build.py` copies these files into BattleShip-Remix and compiles them into the game. The
netcode core and the tests also build alone. See [docs/building.md](../docs/building.md).

| Path | What it does |
| --- | --- |
| `sloppi_client.*` | Talks to the server: sign-in, Quick Play, results, presence, uploads, spectating |
| `sloppi_consent.h` | Which uploads the player allows, and which of the server's answers still count |
| `sloppi_secret.*` | Has Windows encrypt the saved sign-in, and keeps refused uploads and ended sign-ins in the registry until the settings are saved |
| `sloppi_adapter.*` | UDP between players: direct connection first, then the server's relay |
| `port/netplay/netplay_gekko.cpp` | Starts and runs a match session, desync checks, spectating, replay recording |
| `port/netplay/rmgk_core_shim.cpp`, `rmgk_shim/` | Fits RMG-K's netcode to the game |
| `port/netplay/rmgk_lobby*` | ROOMS: connection and messages |
| `port/netplay/netplay_lobby*` | Direct-IP lobby |
| `port/netplay/netplay_telemetry.*` | Match statistics and replay files |
| `port/netplay/match_start.*` | How a match starts, as bytes: the head of a replay file and of a live stream |
| `port/netplay/netplay_sanitize.*` | What a log or replay upload may hold, and the one place that sends one |
| `port/input/raphnet_*` | Reads raphnet N64 adapters directly |
| `test/` | The online client's test, with the test in the place of the server; `test_with_server.py` runs it with the real server code. `test_rom_layout.cpp` tests how tables are read from the ROM |
| `rmgk/` | Unchanged RMG-K and GekkoNet source |

## What the game keeps about upload choices
A press on a switch goes into the registry first (`HKEY_CURRENT_USER\Software\Sloppi64`), then into the settings file, then to the server. Both
places on the PC keep which friend codes have turned which uploads off until the server has confirmed it. The registry also gets a number for
an ended sign-in, until the settings file no longer has that sign-in. Known limits:
- A write counts only if Windows confirms that it is on the disk. If neither place can be written, the game says so and tries again while it is
  open. Closing it then loses the choice, unless the server has heard it.
- Nothing can tell the player if the game or the PC stops in the instant before the first of these is written.
- A game older than beta5 on the same PC knows only the file and can replace it. Then the choice is only in the registry.
- The registry entries have a hash of the settings file's real path in their names. If Windows doesn't know that two names mean one folder, as
  with a network folder opened by its name and by its address, each name has entries of its own.
- One copy of the game owns the settings, by a lock file (`sloppi_auth.json.lock`) that Windows removes when that copy ends; after a power cut the
  empty file can stay and does no harm. A copy that loses it, as when a network folder is gone for too long, says nothing more about uploads
  to the server. The next owner does, with what was written down.
- Signing out doesn't wait for an "off" that the server has not confirmed. The game sends it once that account signs in there again.
- An "on" that the server doesn't confirm is taken back: the game sends an "off" for it. That can turn off an "on" made elsewhere in between.
- An "off" that beta4 or older saved in its settings file, but could not tell the server, is not carried over. The switch shows what the account says.
- An open game hears of a change on the website when a match is set up, before each upload and at a sign-in, not at once. Whether the inputs are
  recorded is decided a moment before the battle: if the answer comes just then, that match has a permission but no replay.
- If the game can't read what it saved in either place, it turns both uploads off once for every account that signs in on that PC from then on.

Names starting `syNet` or `remix_` belong to the game or the port. In comments, paths that start with
`decomp/` or `port/` are in the patched tree that `game/build.py` makes (`build/game/tree`).
