// Recorded inputs in one form for every file kind: per player {x, y, b}: stick -80..80, and the buttons with the console's own bits.
// Index i holds the input that leads from step i to step i + 1.
import { LEFT, RIGHT, JUMP, HIT } from '../engine/made-up.mjs';
import { STEPS } from './match.mjs';
export const BUTTONS = [['A', 0x8000], ['B', 0x4000], ['Z', 0x2000], ['L', 0x20], ['R', 0x10], ['C', 0x0f]];
const ARROWS = ['↑', '↗', '→', '↘', '↓', '↙', '←', '↖'], REACH = 80;
const names = bits => BUTTONS.filter(([, v]) => bits & v).map(([l]) => l);

/** The made-up game has four keys; they become a stick, a C button (jump) and A (hit). */
export const fromMadeUp = inputs => inputs.map(p => ({
  x: Int8Array.from(p, k => (k & RIGHT ? REACH : 0) - (k & LEFT ? REACH : 0)), y: new Int8Array(p.length),
  b: Uint16Array.from(p, k => (k & HIT ? 0x8000 : 0) | (k & JUMP ? 0x08 : 0)),
}));
/** The input that is in effect at a step (nothing yet at step 0). Stick as -1..1. */
export const padAt = (p, step) => step > 0 && step <= p.b.length ? { x: Math.max(-1, Math.min(1, p.x[step - 1] / REACH)), y: Math.max(-1, Math.min(1, p.y[step - 1] / REACH)), b: p.b[step - 1] } : { x: 0, y: 0, b: 0 };
export function word(p, step) {
  const { x, y, b } = padAt(p, step), way = Math.hypot(x, y) < 0.4 ? '' : ARROWS[Math.round(Math.atan2(x, y) / Math.PI * 4 + 8) % 8];
  return way + names(b).join('');
}
/** The last inputs, newest first: [what, for how many steps]. Short pauses are left out. */
export function history(p, step, lines = 6) {
  const out = []; let now = word(p, step), n = 0;
  for (let i = step; i > 0 && step - i < 600 && out.length < lines; i--) {
    const w = word(p, i);
    if (w === now) { n++; continue; }
    if (now || n > 20) out.push([now, n]);
    now = w; n = 1;
  }
  if (out.length < lines && n && now) out.push([now, n]);
  return out;
}
/** Numbers of the inputs alone, up to a step. Only `before` also needs the hits. */
export function inputNumbers(pads, hits, upto) {
  return pads.map((p, n) => {
    const presses = [], map = new Uint32Array(81), last = Math.min(upto, p.b.length); let held = 0, moves = 0, away = false;
    for (let i = 0; i < last; i++) {
      const fresh = p.b[i] & ~(i ? p.b[i - 1] : 0), x = p.x[i] / REACH, y = p.y[i] / REACH, far = Math.hypot(x, y) > 0.5;
      if (p.b[i]) held++;
      for (const l of names(fresh)) presses.push([i + 1, l]);
      if (far && !away) moves++;
      away = far;
      const col = Math.max(0, Math.min(8, Math.round((x + 1) * 4))), row = Math.max(0, Math.min(8, Math.round((1 - y) * 4)));
      if (row !== 4 || col !== 4) map[row * 9 + col]++;
    }
    const before = {}, mine = hits.filter(h => h.by === n && h.t <= upto);
    for (const h of mine) { const l = presses.filter(([t]) => t <= h.t && h.t - t < 45).slice(-2).map(q => q[1]).join(' then ') || 'nothing'; before[l] = (before[l] || 0) + 1; }
    return { perMinute: last ? Math.round((presses.length + moves) / (last / STEPS / 60)) : 0, presses: presses.length, held: presses.length ? Math.round(held / presses.length) : 0, map,
      before: Object.entries(before).sort((a, b) => b[1] - a[1]).slice(0, 3).map(([l, c]) => [l, Math.round(c / mine.length * 100)]) };
  });
}
