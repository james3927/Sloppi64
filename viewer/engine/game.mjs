// The real game behind the replay page. It answers the same calls as made-up.mjs (see README.md).
// The game is a WebAssembly program that sleeps between two steps. Waking it runs as many steps as `goal` asks for and comes back, so here a step is an
// ordinary call. Going back uses the game's own rollback snapshots ("places"): some all over the match, some for the last few steps.
import { Refused } from './refused.mjs';
import { readReplay, fighterNames } from './files.mjs';
const BOXES = { attack: 1, body: 2, grab: 4, contact: 8 }, KINDS = ['game', 'follow', 'stage', 'side', 'top', 'free'], LAYOUTS = ['one', 'pair', 'corner'];
const PLACES = 256, RECENT = 8, SPREAD = 60; // place 0 is the start, then the last few steps, then up to SPREAD all over the match
const UNIT = 21;                              // the page counts in the made-up game's units
const FILES = ['Sloppi64.o2r', 'Sloppi64.o2r.recipe', 'f3d.o2r', 'config.yml', 'gamecontrollerdb.txt'];
const DRAW = 1, SILENT = 2, SLEEP = 0, SLICE = 24, STUCK = 1200;
/** A file carries the release's id, or the form of it that matches over the RMG-K network core use (port/netplay/build_id.h). */
export const plays = (build, id) => !!build && ids(build).includes(id);
const ids = build => { const id = parseInt(build, 16) >>> 0; return [id, Math.imul(id ^ 0x524d474b, 16777619) >>> 0]; };
const breathe = () => new Promise(r => { const c = new MessageChannel(); c.port1.onmessage = r; c.port2.postMessage(0); });

let stored; // the player's game files, fetched once
const gameFiles = () => stored ??= Promise.all(FILES.map(async f => { const r = await fetch(new URL(`../game/${f}`, import.meta.url)); if (!r.ok) throw new Refused('The game’s own files are missing. Start Sloppi64 once with your ROM, then try again.'); return [f, new Uint8Array(await r.arrayBuffer())]; })).catch(e => { stored = undefined; throw e; });

/** @param {{place: HTMLElement, build?: string, env?: object, watch?: (step: number, game: object) => void, short?: number}} options `place` is the element that gets the picture; `build` the
 *  release this engine calculates like. For tests: settings for the game, a look at every step, and how many steps to leave out at the end. */
export function createEngine({ place, build = '', env = {}, watch, short = 0 } = {}) {
  const listeners = {}, tell = (event, value) => (listeners[event] || []).forEach(fn => fn(value));
  let M = null, frame = null, match = null, steps = 0, at = 0, playing = false, speed = 1, owed = 0, over = false, redraw = 0;
  let goal = 0, drawn = false, until = 0, last = -2, idle = 0, dead = false, seen, busy = Promise.resolve(), stats = {};
  let places = new Map(), gap = 600, shown = { views: [{ camera: { kind: 'game' }, overlays: [] }], layout: 'one' };
  let muted = false; const hear = () => { const sound = M?.SDL2?.audioContext; if (sound) muted ? sound.suspend() : sound.resume(); };
  const need = () => { if (!match) throw new Error('No match is loaded'); };
  const whole = (n, what) => { if (!Number.isInteger(n)) throw new TypeError(`${what} must be a whole number`); return n; };

  /* ---- the game asks before every step: sleep, draw, or run without a picture ---- */
  function turn(t) {
    if (!M) return SLEEP;
    if (t !== last) { last = t; idle = 0; if (t >= 0) arrive(t); } else idle++;
    if (t < 0 ? performance.now() > until : t >= goal || performance.now() > until) return SLEEP;
    if (idle > STUCK) { dead = true; return SLEEP; }
    const end = M._viewer_end(); if (end >= 0 && t >= end) { dead = true; return SLEEP; } // the match is over before its inputs are
    return t >= 0 && drawn && t >= goal - 1 ? DRAW : SILENT;
  }
  function arrive(t) {
    for (let n = 0; n < match.players; n++) { const slot = match.slots[n]; seen.damage[n][t] = Math.max(0, M._viewer_player(slot, 0)); seen.stocks[n][t] = Math.max(0, M._viewer_player(slot, 1)); }
    watch?.(t, M);
    if (!places.has(0)) keep(0, t);
    else if (t % gap === 0 && ![...places.values()].includes(t)) keep(1 + RECENT + t / gap, t);
    else if (drawn && t > goal - RECENT) keep(1 + t % RECENT, t); // the last steps before a picture: one step back is quick, and a long way costs nothing more
  }
  function keep(place, t) { const a = performance.now(), size = M._viewer_keep(place); if (!size) return; places.set(place, t); stats.keep = performance.now() - a; stats.size = size; }
  /** Runs to a step, for at most `ms`. Answers whether it got there. */
  function run(to, draw, ms = 1e9) {
    dead = false; // the end that an earlier run met says nothing about this one
    goal = to; drawn = draw; until = performance.now() + ms;
    const wake = M.viewerWake; M.viewerWake = null; if (!wake) throw new Error('The game is not asleep'); wake();
    return M._viewer_tick() >= to || dead;
  }
  const now = () => M._viewer_tick();
  /** Goes to the place that is nearest before a step, if that is quicker than going on from here. `strictly` = not the step itself, so that there is one to draw. */
  function toward(to) {
    let best = -1, from = -1; for (const [p, t] of places) if (t < to && t > from) { best = p; from = t; }
    const here = now(); if (here < to && here >= from) return;
    if (best < 0) best = 0;
    const a = performance.now(); M._viewer_back(best); stats.back = performance.now() - a; last = -2;
  }
  async function travel(to) {
    if (to <= places.get(0)) { toward(places.get(0) + 1); run(places.get(0) + 1, true); M._viewer_back(0); last = -2; return; } // the picture of the first step
    toward(to); while (!run(to, true, SLICE)) await breathe();
  }
  /** One thing at a time; each waits for the one before. */
  const inTurn = job => { const mine = busy.catch(() => {}).then(job); busy = mine.catch(() => {}); return mine; };
  function look() {
    M._gmViewSetLayout(LAYOUTS.indexOf(shown.layout));
    shown.views.forEach(({ camera: c }, i) => M._gmViewSetCamera(i, KINDS.indexOf(c.kind), match.slots[c.player || 0], c.yaw || 0, c.pitch || 0, (c.distance || 0) * UNIT, (c.x || 0) * UNIT, (c.y || 0) * UNIT));
    M._gmViewSetBoxes(shown.views[0].overlays.reduce((bits, o) => bits | BOXES[o], 0));
  }

  async function open(data) {
    if (!document.createElement('canvas').getContext('webgl2')) throw new Refused('This browser can’t draw the game: it has no WebGL 2, or its graphics acceleration is switched off.');
    // The game hands out everything, so it has to be open. Asked first: a frame that can't be loaded would only stay white.
    const there = await fetch(new URL('../about.json', import.meta.url), { cache: 'no-store' }).catch(() => null);
    if (!there) throw new Refused('Sloppi64 is closed. Start it and choose REPLAYS again.');
    if (there.status === 403) throw new Refused('This page is from an earlier start of Sloppi64. Choose REPLAYS in the game again.');
    const game = await gameFiles(), box = document.createElement('iframe'); box.className = 'game'; box.tabIndex = -1; box.src = new URL('./game.html', import.meta.url);
    frame = box; place.prepend(box); await new Promise((ok, no) => { box.onerror = no; box.onload = ok; });
    const w = box.contentWindow; if (!w.start) await new Promise(ok => w.addEventListener('loaded-frame', ok, { once: true }));
    until = performance.now() + SLICE;
    M = await w.start({ game: Object.fromEntries(game), replay: data, env, hooks: { viewerTurn: turn, viewerAsleep() {} } });
    while (now() < 0) { if (dead) throw new Refused('This match does not start on this version of the game.'); await breathe(); run(0, false, SLICE); }
  }
  const close = () => { frame?.remove(); frame = M = match = null; };

  const api = {
    info: () => ({ name: 'Sloppi64', build, stepsPerSecond: 60, cameras: KINDS, overlays: Object.keys(BOXES), views: 2, layouts: LAYOUTS, strength: false, file: true }),

    /** @param {{data: Uint8Array, progress?: (part: number) => void}} file */
    load: ({ data, progress = () => {} }) => inTurn(async () => {
      const next = readReplay(data); // refuses before the open match is touched
      if (next.build !== null && !plays(build, next.build)) throw new Refused('This match was played on another version of Sloppi64, and this page can’t play that version yet.');
      cancelAnimationFrame(redraw); close();
      match = { slots: next.picks.map((_, i) => i), ...next }; steps = next.steps - short; gap = Math.max(300, Math.ceil(steps / SPREAD / 60) * 60); places = new Map(); stats = {};
      at = owed = 0; last = -2; idle = 0; dead = over = playing = false; speed = 1; const list = kind => Array.from({ length: next.players }, () => new kind(steps + 1)); seen = { damage: list(Uint16Array), stocks: list(Uint8Array) };
      const a = performance.now();
      try {
        await open(next.file); stats.boot = performance.now() - a;
        const b = performance.now(); while (!run(steps, false, SLICE)) { progress(now() / steps); await breathe(); }
        stats.scan = performance.now() - b; stats.speed = Math.round(now() / stats.scan * 1000);
        if (dead) { steps = now(); if (steps < 60) throw new Refused('This match does not play on this version of the game.'); }
        arrive(now()); const first = places.get(0); for (const kind of [seen.damage, seen.stocks]) for (const list of kind) list.fill(list[first], 0, first); // the game first rests after its first step
        look(); await travel(0);
      } catch (e) { close(); throw e instanceof Refused ? e : Object.assign(new Error('The game stopped: ' + e.message), { cause: e }); }
      tell('ready'); tell('step', 0);
      const why = match.assumed.length ? `The file does not hold all rules of the match. Assumed: ${match.assumed.join(', ')}.` : 'Calculated again from the recorded buttons. The file holds nothing to compare it with.';
      return { steps, players: fighterNames(match.picks), live: false, label: 'uncompared', why, pads: match.pads };
    }),

    play() { need(); if (playing) return; playing = true; owed = 0; hear(); },
    pause() { playing = false; },
    setSpeed(x) { if (!(x > 0 && x <= 16)) throw new RangeError('Speed must be more than 0 and at most 16'); speed = x; },
    step: n => { need(); whole(n, 'step'); playing = false; return api.seek(at + n); },
    seek(to) {
      need(); whole(to, 'seek'); to = Math.max(0, Math.min(steps, to));
      return inTurn(async () => { if (!match) return at; if (to !== at || redraw) { cancelAnimationFrame(redraw); redraw = 0; await travel(to); } at = to; owed = 0; over = at >= steps && over; tell('step', at); return at; });
    },
    scan: async () => { need(); const cut = l => l.map(p => Array.from(p.subarray(0, steps + 1))); return { damage: cut(seen.damage), stocks: cut(seen.stocks) }; },

    setViews(views, layout = views.length > 1 ? 'pair' : 'one') {
      if (!Array.isArray(views) || !views.length || views.length > 2) throw new RangeError('One or two pictures');
      if (!LAYOUTS.includes(layout) || (layout === 'one') !== (views.length === 1)) throw new RangeError('No such layout');
      for (const v of views) if (!KINDS.includes(v.camera?.kind) || !Array.isArray(v.overlays) || v.overlays.some(o => !(o in BOXES))) throw new RangeError('No such camera or overlay');
      shown = { views: structuredClone(views), layout }; if (!match || !M) return;
      look(); if (playing || redraw) return; // the next step shows it; while paused this step is drawn again
      // Once at a time: `redraw` stays set until the picture is drawn, with the last view that was asked for.
      redraw = requestAnimationFrame(() => inTurn(async () => { if (!redraw) return; redraw = 0; if (match && M && !playing) await travel(at); }));
    },

    frame(ms) {
      need(); if (!playing || !M?.viewerWake) return at;
      owed = Math.min(owed + Math.min(ms, 250) * 60 / 1000 * speed, 60); const n = Math.min(Math.floor(owed), steps - at); owed -= Math.floor(owed);
      if (n > 0) { run(at + n, true, 200); at = Math.min(now(), steps); tell('step', at); }
      if (at >= steps || dead) { playing = false; tell('ended'); }
      return at;
    },
    fingerprint: () => { need(); return M._viewer_fingerprint() >>> 0; },
    close() { cancelAnimationFrame(redraw); redraw = 0; playing = false; inTurn(async () => { if (!playing) close(); }); },
    mute(on) { muted = on; hear(); },
    append() { throw new Error('Not a live match'); },
    end() { throw new Error('Not a live match'); },
    on(event, fn) { (listeners[event] ??= []).push(fn); return () => { listeners[event] = listeners[event].filter(f => f !== fn); }; },
    /** Not for the page: how long things took, and the game itself, for tests. */
    inside: () => ({ stats, places, run, module: M, window: frame?.contentWindow }),
  };
  return api;
}
