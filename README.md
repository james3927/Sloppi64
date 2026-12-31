<p align="center"><img src="brand/sloppi64_logo_transparent.png" width="520" alt="Sloppi64"></p>

# Sloppi64

Sloppi64 is a Windows PC port of **Smash Remix 2.0.1** with online play built in: rollback netcode, ranked matchmaking,
rooms and tournaments. It is in **beta**. There is also a first version for **Linux, as an experiment**.

You need your own ROM: the original Super Smash Bros. for the N64 (US version) or Smash Remix 2.0.1. Either gives you the same
game. Neither this repository nor the game's download contains a ROM, or graphics, sound, models, animations or levels from one. The program is built from decompiled game code:
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) says what that means.

## What is in this repository

| Folder | What it is | Can you build and run it from here? |
| --- | --- | --- |
| `server/sloppi` | The online service and website: accounts, Quick Play, ratings, relay, tournaments (Python) | Yes |
| `server/rooms` | Set-up for the ROOMS server, which is Jay-Day's lobby server (Go) | Yes; a script downloads its source |
| `game` | Our changes to the game, our C versions of Smash Remix's routines, and the script that builds `Sloppi64.exe` | Yes, on Windows; on Linux as an experiment |
| `client` | The game's online code: server client, lobby, netcode glue, raphnet adapter input, vendored RMG-K netcode (C++) | Yes: built into the game, and its tests build alone |
| `viewer` | The replay page: the page itself, the changes that turn the game into an engine for the browser, and their tests | Yes, with Emscripten |
| `docs` | Playing, building, running a server, the Quick Play protocol | |
| `scripts` | The check that keeps personal data, secrets and ROM content out | Yes |
| `brand` | The Sloppi64 logo and icon | |

`python game/build.py` downloads the PC port and the decompilation this is based on from their own public repositories,
applies our changes and builds the game. It needs no ROM: you choose yours the first time you play.

## What works

- **Quick Play**, ranked or unranked, with separate Global, US and AU queues and ladders.
- **Friend Code** matches, and **ROOMS** for 2 to 4 players with passwords and invites.
- Shared online character and stage select, with rematches.
- **Rollback netcode** (RMG-K's), with input delay chosen from your ping.
- A relay when two players can't connect directly.
- **WHO'S ONLINE**, and watching a live match in the game.
- **Tournaments** through start.gg: import an event, play your set in the game, results reported for you.
- **REPLAYS:** your own online matches in your web browser, played again by the game itself, with other cameras, hit boxes and bookmarks.
- Website with leaderboards, match history, and replays if you turn uploads on.
- raphnet N64 adapters are detected and read directly.
- First-run set-up that checks your ROM and builds the game files from it. With the original ROM it also needs the Smash Remix team's patch, and
  offers to download it from their page on GitHub.
- On Windows the game can update itself: it asks first, and refuses updates that aren't signed with one of our keys. On Linux it only says
  that a newer version is out.

How it was checked: beta6.1 passed all 42 checks of the project's own test run, 20 of them in a clean Windows (online
matches, hits in 2- to 4-player games, relay, rooms, spectating, first run, start-up, updates). On Dream Land 1v1, 1,171 of
1,172 recorded matches play out exactly as they do in the N64 emulator core of RMG-K. The recordings and the test rig are not
part of this repository.

### Not tested yet
- The replay page in other browsers than Chrome.
- The Linux version on a real PC, with a screen, sound and a controller. So far it ran on a server with a virtual screen.
- Two players on two different home networks. Online tests so far ran two copies on one PC.
- The download and the update on a PC with somebody else's antivirus, with sound, a real controller and a real graphics card. Both were
  tested in a clean Windows with none of these.
- A real raphnet adapter with the latest R button fix (tested with simulated input only).
- Stages other than Dream Land, and modes other than 1v1, compared with the original in an emulator.

### Not in this build
- Playing against people on RMG-K or another emulator. You can't do that in this version. Play against RMG-K is planned for later, with no
  date and no promise.
- Watching matches on the website.

<!-- decomp progress: start -->
## Smash Remix decompilation

We are rewriting the code of Smash Remix 2.0.1 in C that people can read, checking it against the original, and building it into Sloppi64.
It is counted in routines: Remix's own, and those of the original game that Remix changes.

| Step | Routines | |
| --- | ---: | ---: |
| 1. Written in C | 2,698 of 2,698 | all |
| 2. Compared with the original while it runs, one routine at a time, no known difference that matters | 2,616 of 2,698 | 96 % |
| 3. **Also built into Sloppi64** (beta6.1) | **1,155 of 2,698** | **42 %** |

- **Dream Land, 1 against 1, four stocks, no items,** was our first goal: 92 % of the checked Remix code that runs there is built into beta6.1.
- **The rest of Smash Remix is in the game too.** Where our C is not built in yet, Sloppi64 uses BattleShip-Remix's own C version.
- **Step 3 counts what is built in, not what is proven there.** A routine is left out when our notes name a difference in Sloppi64's copy, even a harmless one. But some copies are changed for the PC, and not every copy has been checked. We also compare the game with recorded matches, so far only on Dream Land, 1 against 1.
- **The last round of tests for step 2 is finished.** The numbers can still go down as well as up. The comparisons run in an emulator, not yet on a real N64.
- The goal is C that behaves the same. It does not compile to the same bytes.

These numbers are updated with each version of the game.
<!-- decomp progress: end -->

## Play
Download the game from the [Releases page](https://github.com/james3927/Sloppi64/releases), or build it yourself. Then follow
[docs/how-to-play.md](docs/how-to-play.md). Questions: **kkmartt** on Discord.

## Develop
```sh
python game/build.py --package Sloppi64          # the game (Windows)
python -m pip install --require-hashes -r server/sloppi/requirements-dev.txt
cd server/sloppi && python -m pytest -q
```
More in [docs/building.md](docs/building.md), [docs/server-setup.md](docs/server-setup.md) and
[CONTRIBUTING.md](CONTRIBUTING.md). What an account stores: [PRIVACY.md](PRIVACY.md). Changes:
[CHANGELOG.md](CHANGELOG.md).

## Licence and credits
Code written for Sloppi64 is under the [GNU GPL, version 3](LICENSE), because it uses RMG-K's GPL-3 netcode: you may use,
change and share it if you keep the source open too. Other projects' code keeps its own licence.

**Not all of `game/` is ours to license.** Its patches and C routines contain or follow code decompiled from Super Smash
Bros. and Smash Remix. The decompilation it builds on publishes no licence, and we claim no rights over that code and can't
grant you any. [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) says what is what.

Sloppi64 stands on the work of the Smash Remix team, the Super Smash Bros. 64 decompilation, BattleShip and
BattleShip-Remix, libultraship, Torch, RMG and RMG-K, GekkoNet, and Jay-Day's lobby server.

This is a fan project. It is not made, endorsed or supported by Nintendo or HAL Laboratory, and their names, characters
and games belong to them.
