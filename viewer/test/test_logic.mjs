// node --test viewer/test/test_logic.mjs       (the page's thinking, without a browser)
import test from 'node:test';
import assert from 'node:assert/strict';
import { mkdtempSync, rmSync, writeFileSync } from 'node:fs';
import { request } from 'node:http';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { readScan, findMoments, about, matchNumbers, clock } from '../page/match.mjs';
import { fromMadeUp, padAt, word, history, inputNumbers } from '../page/inputs.mjs';
import { OFF, SETS, toolsFor, toggle, clean, same, search, toViews } from '../page/tools.mjs';
import { readMarks, addMark, nearMark, label } from '../page/marks.mjs';
import { createEngine, makeMatch, LEFT, RIGHT, JUMP, HIT } from '../engine/made-up.mjs';
import { serve } from '../serve.mjs';

/** Damage and stocks from a list of [step, player, damage or 'out']. */
function scanOf(steps, events, players = 2) {
  const damage = Array.from({ length: players }, () => Array(steps + 1).fill(0)), stocks = Array.from({ length: players }, () => Array(steps + 1).fill(4));
  for (const [t, n, v] of events) for (let i = t; i <= steps; i++) if (v === 'out') { stocks[n][i]--; damage[n][i] = 0; } else damage[n][i] += v;
  return { damage, stocks };
}
const NAMES = ['Ann', 'Bob'];

test('hits and lost stocks', () => {
  const { hits, kos } = readScan(scanOf(900, [[100, 1, 10], [150, 1, 12], [300, 1, 'out'], [400, 0, 7]]));
  assert.deepEqual(hits.map(h => [h.t, h.by, h.who, h.d, h.at]), [[100, 0, 1, 10, 10], [150, 0, 1, 12, 22], [400, 1, 0, 7, 7]]);
  assert.deepEqual(kos, [{ t: 300, who: 1, at: 22, last: false }], 'keeps the damage although it goes back to zero on that step');
});
test('moments in plain words', () => {
  const s = readScan(scanOf(4000, [[100, 1, 10], [150, 1, 12], [300, 1, 'out'], [500, 0, 5], [560, 0, 5], [620, 0, 5], [900, 1, 9], [2000, 0, 'out'], [2100, 1, 'out'], [2200, 1, 'out'], [2300, 1, 50], [2400, 1, 'out']]));
  assert.deepEqual(findMoments(s).map(m => about(m, NAMES)), [
    ['Ann takes a stock', '2 hits, Bob at 22%'], ['Bob lands 3 hits in a row', '15% damage'], ['Ann falls', 'at 15%'], ['Bob falls', 'at 9%'], ['Bob falls', 'at 0%'], ['Ann wins the match', '1 hit, Bob at 50%']]);
  assert.ok(findMoments(s).every(m => m.t >= 0 && m.t <= m.end));
});
test('both players hitting at the same time are two runs, not a mix', () => {
  const m = findMoments(readScan(scanOf(900, [[100, 0, 3], [110, 1, 4], [120, 0, 3], [130, 1, 4], [140, 0, 3], [150, 1, 4]])));
  assert.deepEqual(m.map(x => [x.by, x.n, x.d]), [[1, 3, 9], [0, 3, 12]]);
});
test('with four players nobody is blamed for a hit', () => {
  const s = readScan(scanOf(900, [[100, 2, 10], [120, 2, 10], [140, 2, 10], [160, 2, 'out']], 4)), m = findMoments(s);
  assert.deepEqual(about(m[0], ['A', 'B', 'C', 'D']), ['C loses a stock', '3 hits, C at 30%']);
  assert.deepEqual(matchNumbers(s, m, 4, 900)[0], ['Stocks lost', [0, 0, 1, 0], '']);
});
test('numbers stop at the step that was seen', () => {
  const s = readScan(scanOf(900, [[100, 1, 10], [150, 1, 12], [300, 1, 'out'], [400, 0, 7]])), m = findMoments(s);
  const at = t => Object.fromEntries(matchNumbers(s, m, 2, t).map(r => [r[0], r[1]]));
  assert.deepEqual([at(120)['Damage dealt'], at(120)['Stocks taken'], at(120)['Best run of hits']], [[10, 0], [0, 0], [0, 0]]);
  assert.deepEqual([at(900)['Damage dealt'], at(900)['Stocks taken'], at(900)['Best run of hits'], at(900)['Average damage when taking a stock']], [[22, 7], [1, 0], [22, 0], [22, 0]]);
});
test('the numbers agree with the engine on a whole match', async () => {
  const e = createEngine(), match = makeMatch({ seed: 8, steps: 4000 }); await e.load(match); const scan = await e.scan(), s = readScan(scan);
  scan.stocks.forEach((l, n) => assert.equal(s.kos.filter(k => k.who === n).length, 4 - l.at(-1)));
  assert.ok(s.hits.length > 5 && s.hits.every(h => h.d === 9), 'every hit of the made-up game does 9');
});
test('inputs: stick, buttons and words', () => {
  const [p] = fromMadeUp([Uint8Array.of(RIGHT, RIGHT | HIT, LEFT | JUMP, 0)]);
  assert.deepEqual([0, 1, 2, 3, 4, 5].map(i => word(p, i)), ['', '→', '→A', '←C', '', ''], 'input i leads to step i + 1');
  assert.deepEqual(padAt(p, 3), { x: -1, y: 0, b: 8 }); assert.deepEqual(padAt(p, 99), { x: 0, y: 0, b: 0 });
});
test('history counts how long each input was held', () => {
  const [p] = fromMadeUp([Uint8Array.from([...Array(12).fill(RIGHT), ...Array(5).fill(HIT), ...Array(3).fill(0), ...Array(8).fill(LEFT)])]);
  assert.deepEqual(history(p, 28), [['←', 8], ['A', 5], ['→', 12]]); assert.deepEqual(history(p, 14), [['A', 2], ['→', 12]]); assert.deepEqual(history(p, 0), []);
});
test('input numbers: a held button is one press', () => {
  const pads = fromMadeUp([Uint8Array.from([...Array(10).fill(HIT), ...Array(10).fill(0), ...Array(10).fill(HIT | RIGHT)]), new Uint8Array(30)]);
  const [a, b] = inputNumbers(pads, [{ t: 12, by: 0, d: 9 }], 30); assert.deepEqual([a.presses, a.held, a.perMinute, a.before], [2, 10, 360, [['A', 100]]]);
  assert.equal(a.map[4 * 9 + 8], 10); assert.deepEqual([b.presses, b.perMinute, b.held], [0, 0, 0]); assert.equal(inputNumbers(pads, [], 0)[0].perMinute, 0);
});
const INFO = createEngine().info(), TOOLS = toolsFor(INFO, NAMES);
test('only tools that the engine has, each with its own key', () => {
  assert.ok(!TOOLS.some(t => t.id === 'shield')); assert.ok(toolsFor({ ...INFO, overlays: ['shield'] }, NAMES).some(t => t.id === 'shield'));
  assert.ok(!toolsFor({ ...INFO, layouts: ['one'], cameras: ['game'] }, NAMES).some(t => t.id === 'pair' || t.id === 'free'));
  const all = toolsFor({ ...INFO, overlays: ['attack', 'body', 'grab', 'shield', 'contact', 'floors', 'ghost'] }, ['a', 'b', 'c', 'd']), keys = all.map(t => t.key), page = ['f', 'm', 'k', 'p', 't', '/', ',', '.', '[', ']', ' '];
  assert.equal(new Set(keys).size, keys.length); assert.ok(!keys.some(k => page.includes(k)), 'no key does two things');
});
test('switching, sets and stored values', () => {
  const t = id => TOOLS.find(x => x.id === id); let S = toggle(OFF, t('attack')); assert.deepEqual(S.on, ['attack']); assert.deepEqual(toggle(S, t('attack')).on, []); assert.deepEqual(OFF.on, []);
  S = toggle(S, t('side')); assert.equal(S.cam, 'side'); assert.equal(toggle(S, t('side')).cam, 'game', 'a second tap goes back');
  assert.deepEqual(clean(SETS.Practice, TOOLS).on, ['attack', 'body', 'pads']); assert.ok(same(SETS.Practice, clean(SETS.Practice, TOOLS), TOOLS));
  for (const junk of [null, 5, {}, { on: 'x' }, { cam: '<b>', scr: 1, cam2: 'free', on: ['nonsense', null, 'body', 'body'] }]) { const c = clean(junk, TOOLS); createEngine().setViews(...toViews(c, TOOLS, {}, 1)); assert.ok(c.on.length < 2); }
});
test('every tool gives views that the engine takes', () => {
  for (const a of TOOLS) for (const b of TOOLS) { const S = toggle(toggle(OFF, a), b); createEngine().setViews(...toViews(S, TOOLS, { yaw: 1, pitch: 0, distance: 90, x: 0, y: 0 }, 0.5)); }
  assert.deepEqual(toViews({ ...OFF, cam: 'follow1' }, TOOLS, {}, 1)[0][0].camera, { kind: 'follow', player: 1 });
});
test('search', () => { assert.deepEqual(search(TOOLS, 'hitbox').map(t => t.id), ['attack']); assert.ok(search(TOOLS, 'camera').length >= 7); assert.deepEqual(search(TOOLS, 'zzz'), []); });
test('bookmarks: safe, in order, no doubles', () => {
  let m = addMark(addMark([], 500), 100); assert.deepEqual(m.map(x => x.t), [100, 500]); assert.equal(addMark(m, 510), m, 'one that near is there already'); assert.equal(nearMark(m, 90).t, 100);
  assert.deepEqual(readMarks([{ t: 9, name: 'b' }, { t: 3, name: 'x'.repeat(99) }, { t: 9 }, { t: -1 }, { t: 1.5 }, { t: 99 }, null, 'x', { t: 4, name: {} }], 50).map(x => [x.t, x.name.length]), [[3, 40], [4, 0], [9, 1]]);
  assert.deepEqual(readMarks({ a: 1 }, 50), []); assert.equal(label({ name: '  ' }), 'Bookmark');
});
test('clock', () => assert.deepEqual([0, 59, 60, 3599, 3600].map(clock), ['0:00', '0:00', '0:01', '0:59', '1:00']));

test('the server gives out the page and nothing else', async () => {
  const s = await serve(), port = +new URL(s.url).port;
  const ask = (path, host = `127.0.0.1:${port}`, method = 'GET') => new Promise((ok, no) => request({ port, host: '127.0.0.1', path, method, headers: { host } }, r => { r.resume(); ok(r.statusCode); }).on('error', no).end());
  try {
    assert.equal(await ask('/page/index.html'), 200); assert.equal(await ask('/engine/made-up.mjs'), 200); assert.equal(await ask('/'), 302);
    for (const p of ['/serve.mjs', '/page/../serve.mjs', '/page/..%2fserve.mjs', '/engine/README.md', '/page/nothing.mjs', '/../../README.md']) assert.equal(await ask(p), 404, p);
    assert.equal(await ask('/page/index.html', 'evil.example'), 403, 'another name for this computer'); assert.equal(await ask('/page/index.html', undefined, 'POST'), 404);
  } finally { s.close(); }
});
test('a replay folder that is deleted meanwhile does not stop the server', async () => {
  const folder = mkdtempSync(join(tmpdir(), 'sloppi-replays-')); writeFileSync(join(folder, 'replay_2020-01-01-000000.slrp'), 'x');
  const s = await serve(0, { replays: folder }), list = async () => (await fetch(new URL('/replays.json', s.url))).json();
  try { assert.equal((await list()).length, 1); rmSync(folder, { recursive: true }); assert.deepEqual(await list(), []); } finally { s.close(); }
});
