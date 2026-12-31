# Game

Everything needed to turn the public PC port of Smash Remix into Sloppi64. Build it with `python game/build.py`:
[docs/building.md](../docs/building.md).

| Path | What it is |
| --- | --- |
| `build.py` | Fetches, patches, compiles and packages |
| `host.lock` | The upstream projects and their exact commits |
| `version.json` | The release's number and name, and the public keys its updates are signed with. Only `--release` builds use it |
| `patches` | Our changes to each project, one folder each, applied in name order |
| `romdata.py`, `romdata.tsv` | Take the original game's tables out of the downloaded source, and say where each is in the ROM |
| `port` | Fills those tables from the player's ROM when the game starts |
| `test_build.py` | Tests of what the build refuses |
| `licenses` | Licence texts for the download that its parts don't bring themselves |
| `pc/twins` | "Twins": 1,037 C versions of game routines, meant to behave like the original. Most were compared with it in an emulator, not all. Each replaces the port's own version |
| `twins.csv` | Which port functions each twin replaces |
| `pc/bind`, `pc/include` | How the twins find the port's functions and data |
| `src/remix`, `pc/bulk-*` | Headers three groups of twins share |
| `triplets` | How vcpkg builds the libraries |

**How it works.** A patch wraps the port's version of a function in `#ifndef SRD_OVERRIDE_<name>`, and the build defines
that name when a twin replaces it. The twins are written for the N64's memory layout; `rmx_pc.h` maps that to the PC's.
Tables that belong to the ROM are read at run time from the archive the game makes from the player's ROM: by the twins one value at a
time, and for the decompiled code by filling the tables that the build has emptied.

**The replay page.** `build.py --viewer` compiles the same source once more for a web browser and packs it with the page:
[viewer/README.md](../viewer/README.md). Without it the game has no REPLAYS button, and nothing else changes.

**Changing things**
- Online code: edit `client/`, not the patches.
- A twin: edit its `.c` file. Twins are compiled with extra run-time checks (`-fsanitize=undefined`).
- Port or game code: edit `build/game/tree`, make a patch of your change with `git diff --no-index`, and add it to the folder
  for that project. Name it so that it sorts after the patches it depends on.
- Both players must run the same build, so any change means a new build for everyone who plays together.

Some comments name tools such as `make_twin.py` or "gates". Those are our own generators and test rig. They are not in this
repository and the build does not use them.

**Never add** a ROM, a `.o2r` file or anything extracted from one.
