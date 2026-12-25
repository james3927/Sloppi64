## In-game netplay lobby (N09)

Build `netplay_lobby.cpp` and `netplay_lobby_menu.cpp` as C++17 with the port providers
declared in `netplay_lobby.h`, ImGui and (on Windows) `ws2_32`. Call
`port_netplay_lobby_poll()` every frame, including in battle. Call
`port_netplay_lobby_draw()` inside the menu's open child region.

P1 hosts on UDP 7000. P2 enters a numeric IPv4 address with an optional port and
binds UDP 7001 by default. Both players choose a fighter and costume and check
Ready. The host selects the stage, delay and rollback window, then starts.
A duplicate costume advances P2's costume modulo the available count for that
match only. A sole costume requires a different fighter.

The lobby closes its socket **before** calling `port_netplay_begin_match`.
Release GekkoNet's port before calling `port_netplay_lobby_on_match_end`
(0 normal, 1 disconnect, 2 desync). Both peers rebind, increment the session
ID to discard old datagrams, keep picks and clear Ready. A Leave requested
during battle sends BYE at scene exit, when the port is available again.

### UDP packets

Every datagram starts with `SRNL`, type (u8), version (u8, 1), build ID (u32)
and session ID (u32, chosen by P2). Integers are big-endian. Unmarked fields
below are u8. After HELLO, only the selected IP, port and session are accepted.

| Type | Name | Payload |
| --- | --- | --- |
| 1 | HELLO | Empty. P2 retries every 250 ms until P1's PING. |
| 2 | REFUSE | Empty. P1's build differs. |
| 3 | PING | Time in ms (u32), revision (u32), fighter kind, costume, tap jump disabled, ready. P1 appends stage kind (i32), delay, rollback. |
| 4 | PONG | Echoed time (u32) for round-trip ping. |
| 5 | BYE | Empty. Leave the lobby. |
| 6 | START | Attempt (u32), P2 revision (u32), zero-based chunk index, total count, 1 to 1000 config bytes. |
| 7 | CHUNK_ACK | Attempt (u32), received index. |
| 8 | START_ACK | Attempt (u32). Config applied. |
| 9 | START_NAK | Attempt (u32), reason (1 apply failed, 2 pick changed, 3 incomplete). |

PING carries the latest pick every 250 ms and on change. Only newer revisions
replace picks. Joining, peer silence and incomplete starts time out after 5 s.
The host sends up to four chunks (1000 bytes each except the last) and retries
unacknowledged chunks every 100 ms. The completing chunk gets a final ACK or
NAK. P2 sends three final ACKs 20 ms apart and hands off immediately after the
third. P1 hands off 150 ms after the first ACK it receives. All timers run in
the frame poll.

### Standalone loopback test

```sh
g++ -std=c++17 -Wall -Wextra test_netplay_lobby.cpp netplay_lobby.cpp -o /tmp/t && /tmp/t
```

The test uses UDP 7300/7301, an ephemeral loopback relay for packet loss,
fake port providers and a controllable clock. It needs no ImGui or GekkoNet.
