# Contributing

Bug reports and pull requests are welcome for everything in this repository.

1. Open an issue first for anything larger than a small fix.
2. Keep a pull request to one change, and add or update a test for it.
3. Run the checks for what you touched (commands in [docs/building.md](docs/building.md)), and always
   `python scripts/check_public.py`.
4. Don't edit files under `client/rmgk`. They are exact copies of RMG-K's, checked by hash. Adapt them from
   `client/port/netplay`.

**Never post or commit:** ROMs; `.o2r` files; textures, sounds, models or data taken from a game;
passwords, tokens or recovery codes; private addresses; other people's personal data. This includes issues, screenshots
and logs. Git keeps old commits, so removing a file later is not enough.

Use a GitHub no-reply address as your Git email if you want yours kept private.

By contributing you agree that your work is released under the GNU GPL, version 3.

**Security problems:** email admin@analogueone.com instead of opening an issue.
