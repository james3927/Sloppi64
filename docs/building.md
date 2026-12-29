# Building

## What you can build
| Part | Needs |
| --- | --- |
| The game (Windows) | See below |
| The game on Linux, an experiment | See "The game on Linux" |
| Server and website | Python 3.10 or newer; tested with 3.12 |
| Rooms server | Python and Git to download the source; Docker, or Go 1.26 |
| Client netcode core and tests | CMake 3.24+, a C++17 compiler (Clang on Windows, Clang or GCC on Linux), internet access on first configure |

### The game
You need Windows 10 or 11 (x64), about 10 GB of free space, an internet connection, and:
- [Git](https://git-scm.com/download/win) and [Python](https://www.python.org/downloads/) 3.10 or newer;
- [Visual Studio Build Tools 2022](https://visualstudio.microsoft.com/downloads/) with **Desktop development with C++**;
- [LLVM](https://github.com/llvm/llvm-project/releases) (Clang), [CMake](https://cmake.org/download/) 3.24+ and
  [Ninja](https://github.com/ninja-build/ninja/releases), all on `PATH`.

```sh
python game/build.py --package Sloppi64
```
It fetches fixed versions of everything else, patches, compiles, and leaves a folder to play from in
`build/game/Sloppi64`. The first run builds the libraries too, so it takes much longer than later ones. No ROM is needed
to build. Start `Sloppi64.exe` and choose your own ROM when asked, the original Super Smash Bros. (US version) or Smash
Remix 2.0.1; the game makes `Sloppi64.o2r` from it.
**Never share that file or put it in a package.** If the path to this folder is long, add `--work` with a short one.

**With the replay page.** REPLAYS needs the game a second time, compiled for a web browser. Install
[Emscripten](https://emscripten.org/docs/getting_started/downloads.html) 6.0.13 with its `emsdk` (`emsdk install 6.0.13`, then `emsdk activate 6.0.13`;
about 2 GB), and give the build that folder:
```sh
python game/build.py --package Sloppi64 --viewer path/to/emsdk
```
The first time this takes about half an hour more. The engine carries the id of the `Sloppi64.exe` that was just built and plays only that
program's replays, so the two always belong together. Without `--viewer` you get the same game without the REPLAYS button. Its tests need
Node.js 22 or newer and Chrome: `node --test viewer/engine/test_engine.mjs viewer/test/test_logic.mjs viewer/test/test_page.mjs`.
On Linux the page comes from a finished Windows package: `--viewer-from Sloppi64.zip`. That works only for a Linux program that took over
the play id of that Windows program (`client/port/netplay/build_id.h`), because the page plays that program's replays and no other's.

**The original game's tables.** The decompilation writes many tables of the N64 game as C source: menu positions, the debug font, staff
credits and so on. The build empties them, and the game fills them from the player's ROM when it starts. `game/romdata.tsv` lists each
one with its place in the ROM, and `game/romdata.py` explains the list. If you change a listed table in the source, the build stops.

**What is checked.** The projects, vcpkg and the libraries CMake downloads are fixed to git commits, and `vcpkg.exe`, vcpkg's own
downloads and stb_image to hashes. `vcpkg.exe` is started only after its hash and Microsoft's signature are right. A folder that is
used again is first compared with its commit, file by file, and every source is compared once more before packaging; the build stops if
something was changed. Your compiler, Windows SDK, CMake, Emscripten and Python are whatever you installed, so two builds are never byte for byte
the same.
`--vcpkg` uses your own vcpkg as it is, for development only.

The program keeps the folder names it was built in, inside its error messages. To share a build, clone this repository into a
folder that says nothing about you, such as `sloppi64` at the top of a drive, not under your user folder. The script warns you if you forget.

```sh
python game/build.py --release --package Sloppi64
```
`--release` is for a build you want to publish. It needs a clean checkout and a new build folder, builds every library from its source
instead of taking it from your vcpkg cache, and drops environment variables that change what compilers, CMake or vcpkg do. The package gets
Microsoft's Visual C++ runtime DLLs from your Visual Studio. Microsoft allows that under the terms of a Visual Studio licence, such as the
free Community edition's: check that you have one.

**What a release build trusts.** Your PC. `--release` makes sure that the source is the commit's and that the downloads are the pinned
ones. It doesn't check Windows, or the Visual Studio, LLVM, CMake, Ninja, Git and Python it finds on `PATH`, the Emscripten folder you name with `--viewer` (only its version), a script you name with
`--vcvars`, your proxy settings, or what those tools read from your user profile. Any of them can change the result, so build a release on
a PC that you trust and keep for such work.

**Releases and updates.** Soon after it starts, a released game asks GitHub whether a higher release number than its own is out, unless the
player turned that off or the game runs without a player (`PRIVACY.md` says when it doesn't ask). It refuses an update that isn't signed
with one of the two keys it was built with. The number, the name and the public halves of the keys are in `game/version.json`; the private
halves are never in a repository. `--release` stops without a number and exactly two different, valid P-256 keys. It can't tell whose keys
they are: it prints both, to compare in full with the ones you made. Every other build has number 0 and never looks for updates. To publish
your own version of the game, put your own number and keys (x and y as 128 hex digits) in that file, and your own address in
`SloppiUpdater.cpp`, which `game/patches/battleship-remix/zz-updater.patch` adds, and for Linux in `client/port/netplay/release_notice_ui.cpp`.

**Playing online with your own build.** Rollback needs both players to run the same program, so every build gets its own
build id and builds with different ids refuse to play each other. Two people who each compile the same source also get
different ids: build once and share the folder. The public server's Quick Play accepts only the released build. To play
there, use the download; to try your own build online, [run your own server](server-setup.md).

How the game is put together, and what is in `game/`: [game/README.md](../game/README.md).

### The game on Linux
An experiment: so far it has run on a server with Ubuntu 24.04 and Clang 18, not on a real PC. You need Git, Python 3.10+,
Clang, CMake 3.24+, Ninja, pkg-config, binutils, and the development packages `libsdl2-dev libzip-dev zipcmp zipmerge ziptool nlohmann-json3-dev
libspdlog-dev libtinyxml2-dev libopengl-dev libudev-dev libbz2-dev libssl-dev`, and Make, Perl and xz for the next part. Then:
```sh
python3 game/build.py --package Sloppi64-linux
```
This makes the folder and `Sloppi64-linux.tar.gz` beside it, with `SHA256SUMS-linux.txt`. Such a build can play online only with exact copies of itself.

Online play uses libcurl with WebSocket, which Ubuntu 24.04's libcurl is built without. The script downloads the source of curl 8.24.0 and OpenSSL 3.5.10,
checks both against fixed hashes, and builds them into the program.

**To play with a Windows version.** Rollback needs both players to calculate the same fight. We give out a Linux version only after it was tested
for that against the Windows program, with thousands of recorded matches compared in every step. It is made from the same commit, with the finished Windows package:
```sh
python3 game/build.py --release --package Sloppi64-NAME-linux --viewer-from Sloppi64-NAME.zip
```
`--viewer-from` reads the play id of the Windows program (`client/port/netplay/build_id.h`), builds the Linux program with it, and copies the replay page, which
plays only that program's replays. The Windows package has to be made with `--viewer`. **Without such a test, don't use this to play with others:** if the
two programs differ anywhere, both players see another fight, and the match counts for nobody. `--release` also gives the program its number, so that it can say when a newer one is out.

The package has in `lib/` the libraries that a plain Ubuntu desktop or another system it is meant for lacks. The script stops if the program needs one that it doesn't know, if it needs a newer glibc or
libstdc++ than the systems that `game/linux/README.txt` names, and if a file in the package holds the path of somebody's home folder: build outside of it, such as in
`/var/tmp/sloppi64`. A release takes compiler and library folders from the system, or from `CPATH`, `LIBRARY_PATH`, `LD_LIBRARY_PATH`, `PKG_CONFIG_PATH` and
`CMAKE_PREFIX_PATH` if you set them. `start.sh` starts the game and names what is missing.

### Server
```sh
python -m pip install --require-hashes -r server/sloppi/requirements-dev.txt
cd server/sloppi
python -m pytest -q
python -m uvicorn sloppi_server.app:app --host 127.0.0.1 --port 8080
```
Open <http://127.0.0.1:8080>. For a public server see [server-setup.md](server-setup.md).

### Client netcode
```sh
cmake -S client -B build/client -G Ninja -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_BUILD_TYPE=Release
cmake --build build/client
ctest --test-dir build/client --output-on-failure
```
On Windows, install LLVM and the Visual Studio Build Tools (C++ workload), put LLVM's `bin` folder on `PATH`, and add
`-DCMAKE_RC_COMPILER=llvm-rc` to the first command.

CMake downloads nlohmann/json at a fixed version. This builds:
- `rmgk_core`: RMG-K's netcode with its GekkoNet fork and our adapter for it, as a library. It has no test of its own;
  the game links it;
- `test_netplay_lobby`, `test_netplay_sanitize`, `test_sloppi_client`, `test_match_start`, `test_recording`, `test_rom_layout`, `test_remix_patch`,
  `test_rmgk_lobby_proto`, `test_raphnet_raw`, `test_log_peer`, `test_sloppi_ping`, `test_sloppi_link`, `test_sloppi_watch` and `test_replay_keep`:
  tests for direct-IP play, what a debug log may hold, the online client (upload settings and the saved sign-in), how a match starts as
  bytes, what is recorded of a match, how tables are read from the ROM, how the Remix ROM is made from the original one, rooms messages, the
  raphnet adapter protocol, how the log names other players' addresses, the check of a slow connection, the website's Watch links, watching,
  and which replays stay on the PC. They use loopback, simulated devices or answers written in the test, and no server.

One more test runs `test_sloppi_client` together with the server's own code, on your PC only and with made-up accounts:
```sh
python -m pip install --require-hashes -r server/sloppi/requirements-dev.txt
python -m pytest -q client/test
```

### Repository checks
```sh
python -m pip install --require-hashes -r scripts/requirements.txt
python -m pytest -q scripts game
python scripts/check_public.py
```
