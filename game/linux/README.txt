SLOPPI64 FOR LINUX: AN EXPERIMENT
=================================

Please try it and tell us how it goes. We have never run it on a real Linux
PC: only on a server, without a real screen, graphics card, sound or
controller. Something may not work for you.


WHAT YOU NEED
- A 64-bit Intel or AMD PC with a system from 2024 or newer. We tried only
  Ubuntu 24.04. Linux Mint 22, Debian 13, Fedora 40 and an up-to-date Arch are
  new enough by their version numbers, and nobody has tried them yet. Ubuntu
  22.04 and Debian 12 are too old (the program needs glibc @GLIBC@). We don't
  know whether it runs on a Steam Deck.
- About 300 MB of free space, and a graphics driver with OpenGL.
- A controller. The keyboard works too: X is A, C is B, Z is Z, Space is
  Start, W A S D is the stick, the arrow keys are the C buttons, E is L and
  R is R.
- Your own ROM (.z64, .n64 or .v64): Smash Remix 2.0.1, or the original Super
  Smash Bros. (US version). Either gives you the same game. There is no ROM in
  this package. The game checks the whole file: its SHA-1, as .z64, has to be
      13716381ed5e29be2606e0f4724b18fd00789d04  (Smash Remix 2.0.1)
      e2929e10fccc0aa84e5776227e798abc07cedabf  (original, US)
  Other versions are refused.
  To look at yours:  sha1sum YOUR-ROM.z64


HOW TO START
1. Open a terminal in the folder with the download and unpack it:
       tar xf @NAME@.tar.gz
2. Go into the new folder and start the game:
       cd @NAME@
       bash start.sh
   If something is missing on your PC, start.sh names it. Some file managers
   can start start.sh, too, but then you may not see what it says.
3. The first time, the game asks which ROM you have. Click "I have a Smash
   Remix 2.0.1 ROM" or "I only have the original Super Smash Bros. ROM". Then
   choose the ROM with Browse and press Extract. If Browse does nothing, drag
   the ROM onto the window or type its path. The game reads it once, which can
   take a minute, and writes Sloppi64.o2r next to the program. Never share that
   file: it is made from your ROM.
   With the original ROM the game also needs the Smash Remix team's patch.
   Instead of Extract, press "Download and go on" (63 MB, from the team's page
   on GitHub). GitHub sees your internet address then, as with any website. Or
   get smashremix2.0.1.zip there yourself, put it next to your ROM and press
   Extract:
   https://github.com/JSsixtyfour/smashremix/releases/tag/2.0.1
4. F11 switches between window and full screen. To quit, close the window.


ONLINE PLAY
- @ONLINE@
- How to make an account and find a match:
  https://github.com/james3927/Sloppi64/blob/main/docs/how-to-play.md
- If you are signed in, the game connects to the server
  sloppi64.analogueone.com each time it starts. If not, only when you use
  the online menus.
- Your sign-in (never your password) is saved in
  ~/.config/Sloppi64/sloppi_auth.json. Only your user account can read that
  file, but it is NOT encrypted, unlike on Windows. Never send it to anyone.
  "Sign out" in the game ends that sign-in on the server too.
- Your last 200 online matches, up to 100 MB, are kept as replays in
  ~/.config/Sloppi64/replays. Keeping them sends nothing.
- If XDG_CONFIG_HOME is set on your PC, that folder takes the place of
  ~/.config here.


NEW VERSIONS
At start-up the game asks GitHub whether a newer version is out, and if so it
offers to open the download page. It does not update itself. CHECK FOR UPDATES
in the options, under ONLINE & PRIVACY, turns the question off.
To update:
1. Close the game first. While it runs, it can't be replaced.
2. Delete the folders lib, licenses, viewer and yamls in your old folder.
   Nothing of yours is in them, and old files left there can do harm.
3. Unpack the new archive and copy what is inside the new folder into your old
   one: your settings and saves stay. In a terminal, with your names:
       cp -r Sloppi64-NEW-linux/. OLD-FOLDER/
   You can delete the new folder afterwards.
4. Keep your ROM ready: a new version may read it again. With the original ROM
   it then needs the patch again, too: the game doesn't keep its download.
The Linux version can come later than the Windows one. Once a new Windows
version is out, you can't play online until the new Linux version is out, too.


WHAT DOESN'T WORK
- raphnet N64 adapters in their special mode. They may still work as normal
  controllers.
- "Watch" links on the website don't open the game.
- The game can't install updates.


TELL US HOW IT GOES
Fill in the form "Linux feedback". It helps when it works, too:
https://github.com/james3927/Sloppi64/issues/new?template=linux.yml
Please say which system and version you have, which graphics card, whether you
use X11 or Wayland, and what start.sh or the game said, word for word, but
take your user name out if it is in there.
Everybody can read what you write there. So nothing from ssb64.log, not even a
few lines: it holds friend codes, and names of folders with your user name in
them. If we need it, send it by email to admin@analogueone.com.
Never send anybody sloppi_auth.json, Sloppi64.o2r or your ROM.


IF IT DOESN'T START
The game writes ssb64.log into its folder, new at each start, and
logs/asset-extract.log when it reads the ROM.


TO REMOVE IT
Sign out in the game first, if you signed in. Then delete the folder. Outside
of it the game leaves ~/.config/Sloppi64, ~/.local/state/Sloppi64, an almost
empty folder ~/.local/share/BattleShip and a small sound file,
/tmp/ssb64_dump.wav.


LICENCE
Sloppi64 is free software under the GNU GPL, version 3: LICENSE.txt. The
licences of everything else in here are in the folder licenses. The files in
lib are unchanged from the system this package was built on. The source is at
https://github.com/james3927/Sloppi64, and docs/building.md there says how to
build it. If you pass the program on, the licence asks you to offer the source
it was built from, too.
