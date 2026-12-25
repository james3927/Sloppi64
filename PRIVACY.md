# Privacy

What the Sloppi64 online service at `sloppi64.analogueone.com` stores, based on the code in this repository. Contact: admin@analogueone.com.

**Your account.** Your player tag, friend code and ratings, when you made the account, your two upload settings, and hashes of your password
and recovery code. The server doesn't keep the password or the code as text, and we don't ask for an email address. Signing in stores a hash
of a session token, with when it ends or when you signed out. These hashes stay until you delete your account.

**On your own PC.** The game saves your friend code, region and sign-in in `%APPDATA%\BattleShip-Remix\sloppi_auth.json`, never your
password. Windows encrypts the sign-in for your Windows account. A program that runs under that account can still read it. Signing out
removes it, at the latest when the game starts the next time, unless your PC can't save that. Older versions saved it as plain text: this
version overwrites and deletes that file as well as it can, but a drive can keep old copies. In the same file, and in the Windows registry
under `HKEY_CURRENT_USER\Software\Sloppi64`, the game notes which friend codes have turned uploads off until the server has heard it, and
which old sign-ins have ended. If it once couldn't read these notes, it also notes which friend codes have signed in there since.

The game also keeps its log, the replay files of matches that you allowed replays for, addresses you used for Direct IP, and what it made
from your ROM on your PC. None of that is sent unless this page says so. If the game crashes it writes `crash_….dmp` with parts of its
memory. That file is not sent either, but it can have your sign-in in it, so don't give it to anyone.

**If the game is open more than once,** only one copy saves your sign-in and uploads anything: normally the first. The upload switches in
the others show OFF HERE.

**Your matches.** Opponents, stage, fighter, mode, region, result, times and ratings. We keep these with no end date. Ladders show your
friend code, rating, record and most-played fighter to anyone. While you are online, other signed-in players can see that, see what you are
doing, and watch your live matches.

**Results.** The server sets up the matches from Quick Play, Friend Code and tournaments. After such a match both games send the result and
a checksum of the final state of the match. If the two agree the match counts; if they don't, nobody wins it. Results and checksums stay
with the match. With the result go figures such as ping, delay, rollback counts and frame rate, to find connection problems. They are
deleted after 30 days. Rematches from the character select, ROOMS and Direct IP send no result and don't count.

**Live viewing.** So that others can watch, your game sends the button inputs of everyone in the match, and the numbers that the match
started from, to the server while you play: in every match that the server set up and in the rematches after it, also if nobody watches. The
server gives them to the signed-in players who watch. It keeps them only in memory, until the match has ended, or until the server restarts
if no result arrives.

Results, connection figures and live viewing are part of playing online. The upload switches below don't change them.

**Checking for updates.** Soon after it starts, the released game asks GitHub once whether a newer version is out. It doesn't if you turn
off OPTIONS > ONLINE & PRIVACY > CHECK FOR UPDATES. It also never does in a build without release keys, in the test modes that run without a
player, or with `SLOPPI_UPDATE=0` in its environment. (The button Check for Updates in the developer menu, which is hidden, asks even if you
turned the setting off, but not in those other cases.) If you say yes to an update, the game downloads it from GitHub too. GitHub, and the
servers it sends the game to for the files, see your IP address, which file is asked for, and the program name `Sloppi64`, as with any
download, under GitHub's own privacy policy. The game adds nothing about you, your PC or the version you have. We don't receive your
address: GitHub shows us only how often each file was downloaded. If you choose to open the download page, your browser does that, with its
own settings.

You say yes once, before the download. After that the game restarts to install the update, and a later start finishes, undoes or drops that
same update without asking again. The updater downloads and installs nothing else.

**Uploads, only if you turn them on.** Replays and debug logs are off by default. Each has a switch in the game's OPTIONS and under My
account on the website. They are only about matches with a result (see above), so not about rematches from the character select, ROOMS or
Direct IP.
- *Replays:* after a match that begins and ends while this is on, the game sends what is needed to play it again: the button inputs,
  fighters, costumes, stage, rules, the settings that affect play, scores, the random seed, the build number and other numbers that the
  match started from. It is numbers only, with no field for a name, an address or an account. The server stores it with the match. The
  players in it, and the organiser if it was a tournament set, can see and download it, with your friend code.
- *Debug logs:* after a match that went out of sync, if this was on from its beginning to its end, the game sends the last part of its log:
  at most 256 KB, and nothing from before you turned this on. It sends only lines of known kinds: match and connection events with numbers,
  checksums and match ids. No known kind has a place for a name, a folder, an address or anything typed. Only the server owner can read
  them.

**Turning uploads off.** If you do it in the game, it stops uploading and tells the server. If you do it on the website, a game that is open
may still send something, until it hears of it. What counts is what the server keeps: every upload carries the permission from the start of
its match, and the server keeps it only if that permission still counts when it stores the file. Turning uploads on again is a new
permission, for new matches. This has limits:
- An upload that is already on its way can't be called back, and one that was stored before the server heard your choice stays for the time
  below.
- If the server can't be reached, the game remembers your choice and tells it later, while you are signed in on that PC. Until then your account
  still says on, for example on another PC. An "off" that arrives late still counts.
- If the game or your PC stops at just that moment, or your PC can't save the choice (the game says so), it can get lost. So look at the
  switch again after a crash.
- Games older than beta5 can turn uploads off but not on, and the server keeps no replay and no debug log from them.
- When replays are off, your earlier ones are hidden too, until you turn replays on again or they are deleted. Copies that someone has
  already downloaded are theirs.

If something was uploaded that you didn't want, write to us.

If the game can't read what it saved, it turns uploads off for the accounts that sign in on that PC, and you can turn them on again.

**If the server's database is restored from a backup,** older data can come back, also data that this page says is removed: for example an
old password, or an account that was deleted since. The server has a tool for its owner that prepares a backup first. It turns uploads off
for every account, signs everybody out, removes every start.gg link, and deletes the accounts again that the replaced database knows as
deleted. If that database is lost or can't be read, it can't do the last part. If something is back that you had removed, write to us.

**How long uploads stay.** The server deletes uploads and connection figures older than 30 days (a setting of the server) when it starts and
then once a day, so they can stay up to a day longer. Its owner can download both to look into a problem. Those copies, and any backups the
owner makes, are not deleted automatically.

**start.gg.** If you link it, the server stores your start.gg user id and tag, and encrypted access tokens. Unlinking, or deleting your
account, removes them. If an organiser imports an event that you entered, the server also stores your start.gg tag and results in it, and
for sets that are played here your start.gg id, even if you never linked anything or have no account. That stays until the organiser removes
the event.

**Your IP address.** The server sees it while you are connected, uses it to connect players and to limit repeated sign-ins, and may write it
to its technical logs. It is not saved in the account database. **In every online match the games of all players learn each other's internet
address and address in the home network** from the server, so that they can connect directly, also if the match then goes through the
server.

**ROOMS** is another program on the same server, made by Jay-Day (`server/rooms`). When you open ROOMS, your game sends it your tag, the
address and port of your PC in the home network, the game's version and a checksum of your ROM. Others in ROOMS see your tag and what you
are doing there. Their games can get your internet address, to measure the connection, and in a match also the address in the home network.
It has no accounts and keeps rooms only in memory. But it writes names, internet addresses with their country, rooms and matches to its
technical log, and keeps a file of addresses that it has banned or slowed down.

**Discord.** If the server owner sets up a Discord channel, it can post your tag when you wait in Quick Play, and friend codes with rank and
rating in the daily ranked summary. Those posts stay when you delete your account.

**Cookies.** One sign-in cookie. No adverts, no analytics.

**Deleting your account.** Use the button under My account. It removes your tag, friend code, password, ratings, sessions, start.gg link and
any events you imported. Past matches and their results stay, without your name. The account's random id stays too, with the times when it was
made and deleted. Uploads already made are hidden from other players at once and deleted after 30 days. Your tag can remain in tournament
brackets and daily ranking snapshots; email us to have it removed. A tournament that was made on this server without start.gg shows the
friend codes in it to anyone, until the server restarts.

Someone else's server running this code has its own owner, and can keep things for longer or shorter.
