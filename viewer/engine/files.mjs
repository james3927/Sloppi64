// Replay files. readReplay() checks a file and turns it into what the page shows and what the game plays (.ssb64r, its own form).
// The layout of a .slrp is in client/port/netplay/match_start.h.
import { Refused, Empty } from './refused.mjs';
const MOST = 64 << 20, MOST_STEPS = 108000, SLOTS = 4, MAN = 0, NOBODY = 2, NO_FIGHTER = 28, STATE_BYTES = 485, CONFIG_HEAD = 14, EXTRA = 0x58445253, START = 6;
const DAMAGED = 'This replay file is damaged or cut short.';
export const FIGHTERS = { 0: 'Mario', 1: 'Fox', 2: 'Donkey Kong', 3: 'Samus', 4: 'Luigi', 5: 'Link', 6: 'Yoshi', 7: 'Captain Falcon', 8: 'Kirby', 9: 'Pikachu', 10: 'Jigglypuff', 11: 'Ness', 0x1d: 'Falco', 0x1e: 'Ganondorf', 0x1f: 'Young Link', 0x20: 'Dr. Mario',
  0x21: 'Wario', 0x22: 'Dark Samus', 0x26: 'Lucas', 0x34: 'Bowser', 0x36: 'Piano', 0x37: 'Wolf', 0x38: 'Conker', 0x39: 'Mewtwo', 0x3a: 'Marth', 0x3b: 'Sonic', 0x3e: 'Sheik', 0x3f: 'Marina', 0x40: 'Dedede', 0x41: 'Goemon', 0x42: 'Peppy', 0x43: 'Slippy',
  0x44: 'Banjo', 0x46: 'Ebisumaru', 0x47: 'Dragon King', 0x48: 'Crash', 0x49: 'Peach', 0x4a: 'Roy', 0x4b: 'Dr. Luigi', 0x4c: 'Lanky Kong' };
export const STAGES = { 6: 'Dream Land', 16: 'Final Destination', 49: 'Battlefield' };

/** Reads numbers in order; stops with a plain reason when the file ends too early. */
class Bytes {
  constructor(data, at = 0) { this.data = data; this.view = new DataView(data.buffer, data.byteOffset, data.byteLength); this.at = at; }
  take(n) { if (n < 0 || this.at + n > this.data.length) throw new Refused(DAMAGED); const from = this.at; this.at += n; return from; }
  u8() { return this.view.getUint8(this.take(1)); }
  u16(little = true) { return this.view.getUint16(this.take(2), little); }
  u32(little = true) { return this.view.getUint32(this.take(4), little); }
  some(n) { return this.data.subarray(this.take(n), this.at); }
}
const text = (data, n = 4) => String.fromCharCode(...data.subarray(0, n));

/** The rules inside a version 2 file: the packet that a host sends to the other players, big-endian. */
function rules(config) {
  const r = new Bytes(config), big = () => r.u32(false); big(); r.some(2); const build = big(); r.some(2); r.some(2); if (r.at !== CONFIG_HEAD) throw new Refused(DAMAGED);
  const m = {}; for (const k of ['magic', 'version', 'scene', 'count', 'stage', 'stocks', 'minutes', 'itemSwitch', 'items', 'remixItems', 'seed', 'type']) m[k] = big();
  m.bytes = r.some(8); m.slots = Array.from({ length: SLOTS }, () => r.some(7)); return { ...m, build };
}

function slrp(data) {
  const r = new Bytes(data, 4), version = r.u32();
  if (version !== 1 && version !== 2) throw new Refused('This replay was made by a newer Sloppi64. Update to watch it.');
  const build = r.u32(); let players, picks, stage, seed, record = null, meta = null, assumed = [];
  if (version === 2) {
    players = r.u8(); const config = r.some(r.u16()); if (r.u16() !== STATE_BYTES) throw new Refused(DAMAGED); r.some(STATE_BYTES);
    record = data.slice(0, r.at); record.set([0x53, 0x4c, 0x53, 0x50, 3, 0, 0, 0]); // the same bytes open a live stream: "SLSP" version 3, which the game reads
    meta = rules(config); if (meta.count !== players || meta.build !== build) throw new Refused(DAMAGED);
    ({ stage, seed } = meta); picks = meta.slots.slice(0, players).map(s => ({ fighter: s[1], costume: s[2] }));
  } else {
    seed = r.u32(); stage = r.u32(); players = r.u8(); if (players < 1 || players > SLOTS) throw new Refused(DAMAGED);
    picks = Array.from({ length: players }, () => ({ fighter: r.u8(), costume: r.u8() })); assumed = ['4 stocks', '8 minutes', 'items off', 'all other rules as Sloppi64 has them at first'];
  }
  if (players < 1 || players > SLOTS) throw new Refused(DAMAGED);
  const steps = r.u32(); if (!steps && r.at === data.length) throw new Empty('This match ended before it began.');
  if (!steps || steps > MOST_STEPS) throw new Refused('This replay is empty or longer than 30 minutes.');
  if (data.length - r.at !== steps * players * 4) throw new Refused(DAMAGED);
  const pads = Array.from({ length: players }, () => ({ x: new Int8Array(steps), y: new Int8Array(steps), b: new Uint16Array(steps) }));
  for (let t = 0; t < steps; t++) for (const p of pads) { p.b[t] = r.u16(); p.x[t] = r.u8(); p.y[t] = r.u8(); }
  return { kind: 'slrp', build, players, picks, stage, steps, pads, assumed, file: pack({ players, picks, stage, seed, meta, steps, pads, record }) };
}

/** The game's own form: a head, the rules, four inputs per step, and for a version 2 file how the match began. */
function pack({ players, picks, stage, seed, meta, steps, pads, record }) {
  const out = new Uint8Array(28 + 84 + steps * 48 + (record ? 12 + 8 + record.length : 0)), v = new DataView(out.buffer); let at = 0;
  const u32 = x => { v.setUint32(at, x, true); at += 4; }, u8 = x => { out[at++] = x; }, slots = f => { for (let i = 0; i < SLOTS; i++) u8(f(i)); };
  const MAGIC = 0x53534e52, hash = checksum(steps, pads);
  for (const x of [MAGIC, 1, 84, 12, steps, SLOTS, hash]) u32(x);
  if (meta) { for (const x of [meta.magic, meta.version, meta.scene, players, stage, meta.stocks, meta.minutes, meta.itemSwitch, meta.items, seed]) u32(x); u8(meta.type); out.set(meta.bytes, at); at += 8; for (let k = 0; k < 7; k++) slots(i => meta.slots[i][k]); }
  else { for (const x of [MAGIC, 1, 22, players, stage, 3, 8, 0, 0, seed]) u32(x); for (const x of [1, 3, 0, 0, 0, 0, 100, 0, 0]) u8(x);
    for (const f of [i => i < players ? MAN : NOBODY, i => picks[i]?.fighter ?? NO_FIGHTER, i => picks[i]?.costume ?? 0, () => 0, () => 9, () => 3, () => 0]) slots(f); }
  at = 28 + 80; u32(meta ? meta.remixItems : 1);
  for (let t = 0; t < steps; t++) for (let i = 0; i < SLOTS; i++) { const p = pads[i]; u32(t); v.setUint16(at, p ? p.b[t] : 0, true); at += 2; u8(p ? p.x[t] : 0); u8(p ? p.y[t] : 0); u8(3); u8(0); u8(1); u8(0); }
  if (record) { for (const x of [EXTRA, 1, 1, START, record.length]) u32(x); out.set(record, at); }
  return out;
}
function checksum(steps, pads) {
  let h = 2166136261; const mix = x => { h = Math.imul(h ^ x, 16777619); };
  for (let t = 0; t < steps; t++) for (let i = 0; i < SLOTS; i++) { const p = pads[i]; mix(i); mix(t); mix(p ? p.b[t] : 0); mix(p ? p.x[t] & 255 : 0); mix(p ? p.y[t] & 255 : 0); }
  return h >>> 0;
}

/** The game's own form, as our tests record it. It holds its rules, but not always which build made it. */
function own(data) {
  const r = new Bytes(data, 4); if (r.u32() !== 1) throw new Refused(DAMAGED);
  const size = r.u32(), frame = r.u32(), steps = r.u32(); r.some(8); if ((size !== 80 && size !== 84) || frame !== 12 || !steps || steps > MOST_STEPS) throw new Refused(DAMAGED);
  const m = data.subarray(r.take(size), r.at), v = new DataView(m.buffer, m.byteOffset), used = [0, 1, 2, 3].filter(i => m[49 + i] !== NOBODY), players = used.length, body = r.take(steps * 48); let build = null;
  if (r.at < data.length) { if (r.u32() !== EXTRA) throw new Refused(DAMAGED); r.u32(); for (let n = r.u32(); n > 0; n--) { const tag = r.u32(), part = new Bytes(r.some(r.u32())); if (tag === START) { part.some(8); build = part.u32(); } } }
  const pads = used.map(i => { const p = { x: new Int8Array(steps), y: new Int8Array(steps), b: new Uint16Array(steps) }; for (let t = 0; t < steps; t++) { const at = body + t * 48 + i * 12; p.b[t] = r.view.getUint16(at + 4, true); p.x[t] = data[at + 6]; p.y[t] = data[at + 7]; } return p; });
  return { kind: 'ssb64r', build, players, slots: used, picks: used.map(i => ({ fighter: m[53 + i], costume: m[57 + i] })), stage: v.getUint32(16, true), steps, pads, assumed: [], file: data };
}

/** @param {Uint8Array} data @returns what the page shows (`players`, `picks`, `stage`, `steps`, `pads`, `assumed`, `build`) and `file` for the game; throws Refused */
export function readReplay(data) {
  if (data.length > MOST) throw new Refused('This file is too large to be a replay.');
  if (text(data) === 'SLRP') return slrp(data);
  if (text(data) === 'RNSS') return own(data);
  if (text(data) === 'S64R') throw new Refused('Console recordings (.s64rec) can’t be played here yet.');
  throw new Refused('This is not a replay file that this page knows.');
}
/** Names for the players of a file: the fighters, with a number when both picked the same. */
export function fighterNames(picks) {
  const names = picks.map(p => FIGHTERS[p.fighter] || 'Unknown fighter');
  return names.map((n, i) => names.filter(o => o === n).length > 1 ? `${n} ${names.slice(0, i + 1).filter(o => o === n).length}` : n);
}
