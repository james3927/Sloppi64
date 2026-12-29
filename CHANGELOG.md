# Changelog

## beta6.1
It can't play online against beta6 or older: every player needs the same version. REPLAYS can't play matches from beta6 any more. The
update doesn't delete them, but the game keeps your last 200 matches at most, so new ones replace them over time.

- Eight stages play much closer to Smash Remix on the N64: Meta Crystal, Duel Zone, Final Destination, Bowser's Stadium, Jungle Japes, Pirate
  Land, Casino Night and Spawned Fear. You respawn lower on the first three. Final Destination has no items, and its background no longer changes
  during a match, as in Smash Remix. Items on Meta Crystal and Duel Zone now come as often as in Smash Remix. Spawned Fear's Cacodemon can be seen.
- Signing in: press A on SIGN IN, then A again, and the game opens the page in your browser. The code no longer has letters and
  numbers that look alike, and it isn't lost when you sign in or make an account first.
- Training no longer crashes when you open it again with another controller and press a C button.
- REPLAYS: the music title now shows at the start of a match, and the page no longer needs more and more memory when you jump back and forth.
- The match report also says how fast each PC ran and how far it was ahead of the other.
- Linux: `start.sh` says so when a file of the game is missing or may not run, and REPLAYS names the right folder if you moved your settings folder.
- The privacy page and the guide say more exactly what a kept replay holds, which matches others can watch, and that the sign-in is not encrypted
  on Linux.

## beta6
It can't play online against beta5.1 or beta5: every player needs the same version. Both ask whether you want the update, unless you turned
CHECK FOR UPDATES off. The download grows from about 10 to 13 MB, because of REPLAYS.

**Your original ROM is enough**
- You no longer need a Smash Remix ROM: the original Super Smash Bros. (US version) gives you the same game. The first start asks which one you
  have. With the original ROM the game also needs the Smash Remix team's patch: it offers to download it from their page on GitHub (63 MB), or
  you choose the file yourself. Nothing is downloaded before you say yes.
- If beta5.1 or beta5 already runs on your PC, nothing changes: you don't have to choose your ROM again.

**Your matches again, in the browser**
- REPLAYS, a new button in the online menu: your own online matches in the web browser on your PC, played again by the game itself. You can
  stop, go back, watch step by step, use other cameras, see hit boxes and buttons, and keep bookmarks.
- The game now keeps your last 200 online matches on your PC for this, up to 100 MB. Keeping them sends nothing: our server gets such a file
  only while REPLAY UPLOADS is on, and that is off until you turn it on. Direct IP matches with ROLLBACK at 0 are not kept. The page says in
  which folder you can delete them.
- It plays only matches of the version you have. Older ones are listed as "Another version". Leave the game open while you watch. The page
  needs about 1 GB of memory, and it was tested in Chrome.

**Online**
- Some pairs of players could never connect, for example when one of them is on mobile internet: the match ended as "disconnected". They can now
  play.
- Quick Play: if the two of you have a slow connection (a ping over 150 ms), the game asks both of you before the match. If either says no, or
  doesn't answer in 15 seconds, there is no match and nothing counts, and for 10 minutes Quick Play doesn't pair the two of you again. Friend
  Code and tournament games don't ask; over 150 ms they show the number for a moment.
- Repaired: the game could close at the start of the first Ranked match after going online.
- When the other player's PC is slow to load the stage, the game waits for it up to 25 seconds, and after 8 seconds you can leave by holding
  B. Only if nothing has come from that PC by then does the match end by itself. In a room of three or four, it then ends for everybody.
  Before, Quick Play and ROOMS with two players gave up after 8 seconds. In Friend Code, ROOMS with three or four, by Direct IP and in
  tournaments there was no limit, so a match could wait for ever when the other player's game had closed. By Direct IP with ROLLBACK at 0
  nothing has changed.
- Repaired: the game could close when you changed the window size or went to full screen while it waited for another player.
- Online matches on Final Destination could go out of sync. They now stay in step.
- Special Zoom no longer makes the two games of a match go different ways, in ROOMS and by Direct IP.

**Linux, as an experiment**
- There is a first version for Linux. We have not tried it on a real Linux PC yet, only on a server with a virtual screen. It tells
  you when a newer version is out, but you download and unpack that yourself. Your sign-in is saved there without encryption. It is made to
  play online against Windows. The [release page](https://github.com/james3927/Sloppi64/releases) has the file as soon as it has passed its
  tests; it comes after the one for Windows.
- Please tell us how it works for you: the Issues tab has a form for it.

**In the game**
- TAP JUMP, in OPTIONS > CONTROLS: turns jumping by pushing the stick up on or off, for each of the four players. Before, the menus had no
  switch for it. Online you use your own, but in Ranked the switch has no effect for now: everybody jumps with the stick up, as in the
  original game.
- The game no longer closes after several hours of play without a restart, or in one very long match. That was the known problem of beta5.1.
- Kirby's or King Dedede's inhale no longer closes the game after a Yoshi has used the shield.
- The VS character select no longer closes the game because of an empty slot: with a level 10 CPU and handicap on, or when a C button was
  pressed on that slot's controller.
- The second page of the 1P menu no longer closes the game when B and stick down are pressed at the same moment.
- Items: on almost every stage the game often picked the wrong ones. You got barrels where the N64 game drops crates, and eggs on stages that
  never have them. Now each kind of item comes as often as in the N64 game on 119 of the 122 stages and stage layouts we compared, also out of
  crates, barrels, capsules and eggs. Meta Crystal and Duel Zone still have other odds, and Final Destination drops items although the N64
  game has none there.
- With Perfect Shielding on, a Bombchu in the air that hits a perfect shield from behind turns back once it lands. Before, it ran on past the
  shielder.
- J and E Pikachu: the first ground spark of Thunder Jolt now has their own picture, like the ones after it.
- The dust under Dr. Mario's bouncing capsule and Mad Piano's bouncing book no longer drifts the wrong way when they shoot to the right.

**Who can watch your matches**
- New switch: OPTIONS > ONLINE & PRIVACY > LET OTHERS WATCH, and the same one under My account on the website. You need to be signed in. It is
  on until you turn it off, because signed-in players could already watch. If any player in a match has it off, nobody can watch that match,
  and whoever is watching is cut off. Sets of a start.gg tournament can still be watched.
- The switch doesn't hide you: WHO'S ONLINE still shows that you are playing, and against whom.
- New page on the website, `/live`: signed-in players see a list of the live matches from Quick Play and Friend Code, with the players' friend
  codes, the time played and how many watch. Fighters and stage are named only where they are picked before the match, as in Friend Code and
  tournament sets. Matches hidden with the switch are not in it. A tournament set is shown only to the player who imported the event; the
  friendlies before it are listed like other matches. Matches in ROOMS and by Direct IP are not in the list and can't be watched.
- The matches on `/live` have a Watch button that opens the game. The game asks once whether links on the website may open it. If you say no,
  nothing is changed on your PC. Each time you click Watch, it also asks before it watches. OPTIONS > ONLINE & PRIVACY > WEBSITE LINKS changes
  your answer.

**Privacy and fair play**
- In matches from Quick Play, Friend Code and tournaments, your PC's address in your home network now goes only to players who have the same
  internet address as you, such as two PCs behind one router.
- The game's log no longer holds other players' IP addresses, or the name of a player who leaves a match in ROOMS. It still holds friend
  codes, and logs written by older versions still hold addresses, so don't post them in public.
- By friend code and in tournament sets, outdated versions are now refused and told to update, as in Quick Play. If it is your friend or your
  opponent who has to update, you are told so. Before, two players with the same old version could still meet there.
- ROOMS: beta6 and older versions can't get into the same room any more. Whoever tries reads "both need the newest Sloppi64". Before, both could
  start, and the match never connected. The server can't tell the versions before beta6 apart, so for them nothing changes among themselves.
- ROOMS: if a match doesn't start because the other player has a different version, beta6 goes back to the room by itself and says why.
- The server already stored the version number of each match. It now stores one for each player too. On Windows these are always the same
  number in beta6; the Linux version has a number of its own.

**For people who run a server**
- Two read-only reports: `python -m sloppi_server.day_report` counts accounts, matches and uploads, and `log_report.py` counts errors in the
  server's log. Neither prints names, friend codes or addresses. The server's README has the commands.
- If `SLOPPI_DOWNLOAD_URL` and `SLOPPI_CURRENT_BUILD_ID` are set, other versions are now refused by friend code and in tournament sets too.
- The setting `SLOPPI_SEPARATE_EXACT_IDS` keeps one program apart from the others. Leave it empty unless two programs turn out to play
  differently.
- The database gets new columns at the first start. Make a copy of it before.
- The page `/beta` links to our downloads on GitHub, and `SLOPPI_BETA_INVITE` now says who answers questions. `docs/server-setup.md` says what
  to change.
- ROOMS server: `server/rooms/sloppi64.patch` has a new check that keeps versions apart. To get it, delete `server/rooms/src`, run `fetch.py`
  again and rebuild.
- A match that a player declined because of the connection gets the status `declined`. It counts for nothing, and the daily
  report doesn't list it as a match without a winner.
- Match reports now hold the input delay at the end of the match, and the frames per second of the battles only. Before, the delay was the one
  from the start, and the frames were counted over the menus too.
- `prepare_backup` keeps watching off for the accounts that had turned it off, if you give it the replaced database.

**For the project**
- Forms for reporting bugs and suggesting ideas, and `SECURITY.md` for security problems. They say what not to post in public.
- `scripts/check_public.py` finds more kinds of private details.
- `viewer` holds the replay page and what turns the game into an engine for the browser. `game/build.py --viewer` builds both.
- `game/build.py` also builds on Linux. `docs/building.md` says how.

## beta5.1
A repair for online play. Nothing else is new. It can't play online against beta5: every player needs the same version. Beta5 asks whether you
want the update, unless you turned CHECK FOR UPDATES off.
- In beta5, the two games of an online match could play two different fights, because each one used things that only its own player had: other
  settings, or fighters and a stage left over from an earlier match. The match then ended without a winner. Now both games start alike, whatever
  each player has played or set before.
- Quick Play, friend code and tournament sets always use the standard rules, whatever your own Remix settings and stage hazards are. Yours come
  back after the match. In ROOMS and by Direct IP the host's settings count, as before.
- The Player Panel (size, knockback, handicap, D-pad map, taunt button and so on), the competitive ruleset, music selection and the flash on a
  failed Z-cancel don't count online, also not in ROOMS and by Direct IP. Your own settings stay as they are for playing offline.
- Changed settings in the menu no longer disturb an online match that is running; they count for you afterwards. L (Hazards) on the online
  stage select no longer changes your saved settings.
- Rainbow Road: the Chain Chomp's growl could also make the two games go different ways.
- The VS character select no longer closes the game after browsing most of the fighters.

## beta5
The first build made from this repository. It can't play online against beta4: every player needs the same build.
- The game can update itself. When a newer version is out it asks on the title screen or main menu, and installs it only if you say yes.
  It refuses updates that aren't signed with one of our keys. If the new version doesn't start, it tries to put the old one back. Beta4
  can't do this yet: download beta5 by hand. To find out, the game asks GitHub soon after it starts; OPTIONS > ONLINE & PRIVACY turns
  that off.
- Safer online play: the game checks the stage, fighters, costumes and time limit the other player's game sends, and the match
  state it gets when you watch a live match. It refuses values it can't use.
- In Quick Play and room matches the game notices when the two sides no longer agree, and the match gets no winner. Before, the default
  netcode never noticed.
- When a player drops out of a battle, the game shows "Waiting for the other player..." and ends the match after about 10 seconds.
  Before, it stood still for 30 seconds without a message, Windows could call it "Not Responding", and then it played on alone.
- Tournament games are always 4 stocks and 8 minutes during the beta. Organisers no longer choose them.
- The full source is here, with one script that builds the game.
- The original game's staff credits, its debug font and over 1,100 of its data tables are no longer in the program. The game reads them
  from your ROM, so set-up runs once more after this update.
- Debug logs, which are off unless you turn them on, now hold only match and connection events with numbers. Every other line is left
  out. The game no longer sends a debug summary after every match.
- Turning uploads off also counts for uploads that wait: once the server has heard it, it keeps none of them. If the server can't be reached,
  the game tells it later. Replays and debug logs have separate switches.
- The saved sign-in is encrypted by Windows, and the game no longer saves any password.
- The game says when it can't save your sign-in and upload choices, and keeps trying. If it can't read them, uploads are off until you turn
  them on again.
- If the game is open more than once, only one copy uploads replays and debug logs, and saves your sign-in and region. The upload switches
  in the others show OFF HERE and do nothing. Close all windows and start the game again to use them.
- After a start or a sign-in the upload switches show CHECKING until the server has said what your account allows. The game asks again
  before each upload, so turning uploads off on the website counts for a running game too.
- A replay or debug log needs the permission that counted when its match began. Once the server has heard an "off", it keeps nothing more from the
  matches before, also if you turn uploads on again. Turning one on can't overrule a newer "off", however late the request arrives. The server
  checks both. Older versions of the game can only turn uploads off now, and the server keeps no replay and no debug log from them.
- A debug log has nothing in it from before you turned debug logs on.
- If you change an upload setting on the website while the game is open, the next match normally goes by it. Before, an "on" counted only after
  a restart.
- If the connection to the other player could not start the first time, the replay of an earlier match could be uploaded as that match. Fixed.
- After updating from an older version, look at the upload switches once: an "off" that it could not tell the server is not carried over.
- My account on the website turns uploads off with one click. "On" opens a page that asks, about that one setting.
- Server: `python -m sloppi_server.prepare_backup` prepares a backup of the database before the server uses it again: uploads off, nobody signed
  in, no start.gg links, and the accounts deleted again that the replaced database knows as deleted. Other older data can still come back
  with a backup. The server's README has the steps.
- Server: a deleted account no longer shows the number of its old friend code in replay lists, and deleting one is a single step.
- Website: a click on a page whose sign-in has ended now says that nothing was changed.
- The privacy page now says that your game always sends your button inputs to the server while you play a match that the server set up, so
  that others can watch. It also covers ROOMS, crash files and start.gg data from imported events.
- The download's `licenses` folder now covers the libraries, fonts and shaders in it. `THIRD_PARTY_NOTICES.md` lists them, and says
  which parts have no published licence.
- Server: `reset_leaderboard --apply` changes ratings only with the new `--reset-ratings`. Before, any use of `--apply`, even
  to delete one account, reset every player's rating.
- Game: the automatic test mode keeps one account. Before, it registered a new one at each launch.
- Two moves now match the N64 game in cases where they didn't: Dragon King's down special right after an air dash (with Air Dodging
  set to Air Dash), and Wario's shoulder charge when he hits a wall in the air and lands against it.

## beta4 · 22 December 2026
- Fixed: hits did no damage in online matches (beta3).
- Fixed: players connected through the relay could stall after a match.
- Fixed: R on raphnet N64 adapters. Use OPTIONS > CONTROLS > RESET TO DEFAULTS once.
- Older builds are told to update.

## beta3 · 22 December 2026
- The download no longer contains any game files. The first start builds them from your own ROM.
- ROOMS works between two players on one home network.

## beta1 and beta2 · 22 December 2026
Withdrawn. First closed-beta builds:
- ROOMS, with passwords and invites.
- Regional queues and ladders: Global, US and AU.
- WHO'S ONLINE and watching live matches.
- Recovery codes.
- start.gg bracket pages on the website.

## Test builds · 19 to 21 December 2026
- Sign in by approving a short code on the website.
- RMG-K's rollback netcode became the default.
- Online character select with rematches.
- Settings in the game, and automatic raphnet adapter support.
