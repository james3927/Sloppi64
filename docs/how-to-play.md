# How to play

Sloppi64 is in beta. Questions: message **kkmartt** on Discord.

## You need
- A Windows 10 or 11 PC and a controller. For **Linux** there is an experiment: if the [release page](https://github.com/james3927/Sloppi64/releases)
  has a Linux file, its `README.txt` says what you need, how to start and what is different.
- Your own ROM (`.z64`, `.n64` or `.v64`): the original **Super Smash Bros.** (US version) or **Smash Remix 2.0.1**. Either gives you the
  same game. Other versions are refused, with a message. Never share the ROM, or the `Sloppi64.o2r` file the game makes from it.

## First start
1. Unzip the download anywhere. Plug in your controller, then run `Sloppi64.exe`. Windows may warn about an unknown app:
   choose **More info**, then **Run anyway**.
2. Say which ROM you have and choose it. The game reads it once and writes `Sloppi64.o2r` next to `Sloppi64.exe`.
   With the original ROM it also needs the Smash Remix team's patch. **Download and go on** gets it from their page on GitHub (63 MB), and
   GitHub sees your IP address. Or get `smashremix2.0.1.zip` from
   [that page](https://github.com/JSsixtyfour/smashremix/releases/tag/2.0.1) yourself, put it next to your ROM and
   press **Extract**.
3. Create an account at <https://sloppi64.analogueone.com>. It shows a **recovery code** once. Write it down: it is the
   only way to reset a lost password yourself, because we don't ask for an email address.
4. In the game choose **Sloppi**, then **ONLINE**. It shows a short code. Enter that code at
   <https://sloppi64.analogueone.com/pair> on any device and approve it.
5. Pick your region in **OPTIONS > ONLINE & PRIVACY > QUICK PLAY REGION**: Global, US or AU. Each has its own queue and
   ladder.

**Updating:** the game asks on the title screen or main menu when a newer version is out. Say yes and it downloads the update and
restarts, sometimes twice, to install it. Your settings, saves, sign-in and replays are not part of an update. Everyone needs the same
version to play each other, so online play won't work until you update. Sometimes it says to keep your ROM ready: that version reads it
again. With the original ROM it then needs the patch again, too, because the game doesn't keep its download.
- To find out, the game asks GitHub soon after it starts, and GitHub sees your IP address. To stop that, turn off
  **OPTIONS > ONLINE & PRIVACY > CHECK FOR UPDATES**.
- If something is wrong with the update, the game keeps or tries to bring back the old version, and usually says why. An antivirus program that
  removes one of its files, or a link in the game folder, can stop it.
- The update replaces only files that are exactly as we released them. It checks this before the download and again before anything is
  replaced. If you changed a file that the new version replaces, or have a file of your own with a name it needs, the update stops and names
  up to three such files and how many more there are. Move them to another folder and update again, or download the game again. A file that
  the new version no longer has is left alone if you changed it.
- Don't change files in the game folder while it updates. Each file is checked once more just before it is replaced, and all files of the new
  version are checked at the end, before it starts. If something doesn't fit, the game tries to bring back the old version. It can't promise
  that, and it says that the old version is back only after checking every file. A file that you changed meanwhile is normally kept, but it
  may be renamed: the new name ends in `.old`. The same goes for a `Sloppi64.o2r` that the undone version made from your ROM.
- If a file or folder of the game has become a link by then, or can't be read, the update waits. It starts neither version and names the
  place. When the real file or folder is back, start the game again, and the update goes on. If the game itself might be incomplete, you see
  only a message window, and the game doesn't open. (Something that changes in the moment between a check and the start isn't noticed.)
- The update also tries to delete `reloc_sizes.cache`, which the game makes again.
- `sloppi-update` and `sloppi-previous` belong to the updater, which empties them: don't keep anything of yours there. **Don't delete them
  while an update isn't finished:** they may hold the only copy of a file. If the game no longer opens, or a message keeps coming back, move
  both folders somewhere safe, download the game again into a new folder, and delete them only when the game works. If the file
  `made-by-sloppi64.txt` in `sloppi-previous` is damaged, the updater may still put old files back from there, but it doesn't empty the folder.
  When a folder with one of these names is in the way of an update, the game says which one and tells you to move it.

**Coming from beta4 or older:** those can't update themselves. Unzip the download into a new folder and choose the ROM again; an older
`Sloppi64.o2r` can't be used. If R does nothing on a raphnet adapter, use **OPTIONS > CONTROLS > RESET TO DEFAULTS** once.

**Tap jump** (jumping by pushing the stick up): turn it on or off in **OPTIONS > CONTROLS > TAP JUMP**. Online you use
your own, whichever side you are on. In Ranked the switch has no effect for now: everybody jumps with the stick up, as in the original
game. Your own setting stays saved.

## Ways to play
- **Quick Play:** ranked or unranked, against someone in your region.
  If the two of you have a slow connection (a ping over 150 ms), the game asks both of you before the match. If either
  says no, or doesn't answer in 15 seconds, there is no match and nothing counts. Friend Code and tournament games don't
  ask; over 150 ms they show the number for a moment.
- **Friend Code:** one player reads out a code like `TAG#123`, the other types it in.
- **ROOMS:** host or join a room for 2 to 4 players. Press Z for the player list, where A sends an invite.
- **WHO'S ONLINE:** press R on Quick Play. A on someone who is playing watches their match, a few seconds behind.
- **Watch links:** a Watch link to a match can open the game, which then asks whether to watch. The game asks once before it lets
  links open it; the switch is OPTIONS > ONLINE & PRIVACY > WEBSITE LINKS.
- **Tournaments:** link start.gg under My account on the website, then choose **TOURNAMENT > Join Tournament** in the game.
  It starts on FRIENDLIES, which never count. Both players switch to TOURNAMENT and press A for the real set.
  Tournament games are 4 stocks and 8 minutes during the beta.
- **Your replays:** **REPLAYS** in the online menu (choose **Sloppi** on the main menu) opens a page in the web browser on this PC. It
  lists the online matches that the game has kept, with other cameras, hit boxes, slow motion and bookmarks. Your last 200 online matches,
  up to 100 MB, are kept on this PC, and keeping them sends nothing. Direct IP matches with **ROLLBACK** at 0 are not kept. The page says
  in which folder you can delete them. Leave the game open while you watch. The page needs about 1 GB of memory, and it was tested in
  Chrome.

The game sets input delay from your ping and hides short lag spikes with rollback. **ALLOW DELAY 0** in ONLINE &
PRIVACY permits zero delay when the ping is 20 ms or less.

## Privacy
Replay and debug uploads are off unless you turn them on, in OPTIONS or under My account on the website. They need your permission from
the beginning of a match to its end. Once the server has heard that you turned them off, it keeps no more of them; what it has stored before
stays for up to 31 days. If the game is open more than once, only one window uploads them and saves your sign-in. The switches in the others
show OFF HERE: close all windows and start the game again to use them.

**Let others watch.** Other signed-in players can watch your online matches while you play them, but not those in ROOMS or by Direct IP.
To stop that, turn off
**OPTIONS > ONLINE & PRIVACY > LET OTHERS WATCH**, or the same switch under My account on the website. A match is hidden if
any player in it has turned it off. Sets of a start.gg tournament can always be watched.

The switches don't change what online play itself sends to the server. In matches from Quick Play, Friend Code and tournaments that is the
result, a checksum, connection figures and, while you play, what others need to watch: the button inputs and the numbers that the match
started from. In rematches from the character select it is only what others need to watch. In ROOMS and Direct IP matches it is none of this.

The game saves your sign-in, and never your password. On Windows the sign-in is encrypted; on Linux it is not. More:
<https://github.com/james3927/Sloppi64/blob/main/PRIVACY.md>

## Known limits
- You can't play against people on RMG-K or another emulator in this version. Play against RMG-K is planned for later, with no date and no
  promise.
- REPLAYS plays only matches that were played on the version you have now. Older ones are listed, but marked "Another version".
- Regional queues can be empty. After a minute alone in US or AU the game suggests Global.
- If you join a match late as a viewer, the game fast-forwards to catch up.
- When the other player's game goes silent in a battle, the picture stands still and "Waiting for the other player..." appears after a
  second. The match goes on if they come back. If they don't, it ends after about 10 seconds and you are back in the menu.
  At the start of a battle the other player's PC may still be loading the stage, so there the game waits up to 25 seconds. After 8 seconds
  you can hold B to leave. In a room of three or four, the match then ends for everybody. By Direct IP with ROLLBACK at 0 there is no such
  limit: close the window if nothing happens.
- If the game crashes when you reopen it, delete `reloc_sizes.cache` next to `Sloppi64.exe`.

## Reporting a problem
Open an issue at <https://github.com/james3927/Sloppi64/issues>, or email admin@analogueone.com. Say when it happened, the characters, the stage and your region.
Issues are public, and a log can hold another player's internet address: send logs and replays only by email.
For a match that went out of sync, email its replay: the file `replay_….slrp` in `%APPDATA%\BattleShip-Remix\replays`
with the date and time when that match ended. If there is none from that time, leave it out.
For a crash, email the `logs` folder after checking that you are happy to share it: log files can contain folder names from your PC.
Never send anyone your password, recovery code or ROM, or a `crash_….dmp` file: that one can have your sign-in in it.
