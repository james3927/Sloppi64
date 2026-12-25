# Quick Play protocol

Send an explicit JSON boolean `ranked` on each Quick Play request. **Omitting it
selects Ranked**, even if an old client sends `"mode":"unranked"`. The old game
used that label for its rated Quick Play queue. To offer Unranked, send
`"ranked":false` and an optional `stage_id`. Both peers must launch the stage
returned by the server.

## Join or leave over WebSocket

Connect to `/v1/ws?token=<access_token>&build_id=1001`. The build ID defaults
to `0`. A valid connection gets a welcome such as
`{"type":"welcome","friend_code":"FOX#123","online":2}`. An invalid token
closes the socket with code 4401.

Ranked

```json
{"type":"queue_join","ranked":true,"region":"au","fkind":0,"costume":0,"tap_jump_disabled":0}
```

Unranked

```json
{"type":"queue_join","ranked":false,"stage_id":49,"region":"au","fkind":0,"costume":0,"tap_jump_disabled":0}
```

Only `type` is required. The region defaults to `"default"`. The three fighter
and control integers default to `0`. A non-boolean `ranked` gives
`{"type":"error","message":"ranked must be a boolean."}` and leaves the
previous queue entry in place.

Each valid join replaces the player's previous Quick Play entry. The server
only pairs identical builds in the same queue. It prefers the oldest player
in the same region, then the oldest compatible player in any region. A waiting
player gets `{"type":"queued","position":1}` with a one-based position in that
queue. A match sends `match_paired` to both players immediately. There is no
separate acknowledgement for the joining player. Send `{"type":"queue_leave"}`
to receive `{"type":"queue_left"}`. Disconnecting also removes the entry.

## Stage rules

| Pairing | Wire `mode` | `ranked` | Stage |
| --- | --- | --- | --- |
| Ranked Quick Play | `ranked` | `true` | Always Dream Land (6). All preferences are ignored. |
| Unranked Quick Play | `unranked` | `false` | Dream Land (6), Battlefield (49) or Final Destination (16). |
| Friend Code Direct | `direct` | `false` | The existing two-player Direct path stays on Dream Land (6). |

Unranked accepts only a JSON integer `stage_id` in `[6, 49, 16]`. A missing
field, null, float, string, boolean or unsupported ID counts as no preference.
With two valid picks the server draws once, giving each player a 50% chance.
Identical picks always select that stage. A single valid pick wins outright.
With no valid picks the server selects Dream Land (6).

All Friend Code and private lobby matches are unranked, even if the client
requests Ranked. For two-player Direct each peer sends the other's code, e.g.
`{"type":"direct_connect","friend_code":"BIRD#456","fkind":0,"costume":0,"tap_jump_disabled":0,"stage_kind":6}`.
The first peer receives `{"type":"direct_waiting","target":"BIRD#456"}` until
the reciprocal request arrives. start.gg set games and warm-ups have their own rules (event stages, `set` and
`friendly`). Neither affects Quick Play ratings.

## Pairing payload

Example for slot 0, the waiting player

```json
{
  "type": "match_paired",
  "mode": "unranked",
  "ranked": false,
  "match_id": "bd41515a-9564-4cbd-80d2-a0aa0841010c",
  "session_token": "1234567890123456789",
  "slot": 0,
  "opponent": "BIRD#456",
  "stage_id": 49,
  "stage_kind": 49,
  "rng_seed": 102030,
  "delay": 2,
  "rollback_frames": 7,
  "p1_fkind": 0,
  "p1_costume": 0,
  "p1_tap_jump": 0,
  "p2_fkind": 29,
  "p2_costume": 0,
  "p2_tap_jump": 1,
  "udp_host": "127.0.0.1",
  "udp_port": 7400
}
```

Only `slot` and `opponent` differ between Quick Play peers. Slot 0 is P1 and
slot 1 is P2. The session token is a decimal **string**. The UDP endpoint
comes from server configuration. The legacy game reads `stage_kind`, which
always equals `stage_id`. There is no separate `stage` field.

## Report the result over HTTP

Each participant posts JSON to `POST /v1/matches/{match_id}/result` with
`Authorization: Bearer <access_token>` and `Content-Type: application/json`.

```json
{"winner_slot":0,"end_reason":"stocks","final_tick":3600,"final_full_hash":"deadbeef","stocks_p1":2,"stocks_p2":0}
```

Use the same slot numbering on both clients. `winner_slot` is 0, 1 or -1
for a draw. `end_reason` is `stocks`, `time`, `disconnect` or `desync`.
`final_tick` is a nonnegative integer. `final_full_hash` is an 8–16 character
string. Both stock counts are optional integers from 0 to 99 and default to 0.
The match row controls rating eligibility. Report fields cannot change it.

Quick Play and Direct return HTTP 200 with one of these bodies

```json
{"match_id":"bd41515a-9564-4cbd-80d2-a0aa0841010c","status":"pending_opponent"}
```

```json
{"match_id":"bd41515a-9564-4cbd-80d2-a0aa0841010c","status":"verified","winner_user_id":"11bb3289-ecfa-4311-9961-457bb50c03d2"}
```

```json
{"match_id":"bd41515a-9564-4cbd-80d2-a0aa0841010c","status":"disputed","winner_user_id":null}
```

One report remains pending. The two winner slots and case-insensitive hashes
must agree for verification. A verified draw has `winner_user_id:null`.
Repeated reports after verification or dispute return the stored decision.
Errors include 401 for authentication, 403 for a nonparticipant, 404 for an
unknown match and 422 for invalid report fields.

Only a verified Ranked Quick Play result updates both players' Glicko-2
rating, deviation and volatility. A decisive result adds one win and one
loss. A draw scores 0.5 each with no W-L change. Unranked Quick Play and
Friend Code still store both reports and the decision with `matches.ranked=0`.
They leave all ratings and W-L counts untouched.

Use `GET /v1/leaderboard?mode=ranked` for standings. Older game requests
with `mode=unranked` or no mode read the same board and retain the legacy
response label. Historical Unranked and Direct rating rows remain archived.
On upgrade, only existing non-set matches labeled `ranked` get `ranked=1`.
The migration preserves existing ranked records and starts players without
one at 1500. It never replays past results.
