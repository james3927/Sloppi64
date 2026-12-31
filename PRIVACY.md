# Privacy

What the Sloppi64 online service at `sloppi64.com` (earlier address: `sloppi64.analogueone.com`) stores, based on the code in this repository. Contact: admin@analogueone.com.

**Your account.** Your player tag, friend code and ratings, when you made the account, your two upload settings, whether and since when you let the server's owner browse your replays, whether others may watch your matches, and hashes of your password
and recovery code. The server doesn't keep the password or the code as text, and we don't ask for an email address. Signing in stores a hash
of a session token, with when it ends or when you signed out. These hashes stay until you delete your account.

**On your own PC.** The game saves your friend code, region and sign-in in `%APPDATA%\BattleShip-Remix\sloppi_auth.json`, never your
password. Windows encrypts the sign-in for your Windows account. A program that runs under that account can still read it. Signing out
removes it, at the latest when the game starts the next time, unless your PC can't save that. Older versions saved it as plain text: this
version overwrites and deletes that file as well as it can, but a drive can keep old copies. In the same file, and in the Windows registry
under `HKEY_CURRENT_USER\Software\Sloppi64`, the game notes which friend codes have turned uploads off until the server has heard it, and
which old sign-ins have ended. If it once couldn't read these notes, it also notes which friend codes have signed in there since.

**On Linux,** which is an experiment, the sign-in is in `~/.config/Sloppi64/sloppi_auth.json`. Only your user account can read that file,
but it is **not encrypted**. The notes are in `~/.local/state/Sloppi64`, the replays in `~/.config/Sloppi64/replays`, and the log in the
game's own folder. If `XDG_CONFIG_HOME` is set on your PC, that folder takes the place of `~/.config`. The game asks GitHub for updates as described below, with the same switch. It writes no link for the Watch button. When
you go online it sends the same as on Windows, and also a number that says which program it is, so that our server can tell the Linux
version from the Windows one.

**Watch links.** The game asks once whether links on the website may open it. Only if you say yes, it writes
`HKEY_CURRENT_USER\Software\Classes\sloppi64` in the Windows registry, with the place of the game on your PC in it. Nothing of that is
sent. OPTIONS > ONLINE & PRIVACY > WEBSITE LINKS removes it.

**Your matches as replays.** The game keeps your last 200 online matches, up to 100 MB, on this PC, in `%APPDATA%\BattleShip-Remix\replays`.
Keeping them sends nothing. Only REPLAY UPLOADS sends such a file (see Uploads), and the file of a match that was played while it was off is
never sent, not even after you turn it on. What the game sends while you play is under Results and Live viewing. A file holds the rules, the
fighters and their costumes, the stage, everybody's button inputs, the game's version and the numbers that the match started from, and its
name is the date and time: no friend codes, names or internet addresses. Direct IP matches with ROLLBACK at 0 are not kept. The oldest
go first, and you can delete them all at any time. Replays from versions before beta6 lie in the folder above it, until you delete them.

The game also keeps its log, addresses you used for Direct IP, and what it made
from your ROM on your PC. None of that is sent unless this page says so. If the game crashes it writes `crash_….dmp` with parts of its
memory. That file is not sent either, but it can have your sign-in in it, so don't give it to anyone.

**Your replays in the browser.** REPLAYS in the online menu starts a small web server inside the game, which runs until you close the
game. It listens on 127.0.0.1, so only programs on your PC can reach it, and it answers only the browser that the game opened, through a link
that works once. That browser gets the page, the game data made from your ROM, and the replay files on your PC. Nothing of that goes to us or to anyone
else. The page keeps your bookmarks and its settings in the browser's own storage, until you clear that. If another program
uses the page's usual port, the page opens at another one, and starts without them that time.

**If the game is open more than once,** only one copy saves your sign-in and uploads anything: normally the first. The upload switches in
the others show OFF HERE.

**Your matches.** Opponents, stage, fighter, mode, region, result, times and ratings, and which program (version) each player had. We
keep these with no end date. Ladders show your friend code, rating, record and most-played fighter to anyone. If you are signed
in, the game goes online each time it starts. While you are online, other signed-in players can see that, see what you are doing, and watch
your live matches (see Live viewing).

**Results.** The server sets up the matches from Quick Play, Friend Code and tournaments. After such a match both games send the result and
a checksum of the final state of the match. If the two agree the match counts; if they don't, nobody wins it. Results and checksums stay
with the match. With the result go figures such as ping, delay, rollback counts and frame rate, to find connection problems. They are
deleted after 30 days. Rematches from the character select, ROOMS and Direct IP send no result and don't count.

**Live viewing.** So that others can watch, your game sends the button inputs of everyone in the match, and the numbers that the match
started from, to the server while you play: in every match that the server set up and in the rematches after it, also if nobody watches. The
server gives them to the signed-in players who watch. It keeps them only in memory, until the match has ended, or until the server restarts
if no result arrives.
**You can stop others watching** with *Let others watch my matches* under My account on the website, or LET OTHERS WATCH in the game
under OPTIONS > ONLINE & PRIVACY. While any player of a match has it off, nobody can watch that match or gets its match id, and those
who were watching are cut off. Your game still sends the inputs, and the server keeps them in memory as above. Tournament matches can
always be watched.

Results, connection figures and live viewing are part of playing online. The upload switches below don't change them.

**Checking for updates.** Soon after it starts, the released game asks GitHub once whether a newer version is out. It doesn't if you turn
off OPTIONS > ONLINE & PRIVACY > CHECK FOR UPDATES. It also never does in a build without release keys, in the test modes that run without a
player, or with `SLOPPI_UPDATE=0` in its environment. (The button Check for Updates in the developer menu, which is hidden, asks even if you
turned the setting off, but not in those other cases.) If you say yes to an update, the game downloads it from GitHub too. GitHub, and the
servers it sends the game to for the files, see your IP address, which file is asked for, and the program name `Sloppi64` (on Linux
`SloppiClient/0.1`), as with any download, under GitHub's own privacy policy. The game adds nothing about you, your PC or the version you
have. We don't receive your address: GitHub shows us only how often each file was downloaded. If you choose to open the download page, your
browser does that, with its own settings.

On Windows you say yes once, before the download. After that the game restarts to install the update, and a later start finishes, undoes or
drops that same update without asking again. The updater downloads and installs nothing else. On Linux the game downloads and installs
no updates: it only offers to open the download page.

**If you only have the original ROM.** The first start then also needs the Smash Remix team's patch, and offers to download it from their page
on GitHub (63 MB). It downloads nothing before you say yes, and you can get the file yourself instead. GitHub, and the servers it sends the
game to for the file, see your IP address, which file is asked for, and the program name `Sloppi64` (on Linux `SloppiClient/0.1`), as with any
download, under GitHub's own privacy policy. The game adds nothing about you, your PC or your ROM, and we receive nothing. The game doesn't
keep the download: if set-up runs again, it needs the patch again, and asks you again unless the
file lies next to your ROM. CHECK FOR UPDATES has nothing to do with this. If you
choose to open the team's page, your browser does that, with its own settings.

**Uploads, only if you turn them on.** Replays and debug logs are off by default. Each has a switch in the game's OPTIONS and under My
account on the website. They are only about matches with a result (see above), so not about rematches from the character select, ROOMS or
Direct IP.
- *Replays:* after a match that begins and ends while this is on, the game sends what is needed to play it again: the button inputs,
  fighters, costumes, stage, rules, the settings that affect play, scores, the random seed, the build number and other numbers that the
  match started from. It is numbers only, with no field for a name, an address or an account. The server stores it with the match. The
  players in it, and the organiser if it was a tournament set, can see and download it, with your friend code.

  The owner of the server can also browse, watch and download it, to find faults and also just to see how people play. What counts is the
  player who uploaded it: they must have turned replays on under My account on the website while the page there said this, and it is only about
  uploads from then on. **So if another player in your match agreed, the owner can watch that match too, with your inputs, even if you have
  uploads off.** The page names you only if you agreed as well. In a tournament match it shows the event and the
  round, so the owner could still work out who you are. Matches of anyone who has *Let others watch my matches*
  turned off, or who has deleted their account, are left out. When the uploader turns replays off, the owner can't open them there any more;
  copies already downloaded stay. The owner opens other replays only to look into a problem.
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

**Backups.** On our server, a separate job that is not part of this repository copies the database once a day and keeps the last 14 copies on
the same server. The database holds what is described above; the replay and debug log files themselves are not copied. So something that you remove, your account included, or that the
server deletes after 30 days, can stay in a copy for about 14 days more. Before an update of the server the owner makes one more copy; those
are deleted by hand. A copy is only used to repair the service.

**If the server's database is restored from a backup,** older data can come back, also data that this page says is removed: for example an
old password, or an account that was deleted since. The server has a tool for its owner that prepares a backup first. It turns uploads off
for every account, signs everybody out, removes every start.gg link, and deletes the accounts again that the replaced database knows as
deleted, and turns *Let others watch my matches* off for the accounts that have it off there. If that database is lost or can't be read, it
can't do those last two things, and the switch may be back to an older state: look at it again. If something is back that you had removed,
write to us.

**How long uploads stay.** The server deletes uploads and connection figures older than 30 days (a setting of the server) when it starts and
then once a day, so they can stay up to a day longer. Its owner can download both to look into a problem, and replays also as described above. Those copies, and any backups the
owner makes by hand, are not deleted automatically.

**start.gg.** If you link it, the server stores your start.gg user id and tag, and encrypted access tokens. Unlinking, or deleting your
account, removes them. If an organiser imports an event that you entered, the server also stores your start.gg tag and results in it, and
for sets that are played here your start.gg id, even if you never linked anything or have no account. That stays until the organiser removes
the event.

**Your IP address.** The server sees it while you are connected, uses it to connect players and to limit repeated sign-ins, and may write it
to its technical logs. It is not saved in the account database. When a game asks for a sign-in code, the server keeps that
game's network in memory, for 10 minutes and then until the next game asks: the page fills in the code by itself only for a browser in the same
network. When our server sets up a match (Quick Play, Friend Code, tournaments), **the
games of all players learn each other's internet address** from it, so that they can connect directly, also if the match then goes through the
server. Your game also tells the server **your PC's address in the home network**. The server keeps it only in memory, and passes it on only to
players of the match who have the same internet address as you: two PCs behind one router, but also strangers, if your mobile provider or VPN
gives many people one address. ROOMS works differently, see below. In Direct IP with three or four players, the host's game tells everyone the
address that it sees of each player; for a player in the host's own network that is the home network address.

**ROOMS** is another program on the same server, made by Jay-Day (`server/rooms`). When you open ROOMS, your game sends it your tag, the
address and port of your PC in the home network, the game's version and a checksum of your ROM. Others in ROOMS see your tag and what you
are doing there. Their games can get your internet address, to measure the connection, and in a match also the address in the home network.
It has no accounts and keeps rooms only in memory. But it writes names, internet addresses with their country, rooms and matches to its
technical log, and keeps a file of addresses that it has banned or slowed down.

**Discord.** If the server owner sets up a Discord channel, it can post your tag when you wait in Quick Play, and friend codes with rank and
rating in the daily ranked summary. Those posts stay when you delete your account.

**Cookies.** The website sets one sign-in cookie. The replay page on your own PC sets one of its own, which only the game reads. No adverts, no
analytics.

**Deleting your account.** Use the button under My account. It removes your tag, friend code, password, ratings, sessions, start.gg link and
any events you imported. Past matches and their results stay, without your name. The account's random id stays too, with the times when it was
made and deleted. Uploads already made are hidden from other players at once and deleted after 30 days. Your tag can remain in tournament
brackets and daily ranking snapshots; email us to have it removed. A tournament that was made on this server without start.gg shows the
friend codes in it to anyone, until the server restarts.

Someone else's server running this code has its own owner, and can keep things for longer or shorter.
