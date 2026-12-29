# The engines behind the replay page
The page talks to an engine only through these calls. No game code or game data here.

- `game.mjs`: **the real game.** It runs in a frame of its own (`game.html`, `game-frame.mjs`, `gl-state.mjs`), one per match, and comes from `viewer/web/`.
- `files.mjs`: reads and checks replay files (`.slrp` versions 1 and 2, `.ssb64r`).
- `made-up.mjs`: a tiny two-player game that is really driven by the recorded inputs. The page is built and tested on it.
- `check.mjs`: the test every engine must pass, whatever game it plays.
- `test_engine.mjs`: runs that test on the made-up engine, and on faulty copies of it that must fail.

    node --test viewer/engine/test_engine.mjs

| Call | Answer |
|---|---|
| `info()` | `{name, build, stepsPerSecond, cameras, overlays, views, layouts}`; `views` = most pictures at once; `layouts`: `one`, `pair` (side by side), `corner` (the second one small, top right) |
| `await load(match)` | `{steps, players, live, label, why}`; throws `Refused` with a plain `message` when it can't play the match |
| `play()` `pause()` `setSpeed(x)` | |
| `frame(ms)` | the page calls it on every screen refresh; moves on by that much time and draws; answers the step |
| `await step(n)` `await seek(step)` | pauses (`step`), goes there, back or forward; answers the step it arrived at, never outside the match |
| `await scan()` | `{damage, stocks}`, each one list per player with one value per step; does not move the place in the match |
| `setViews([view, …], layout)` | one entry per picture: `{camera: {kind, player, yaw, pitch, distance, x, y}, overlays: [name, …], strength}`; angles in radians, `x` and `y` = what the free camera looks at; throws on names not in `info()`. **Never changes the match** |
| `fingerprint()` | one number for the state of the game at this step |
| `append(inputs)` `end()` | live matches only: more inputs; no more will come |
| `close()` | throws the open match away and frees its memory. An engine that keeps nothing may leave it out |
| `mute(on)` | sound off or on. An engine without sound leaves it out |
| `on(event, fn)` | `ready`, `step`, `waiting` (live, out of inputs), `ended`, `failed`; answers a function that stops it |

For the real game a match is `{data, progress}`: the bytes of the file, and a function that hears how far the first run through the match is. `load` answers also `pads`, the recorded inputs.
`info()` says `file: true` when the engine plays files, and `strength: false` when overlays have no strength.

Step 0 is the state before the first input; a match with N inputs per player has steps 0 to N. `label` is `exact` only when every checkpoint of the original was compared and equal, and `unproven` when one
differs. `uncompared` means that there is nothing to compare with: the page then shows no label. `why` holds the reason.
The engine reads the match, the views and the speed. What it calculates depends on nothing else: no clock and no random numbers of its own. `game.mjs` looks at the time only to work in short pieces, so that the page stays quick.
