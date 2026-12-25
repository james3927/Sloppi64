# raphnet raw N64 input

Independent C++17 implementation from the N08 protocol documentation.

Build `raphnet_raw.cpp` and `raphnet_menu.cpp` with `RAPHNET_WITH_SDL_HID`,
SDL2 (2.32), ImGui and thread support. Supply the three `raphnet_cfg_*` hooks
in `raphnet_raw.h`. On the UI thread call `port_raphnet_init()` after SDL starts,
`port_raphnet_draw_settings()` inside the settings child, and
`port_raphnet_shutdown()` before SDL quits.

Pass **zero-based** game ports 0–3 to `port_raphnet_override`. Use normal input
only when it returns zero. A mapped port returns one with neutral values until
a good sample arrives. `port_raphnet_port_connected` reports the latest read.

Raw mode defaults off. The poll target defaults to 1000 µs (250–4000 µs).
Adapters and channels use zero-based indices in the **last scan order**.
Unset game ports take successive channels in that order. Selecting None saves
adapter -1. Rescan after unplugging an adapter and check the assignments if the
order changes. Controller timeouts recover automatically.

Assumptions are that feature counts include report ID 0, suspend/resume echo
the command, and version text starts just after the echo. A valid status has
count 4. A failed BLOCK_IO slot reserves four bytes before the next count.
RAW_SI ignores reply byte 1. Rates count status exchanges across adapters,
and errors count failed channels or failed exchanges since the last scan.

Run the standalone fake-transport tests from this directory.

```sh
g++ -std=c++17 -Wall -Wextra -pthread test_raphnet_raw.cpp raphnet_raw.cpp -o /tmp/t && /tmp/t
```
