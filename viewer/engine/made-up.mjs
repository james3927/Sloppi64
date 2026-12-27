// A made-up engine: two blocks that run, jump and hit each other, driven only by the recorded inputs.
// It stands in for the real game, so that the page can be built and tested without any game data. Calls: README.md.
import { Refused } from './refused.mjs';
export { Refused };
export const BUILD = 'made-up-1';
export const LEFT = 1, RIGHT = 2, JUMP = 4, HIT = 8;
const FLOOR = 70, SAVE_EVERY = 300, CAMERAS = ['game', 'follow', 'stage', 'side', 'top', 'free'], OVERLAYS = ['attack', 'body', 'contact'], LAYOUTS = ['one', 'pair', 'corner'];

const start = () => ({ cam: 0, seen: 0, f: [-30, 30].map(x => ({ x, y: 0, vx: 0, vy: 0, dmg: 0, stocks: 4, hit: 0, away: 0 })) });

// One step of the game. As in the real game, the state includes the game's own camera, and the game looks at it:
// `seen` counts the steps on which a fighter is out of the picture.
function advance(s, inputs) {
  if (s.f.some(f => !f.stocks)) return;
  s.f.forEach((f, n) => {
    if (f.away) { if (!--f.away) Object.assign(f, { x: n ? 20 : -20, y: 40, vx: 0, vy: 0, dmg: 0 }); return; }
    const key = inputs[n], other = s.f[1 - n], ground = f.y === 0 && Math.abs(f.x) <= FLOOR;
    const want = (key & RIGHT ? 1 : 0) - (key & LEFT ? 1 : 0);
    f.vx += (want * 1.2 - f.vx) * (ground ? 0.2 : 0.04);
    if (key & JUMP && ground) f.vy = 2.4;
    if (f.hit) f.hit--;
    else if (key & HIT) {
      f.hit = 20;
      if (!other.away && Math.hypot(other.x - f.x, other.y - f.y) < 14) {
        other.dmg += 9;
        other.vx = Math.sign(other.x - f.x || 1) * (1 + other.dmg / 30);
        other.vy = 1 + other.dmg / 60;
        other.y += 0.01;
      }
    }
    f.vy -= 0.08; f.x += f.vx; f.y += f.vy;
    if (f.y <= 0 && f.y > -6 && f.vy <= 0 && Math.abs(f.x) <= FLOOR) { f.y = 0; f.vy = 0; }
    if (Math.abs(f.x) > 140 || f.y < -60) { f.stocks--; f.away = 60; }
  });
  s.cam += ((s.f[0].x + s.f[1].x) / 2 - s.cam) * 0.05;
  if (s.f.some(f => Math.abs(f.x - s.cam) > 60)) s.seen++;
}

function fingerprint(s) {
  let h = 0x811c9dc5;
  const bytes = new Uint8Array(new Float64Array([s.cam, s.seen, ...s.f.flatMap(f => Object.values(f))]).buffer);
  for (const b of bytes) h = Math.imul(h ^ b, 0x01000193);
  return h >>> 0;
}

/** A made-up match: random but repeatable inputs, with checkpoints every `every` steps (0 = none). */
export function makeMatch({ seed = 1, steps = 3000, every = 300 } = {}) {
  let r = seed >>> 0;
  const random = () => { r = (Math.imul(r, 1664525) + 1013904223) >>> 0; return r / 4294967296; };
  const inputs = [new Uint8Array(steps), new Uint8Array(steps)], held = [0, 0], left = [0, 0];
  const s = start(), checkpoints = [];
  for (let i = 0; i < steps; i++) {
    for (const n of [0, 1]) {
      if (!left[n]--) {
        left[n] = 6 + Math.floor(random() * 24);
        const closer = s.f[1 - n].x > s.f[n].x ? RIGHT : LEFT;
        held[n] = (random() < 0.75 ? closer : closer ^ 3) | (random() < 0.3 ? JUMP : 0) | (random() < 0.6 ? HIT : 0);
      }
      inputs[n][i] = held[n];
    }
    advance(s, [inputs[0][i], inputs[1][i]]);
    if (every && (i + 1) % every === 0) checkpoints.push([i + 1, fingerprint(s)]);
  }
  return { format: 'made-up', build: BUILD, players: ['Comet', 'Boulder'], inputs, checkpoints };
}

/** @param {{canvas?: HTMLCanvasElement}} [options] without a canvas nothing is drawn, everything else works */
export function createEngine({ canvas } = {}) {
  const listeners = {}, tell = (event, value) => (listeners[event] || []).forEach(fn => fn(value));
  let match, inputs, length, live, state, at, saved, playing = false, speed = 1, owed = 0, waiting = false, over = false;
  let views = [{ camera: { kind: 'game' }, overlays: [], strength: 1 }], corner = false;
  const need = () => { if (!match) throw new Error('No match is loaded'); };
  const whole = (n, what) => { if (!Number.isInteger(n)) throw new TypeError(`${what} must be a whole number`); return n; };

  function forward() {
    advance(state, [inputs[0][at], inputs[1][at]]);
    if (++at % SAVE_EVERY === 0) saved.set(at, structuredClone(state));
  }
  function go(to) {
    to = Math.max(0, Math.min(length, to));
    // From the nearest saved state, unless we are already between it and the goal.
    const from = Math.floor(to / SAVE_EVERY) * SAVE_EVERY;
    let near = from;
    while (!saved.has(near)) near -= SAVE_EVERY;
    if (at > to || at < near) { at = near; state = structuredClone(saved.get(near)); }
    while (at < to) forward();
    owed = 0; waiting = false; over = false;
    draw(); tell('step', at);
    return at;
  }
  function prove() {
    if (!match.checkpoints?.length) return ['uncompared', 'This file has no checkpoints to compare with.'];
    const s = start(); let i = 0;
    for (const [step, value] of match.checkpoints) {
      while (i < step) { advance(s, [inputs[0][i], inputs[1][i]]); i++; }
      if (fingerprint(s) !== value) return ['unproven', `The replay differs from the original at step ${step} or shortly before.`];
    }
    return ['exact', `All ${match.checkpoints.length} checkpoints of the original match are equal.`];
  }
  const bytes = list => {
    if (!Array.isArray(list) || list.length !== 2 || list.some(p => !(p instanceof Uint8Array)) || list[0].length !== list[1].length) throw new Refused('This replay is damaged.');
    return list;
  };

  // The camera here is worked out for the picture only. It reads the state and never writes it.
  function draw() {
    if (!canvas || !match) return;
    const g = canvas.getContext('2d'), W = canvas.width, H = canvas.height, half = views.length > 1 && !corner;
    views.forEach(({ camera, overlays, strength = 1 }, v) => {
      const small = corner && v, w = small ? W * 0.32 : half ? W / 2 : W, h = small ? w * 0.75 : H, left = small ? W * 0.97 - w : half ? w * v : 0, top = small ? H * 0.04 : 0;
      const target = state.f[camera.player || 0], kind = camera.kind;
      const free = kind === 'free', cx = kind === 'game' ? state.cam : kind === 'follow' ? target.x : free ? camera.x || 0 : 0, cy = kind === 'follow' ? target.y : free ? camera.y ?? 20 : 20;
      const zoom = w / (camera.distance || (kind === 'follow' ? 110 : kind === 'stage' ? 300 : 190));
      const turn = Math.cos(camera.yaw ?? (kind === 'side' ? 1.3 : 0)), tilt = Math.cos(camera.pitch ?? (kind === 'top' ? 1.1 : 0));
      const X = x => left + w / 2 + (x - cx) * turn * zoom, Y = y => top + h / 2 - (y - cy) * tilt * zoom;
      g.save(); g.beginPath(); g.rect(left, top, w, h); g.clip();
      g.fillStyle = '#2a0f1c'; g.fillRect(left, top, w, h);
      g.fillStyle = '#c98a4e'; g.fillRect(X(-FLOOR), Y(0), X(FLOOR) - X(-FLOOR), 6 * zoom);
      state.f.forEach((f, n) => {
        if (f.away || !f.stocks) return;
        const size = 10 * zoom;
        g.fillStyle = n ? '#62c6ff' : '#ff7a6b'; g.fillRect(X(f.x) - size / 2, Y(f.y) - size, size, size);
        g.globalAlpha = strength; g.lineWidth = 2;
        if (overlays.includes('body')) { g.strokeStyle = '#ffe24a'; g.strokeRect(X(f.x) - size / 2, Y(f.y) - size, size, size); }
        if (overlays.includes('attack') && f.hit > 15) { g.strokeStyle = '#ff3b30'; g.beginPath(); g.arc(X(f.x), Y(f.y) - size / 2, 14 * zoom, 0, 7); g.stroke(); }
        if (overlays.includes('contact')) { g.strokeStyle = '#d678ff'; g.beginPath(); g.moveTo(X(f.x) - size / 2, Y(f.y)); g.lineTo(X(f.x) + size / 2, Y(f.y)); g.stroke(); }
        g.globalAlpha = 1;
      });
      g.restore();
    });
  }

  return {
    info: () => ({ name: 'Made-up engine', build: BUILD, stepsPerSecond: 60, cameras: [...CAMERAS], overlays: [...OVERLAYS], views: 2, layouts: [...LAYOUTS] }),
    async load(next) {
      if (next?.format !== 'made-up') throw new Refused('This is not a replay that this page can play.');
      if (next.build !== BUILD) throw new Refused('This replay needs another game version.');
      const list = bytes(next.inputs);
      match = next; inputs = list; length = list[0].length; live = !!next.live;
      state = start(); at = 0; saved = new Map([[0, structuredClone(state)]]); playing = waiting = over = false; owed = 0;
      const [label, why] = live ? ['uncompared', 'A live match can only be compared when it is over.'] : prove();
      draw(); tell('ready', 0);
      return { steps: length, players: [...next.players], live, label, why };
    },
    play() { need(); playing = true; },
    pause() { playing = false; owed = 0; },
    setSpeed(x) { if (!(x > 0 && x <= 8)) throw new RangeError('Speed must be above 0 and at most 8'); speed = x; },
    frame(ms) {
      need();
      if (playing) {
        // After a pause of the browser (a hidden tab) go on from here instead of racing to catch up.
        owed += Math.min(ms, 250) * speed * 60 / 1000;
        const before = at;
        // The small margin keeps a refresh of exactly 1/60 second from losing a step to rounding.
        while (owed >= 1 - 1e-6 && at < length) { owed -= 1; forward(); }
        if (at !== before) { waiting = false; tell('step', at); }
        if (at === length) {
          owed = 0;
          if (live) { if (!waiting) { waiting = true; tell('waiting', at); } }
          else { playing = false; if (!over) { over = true; tell('ended', at); } }
        }
      }
      draw();
      return at;
    },
    async step(n) { need(); this.pause(); return go(at + whole(n, 'Step')); },
    async seek(to) { need(); return go(whole(to, 'Step')); },
    async scan() {
      need();
      const s = start(), out = { damage: [[], []], stocks: [[], []] };
      for (let i = 0; i <= length; i++) {
        s.f.forEach((f, n) => { out.damage[n].push(f.dmg); out.stocks[n].push(f.stocks); });
        if (i < length) advance(s, [inputs[0][i], inputs[1][i]]);
      }
      return out;
    },
    setViews(list, layout = list?.length > 1 ? 'pair' : 'one') {
      if (!Array.isArray(list) || !list.length || list.length > 2) throw new RangeError('One or two pictures');
      if (!LAYOUTS.includes(layout) || (layout === 'one') !== (list.length === 1)) throw new RangeError(`No such layout: ${layout}`);
      for (const v of list) {
        if (!CAMERAS.includes(v.camera?.kind)) throw new RangeError(`No such camera: ${v.camera?.kind}`);
        for (const o of v.overlays || []) if (!OVERLAYS.includes(o)) throw new RangeError(`No such overlay: ${o}`);
      }
      corner = layout === 'corner';
      views = list.map(v => ({ strength: 1, ...v, camera: { ...v.camera }, overlays: [...v.overlays || []] }));
      draw();
    },
    fingerprint() { need(); return fingerprint(state); },
    append(more) {
      need(); if (!live) throw new Error('Only a live match can grow');
      const list = bytes(more);
      inputs = inputs.map((p, n) => { const all = new Uint8Array(p.length + list[n].length); all.set(p); all.set(list[n], p.length); return all; });
      length = inputs[0].length;
    },
    end() { need(); live = false; },
    on(event, fn) { (listeners[event] ||= []).push(fn); return () => { listeners[event] = listeners[event].filter(f => f !== fn); }; },
  };
}
