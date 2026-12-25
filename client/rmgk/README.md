# RMG-K netcode (GPL-3.0)

Unchanged files from [Jay-Day/RMG-K](https://github.com/Jay-Day/RMG-K), with their notices. `UPSTREAM` records the commit
and each file's SHA-256; `scripts/test_check_public.py` checks them. Don't edit them: adapt from `../port/netplay`.

- `Source/RMG-Core/rmgk_gekko.*`: the rollback session (time sync, live delay change). Built as `rmgk_core`, and into the game.
- `Source/RMG-Core/RollbackNetcode.*`: only the header is used.
- `Source/RMG-Core/LobbyIce.*`: not used yet.
- `GekkoNet-main`: RMG-K's fork of GekkoNet (BSD-2-Clause) with zpp (MIT).
