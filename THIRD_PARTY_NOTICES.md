# Third-party notices

Sloppi64's own code is under the GNU GPL, version 3 (`LICENSE`). The parts below belong to others.

## Code in this repository

| Part | Where | Copyright | Licence |
| --- | --- | --- | --- |
| [RMG-K](https://github.com/Jay-Day/RMG-K), from [RMG](https://github.com/Rosalie241/RMG) | `client/rmgk/Source` | Rosalie Wanders and the RMG and RMG-K contributors | GPL-3.0: `client/rmgk/LICENSE` |
| [GekkoNet](https://github.com/HeatXD/GekkoNet), RMG-K's fork | `client/rmgk/GekkoNet-main` | Jamie Meyer | BSD-2-Clause: `client/rmgk/GekkoNet-main/LICENSE` |
| [zpp serializer](https://github.com/eyalz800/serializer) | `client/rmgk/GekkoNet-main/GekkoLib/thirdparty/zpp` | Eyal Z | MIT: `LICENSE` in that folder |

These files are unchanged, with Windows line endings. `client/rmgk/UPSTREAM` records the source commit and a hash of each.

`client/port/netplay/rmgk_shim` holds small stand-ins, written for Sloppi64, for headers of RMG-K and
[mupen64plus](https://github.com/mupen64plus/mupen64plus-core) (GPL-2.0-or-later). They declare the same names and types.

`client/` is written for the port layer of [BattleShip-Remix](https://github.com/lucasliet/BattleShip-remix), a fork of
[BattleShip](https://github.com/JRickey/BattleShip), and calls its interfaces. That layer is MIT-licensed:

```text
MIT License

Copyright (c) 2026 JRickey and contributors

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

## Used, but not included here

**The rooms server** is [mupen-rollback-lobby](https://github.com/Jay-Day/mupen-rollback-lobby) by Jay-Day. It has no
published licence. The project owner states that its author gave Sloppi64 permission to use it on 22 December 2026; no written
copy of that permission is included here. This repository does not contain its source: `server/rooms/fetch.py` downloads it from the author, and `server/rooms/sloppi64.patch` holds our
changes, with about 20 lines of the original around them that show where they belong. That permission was given to Sloppi64; ask the author before using the server for anything else.

**Downloaded when you build the client tests:** [nlohmann/json](https://github.com/nlohmann/json) (MIT).

**Server packages from PyPI** are listed in `server/sloppi/requirements.txt`, each under its own licence. `requirements-dev.txt` adds the test tools.

## The game (`game/`)

`game/build.py` downloads these projects at the commits in `game/host.lock`, from their own repositories. We don't host
copies of them.

| Project | Licence |
| --- | --- |
| [BattleShip-Remix](https://github.com/lucasliet/BattleShip-remix), a fork of [BattleShip](https://github.com/JRickey/BattleShip): the PC port layer | MIT (its `LICENSE` lists more notices) |
| [libultraship](https://github.com/Kenix3/libultraship), through [libultraship-remix](https://github.com/lucasliet/libultraship-remix) | MIT |
| [Torch](https://github.com/HarbourMasters/Torch), through [Torch-remix](https://github.com/lucasliet/Torch-remix) | MIT |
| [ssb-decomp-re](https://github.com/VetriTheRetri/ssb-decomp-re), through [ssb-decomp-re-remix](https://github.com/lucasliet/ssb-decomp-re-remix): the decompiled game code | **None published** |

What is in `game/` itself:
- `patches/battleship-remix`, `patches/libultraship` and `patches/torch`: our changes to those MIT-licensed projects.
- `patches/decomp`: our changes to the decompiled game code. A patch quotes the lines around each change, so these contain
  some of that code.
- `pc/twins`, `pc/bind`, `pc/include`, `src`: C versions of routines from Super Smash Bros. and
  [Smash Remix](https://github.com/JSsixtyfour/smashremix), made by decompiling and rewriting them.
- `licenses`: licence texts of parts whose own downloads don't include one. Each file says where the part comes from.

`viewer/web/port.patch` holds the changes to the same projects for a web browser, under the same terms as those in `game/patches`. About half of
it is the WebAssembly port by Thomas Dimson ([turtlesoupy](https://github.com/turtlesoupy)), taken from these commits and changed since:

| From | Commits | Licence | Parts |
| --- | --- | --- | --- |
| [turtlesoupy/BattleShip](https://github.com/turtlesoupy/BattleShip) | `0127244da874` ("wasm: browser port") | MIT, as BattleShip's `LICENSE` above | the Emscripten part of `CMakeLists.txt`; `port/coroutine_emscripten.cpp`, the game's threads; the browser's cases in `coroutine_posix.cpp`, `gameloop.cpp`, `port.cpp`, `port_log.c`, `port_watchdog.cpp`, `PortMenu.cpp` and `renderdoc_trigger.h` |
| [turtlesoupy/libultraship](https://github.com/turtlesoupy/libultraship) | `da288932c067`, `62b750ebf229`, `d4dadec1350b`, `2e7e8f8cca9f`, `8e3b70645df5`, `9fe7085e5bdd`, `d6a125c2fbdb`, `a8953115b0ee` | MIT, `libultraship` in the table below | the libraries for Emscripten and the patch for Prism; OpenGL ES; the window and its size; the start of the sound; loading without threads; the layout of `OSMesg`; the checks of pointers; no frame limiter |

The rest is ours: `port/viewer_control.cpp`, `decomp/src/sys/viewer.c`, keeping places in a match, and copying the threads' stacks.

The original game belongs to Nintendo and HAL Laboratory, and Smash Remix's code to its authors. Smash Remix's routines are
used with the Smash Remix team's permission, as stated by the project owner. Our GPL covers only what we
wrote. We claim no rights over the rest and can't license it to you.

Nothing here or in the download is a ROM, or graphics, sound, models, animations or levels taken from one: the game reads those
from the player's own ROM. If that is the original one, what Smash Remix adds comes from the Smash Remix team's own patch. That patch is not in this
repository or in the download, and we found no licence for it: the player downloads it from the team's page on GitHub, or chooses the file. The
code that applies it is ours (`client/port/netplay/remix_patch.h`). The decompilation writes many of the game's tables as C source: menu positions, colours, attack settings,
staff credits, a debug font and so on. This repository doesn't contain those tables, and the build takes more than 1,100 of them out of
the source it downloads, so that the program reads them from the player's ROM too (`game/romdata.tsv` lists them). What stays in the
program is what belongs to the decompiled code: its constants, start values and short lists of a few numbers, messages and names, lists
of the game's functions, states and commands for the graphics chip, and the numbers that say where things are in the ROM. Some of its
files carry copyright notices of Silicon Graphics, from the N64's system library.

## The website

`server/sloppi/sloppi_server/static/jost-latin.woff2` is the font Jost 3.710, copyright 2020 The Jost Project Authors, under the SIL Open Font
License 1.1 (`jost-OFL.txt` beside it). We cut it down to Latin letters and the weights 700 to 900.

## The Windows download

`game/build.py --package` puts the applicable licence texts, copyright notices and redistribution information for the parts below in the
`licenses` folder, and stops if one is missing. The decompiled game code has none to include. The name in the last column is the file
there. Versions are fixed by `game/host.lock`, the patches in `game/patches`, and the vcpkg commit in
`game/build.py`.

| Part | In | Licence | Text |
| --- | --- | --- | --- |
| Sloppi64's own code | `Sloppi64.exe` | GPL-3.0 | `LICENSE.txt` in the main folder |
| Decompiled game code (above) | `Sloppi64.exe` | None published | |
| BattleShip-Remix, with parts of Ship of Harkinian and Starship | `Sloppi64.exe`, `config.yml`, `yamls` | MIT; its text says that the names in `yamls` come from the decompilation, which it doesn't license | `BattleShip-Remix` |
| libultraship, its Fast3D renderer, StrHash64 and stb_image_write | `Sloppi64.exe` | MIT; MIT; MIT, zlib and BSD-3-Clause; MIT or public domain | `libultraship`, `libultraship-*` |
| RMG-K netcode, its GekkoNet fork and zpp | `Sloppi64.exe` | GPL-3.0, BSD-2-Clause, MIT | `RMG-K`, `RMG-K-*` |
| GekkoNet 14cbd83 with zpp and asio 1.38.1 | `Sloppi64.exe` | BSD-2-Clause, MIT, BSL-1.0 | `GekkoNet`, `GekkoNet-zpp`, `asio` |
| Dear ImGui 1.91.9b (docking) with the ProggyClean font | `Sloppi64.exe` | MIT, MIT | `Dear-ImGui`, `ProggyClean` |
| Font Awesome 4.7.0 font, and IconFontCppHeaders | `Sloppi64.exe` | OFL-1.1, zlib | `Font-Awesome`, `IconFontCppHeaders` |
| stb_image 2.29 | `Sloppi64.exe` | MIT or public domain | `stb_image` |
| glslang 15.4.0 | `Sloppi64.exe` | BSD-3-Clause, BSD-2-Clause, MIT, Apache-2.0, GPL-3.0 with the Bison exception | `glslang` |
| SPIRV-Cross (Vulkan SDK 1.4.304.0) | `Sloppi64.exe` | Apache-2.0 | `SPIRV-Cross` |
| hidapi 0.14.0, used under its BSD option | `Sloppi64.exe` | BSD-3-Clause | `hidapi` |
| Prism 1de0544, thread-pool 4.1.0, nlohmann/json 3.12.0 | `Sloppi64.exe` | MIT | `Prism`, `thread-pool`, `nlohmann-json` |
| LLVM compiler-rt (sanitizer runtime of the LLVM that built it) | `Sloppi64.exe` | Apache-2.0 with LLVM exceptions | `LLVM-compiler-rt` |
| Torch | `torch.exe` | MIT | `Torch` |
| CLI11 2.3.2, TinySHA1, miniz-cpp, miniz 1.15, StrHash64, stb_image 2.30 | `torch.exe` | BSD-3-Clause; ISC-style; MIT; public domain; MIT, zlib and BSD-3-Clause; MIT or public domain | `Torch-*` |
| libgfxd 96fd3b8, spdlog 1.17.0 with fmt, tinyxml2 10.0.0, yaml-cpp 2f86d13 | `torch.exe` | MIT, MIT, zlib, MIT | `Torch-*` |
| SDL 2.32.10 | `SDL2.dll` | zlib | `SDL2` |
| GLEW 2.3.1 | `glew32.dll` | BSD-3-Clause and MIT | `GLEW` |
| spdlog 1.17.0, fmt 12.2.1 | `spdlog.dll`, `fmt.dll` | MIT | `spdlog`, `fmt` |
| tinyxml2 11.0.0 | `tinyxml2.dll` | zlib | `tinyxml2` |
| libzip 1.11.4, zlib 1.4, bzip2 1.0.8 | `zip.dll`, `libz.dll`, `bz2.dll` | BSD-3-Clause, zlib, bzip2 | `libzip`, `zlib`, `bzip2` |
| All parts of `Sloppi64.exe` above, except RMG-K, glslang, SPIRV-Cross, hidapi, asio and the sanitizer runtime | `viewer/wasm/sloppi64.wasm` | as above | as above |
| SDL 2.32.10, tinyxml2 11.0.0, libzip 1.11.4 | `viewer/wasm/sloppi64.wasm` | zlib, zlib, BSD-3-Clause | `SDL2`, `tinyxml2`, `libzip` |
| spdlog 1.16.0 with fmt, zlib 1.3.1 | `viewer/wasm/sloppi64.wasm` | MIT, zlib | `Viewer-spdlog`, `fmt`, `Viewer-zlib` |
| Emscripten 6.0.13, with musl, dlmalloc, and LLVM's libc++, libc++abi and compiler-rt | `viewer/wasm/sloppi64.wasm`, `viewer/wasm/sloppi64.js` | MIT or NCSA; MIT; public domain; Apache-2.0 with LLVM exceptions | `Viewer-*` |
| SDL_GameControllerDB, altered by BattleShip | `gamecontrollerdb.txt` | zlib | `SDL_GameControllerDB` |
| 11 shaders | `f3d.o2r` | MIT and CC0-1.0, listed one by one | `shaders`, `CC0-1.0` |
| Microsoft Visual C++ runtime | `msvcp140*.dll`, `vcruntime140*.dll` | Microsoft's terms, not open source | `Microsoft-Visual-C++-runtime`: our notice with links to Microsoft's terms, not the terms themselves |

**The Linux package** has the same parts, in files without `.exe`, but not GLEW, zlib and Microsoft's runtime. Its libraries are unchanged files of
Ubuntu 24.04, in `lib`: SDL 2.30.0, libzip 1.7.3, tinyxml2 10.0.0, spdlog 1.12.0, fmt 9.1.0, bzip2 1.0.8, libXss 1.2.3 (MIT: `libXss`) and OpenSSL
3.0.13 (Apache-2.0: `OpenSSL-3.0`), which is there for libzip. nlohmann/json is 3.11.3 there. Their texts in `licenses` are the copyright files of those
Ubuntu packages. `Sloppi64` itself also contains curl 8.24.0 (curl licence, like MIT: `curl`) and OpenSSL 3.5.10 (Apache-2.0: `OpenSSL`), built from
their unchanged sources.

Torch also contains small decompressors and graphics converters (`libmio0`, `libyay0`, `libvpk0`, `n64graphics`, `BinaryTools`) that carry
no notice of their own. Torch publishes them as part of its MIT-licensed source; we found no other statement there.

This list is what we found by looking at what is linked and shipped. It is not legal advice.
