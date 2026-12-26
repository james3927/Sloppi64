# Changelog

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
