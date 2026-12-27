// The test every engine behind the replay page must pass, whatever game it plays. It uses only the calls in README.md.
import assert from 'node:assert/strict';

/**
 * @param {() => object} create makes a fresh engine
 * @param {object} m sample matches: `good` (with checkpoints, at least 1,000 steps, somebody gets hurt), `plain` (the same without
 *   checkpoints), `wrong` (one false checkpoint), `refused` (a list of matches that can't be played), `live` (the first part of `good`,
 *   marked live) and `rest` (the inputs that complete it). An engine that can't compare or play live leaves out `plain` or `live`; those tests are then not in the list
 * @returns {[string, () => Promise<void>][]} name and test
 */
export function engineChecks(create, m) {
  const loaded = async match => { const e = create(); return [e, await e.load(match)]; };
  const REFRESH = 1000 / 60;
  const events = e => { const seen = []; for (const n of ['ready', 'step', 'waiting', 'ended', 'failed']) e.on(n, v => seen.push([n, v])); return seen; };
  const count = (seen, name) => seen.filter(s => s[0] === name).length;
  const everyView = info => [
    ...info.cameras.map(kind => [{ camera: { kind, player: 1 }, overlays: [], strength: 1 }]),
    ...info.cameras.map(kind => [{ camera: { kind, player: 0, yaw: 0.7, pitch: 0.4, distance: 90 }, overlays: info.overlays, strength: 0.5 }]),
    ...(info.views > 1 ? [[{ camera: { kind: 'game' }, overlays: [] }, { camera: { kind: info.cameras.at(-1), x: 12, y: 30 }, overlays: info.overlays }]] : [])]
    // Every set of pictures in every layout that fits their number.
    .flatMap(list => info.layouts.filter(l => (l === 'one') === (list.length === 1)).map(l => [list, l]));

  const all = [
    ['says what it can do', async () => {
      const i = create().info();
      assert.ok(i.name && i.build); assert.equal(i.stepsPerSecond, 60); assert.ok(i.cameras.includes('game')); assert.ok(Array.isArray(i.overlays)); assert.ok(i.views >= 1); assert.ok(i.layouts.includes('one')); assert.equal(i.layouts.length > 1, i.views > 1);
    }],
    ['starts at step 0 and tells the length', async () => {
      const e = create(), seen = events(e), r = await e.load(m.good);
      assert.ok(r.steps >= 1000); assert.equal(r.players.length, 2); assert.equal(count(seen, 'ready'), 1); assert.equal(await e.seek(0), 0);
    }],
    ['says exact only with proof', async () => {
      if (!m.plain) { const [, r] = await loaded(m.good); assert.equal(r.label, 'uncompared'); assert.ok(r.why); return; }
      assert.equal((await loaded(m.good))[1].label, 'exact');
      for (const [match, label] of [[m.plain, 'uncompared'], [m.wrong, 'unproven']]) { const [, r] = await loaded(match); assert.equal(r.label, label); assert.ok(r.why); }
    }],
    ['refuses with a plain reason and keeps the open match', async () => {
      const [e] = await loaded(m.good); await e.seek(400); const f = e.fingerprint();
      for (const bad of m.refused) await assert.rejects(e.load(bad), x => /^[A-Z].{10,}\.$/.test(x.message) && x.constructor.name === 'Refused');
      assert.equal(e.fingerprint(), f);
    }],
    ['every jump lands on the same state as playing', async () => {
      const [e, { steps }] = await loaded(m.good), want = [e.fingerprint()];
      for (let i = 1; i <= steps; i++) { assert.equal(await e.step(1), i); want.push(e.fingerprint()); }
      assert.ok(new Set(want).size > steps / 2, 'the state must change during a match');
      for (const to of [steps, 1, 299, 300, 301, 0, 777, 776, steps - 1, 600, 599, 900]) { assert.equal(await e.seek(to), to); assert.equal(e.fingerprint(), want[to], `after a jump to ${to}`); }
      assert.equal(await e.step(-1), 899); assert.equal(e.fingerprint(), want[899], 'one step back');
      const [fresh] = await loaded(m.good); await fresh.seek(950); assert.equal(fresh.fingerprint(), want[950], 'a jump right after opening');
    }],
    ['never leaves the match', async () => {
      const [e, { steps }] = await loaded(m.good);
      assert.equal(await e.seek(-5), 0); assert.equal(await e.step(-1), 0); assert.equal(await e.seek(steps + 99), steps); assert.equal(await e.step(1), steps);
    }],
    ['plays in real time, at every speed, and stops at the end once', async () => {
      const [e, { steps }] = await loaded(m.good), seen = events(e);
      assert.equal(e.frame(REFRESH), 0, 'nothing moves before play');
      e.play(); for (let i = 0; i < 60; i++) e.frame(REFRESH);
      assert.ok(Math.abs(e.frame(0) - 60) <= 1, 'one second');
      e.setSpeed(2); const a = e.frame(0); for (let i = 0; i < 60; i++) e.frame(REFRESH);
      assert.ok(Math.abs(e.frame(0) - a - 120) <= 1, 'double speed');
      e.setSpeed(0.25); const b = e.frame(0); for (let i = 0; i < 60; i++) e.frame(REFRESH);
      assert.ok(Math.abs(e.frame(0) - b - 15) <= 1, 'quarter speed');
      e.pause(); const c = e.frame(0); e.frame(500); assert.equal(e.frame(0), c, 'paused');
      const state = e.fingerprint(); await e.seek(0); await e.seek(c); assert.equal(e.fingerprint(), state, 'playing and jumping agree');
      await e.seek(steps - 3); e.setSpeed(1); e.play(); for (let i = 0; i < 20; i++) e.frame(REFRESH);
      assert.equal(e.frame(0), steps); assert.equal(count(seen, 'ended'), 1);
      // Play once more, as the page does it: the way back to the start and "play" come right after each other.
      const back = e.seek(0); e.play(); await back; for (let i = 0; i < 30; i++) e.frame(REFRESH);
      assert.ok(Math.abs(e.frame(0) - 30) <= 1, 'plays again after the end'); assert.equal(count(seen, 'ended'), 1, 'and has not ended again');
    }],
    ['many looks at a match that stands still are drawn once', async () => {
      const [e] = await loaded(m.good); await e.seek(550); const f = e.fingerprint(), began = performance.now();
      for (let i = 0; i < 40; i++) { e.setViews([{ camera: { kind: 'free', yaw: i / 40, pitch: 0.3, distance: 150, x: 0, y: 10 }, overlays: [] }]); await new Promise(r => (globalThis.requestAnimationFrame || setTimeout)(r)); }
      assert.equal(await e.step(1), 551); assert.ok(performance.now() - began < 4000, 'the views queue up'); await e.step(-1); assert.equal(e.fingerprint(), f);
    }],
    ['a step pauses', async () => {
      const [e] = await loaded(m.good); e.play(); e.frame(REFRESH); const at = await e.step(1); e.frame(200); assert.equal(e.frame(0), at);
    }],
    ['a screen that was hidden for a minute does not race ahead', async () => {
      const [e] = await loaded(m.good); e.play(); assert.ok(e.frame(60000) <= 60);
    }],
    ['reads the whole match without moving', async () => {
      const [e, { steps }] = await loaded(m.good); await e.seek(500); const f = e.fingerprint(), r = await e.scan();
      assert.equal(e.frame(0), 500); assert.equal(e.fingerprint(), f);
      for (const k of ['damage', 'stocks']) { assert.equal(r[k].length, 2); r[k].forEach(l => assert.equal(l.length, steps + 1)); }
      assert.ok(Math.max(...r.damage[0], ...r.damage[1]) > 0); r.stocks.forEach(l => l.forEach((v, i) => assert.ok(!i || v <= l[i - 1])));
    }],
    ['no camera, overlay or second picture changes the match', async () => {
      const [e, { steps }] = await loaded(m.good); await e.seek(steps); const want = e.fingerprint();
      const all = everyView(e.info()), [v] = await loaded(m.good);
      v.play(); let i = 0; do { v.setViews(...all[i++ % all.length]); } while (v.frame(REFRESH) < steps);
      assert.equal(v.fingerprint(), want, 'changing the view all the time');
      for (const views of all) { const [x] = await loaded(m.good); x.setViews(...views); x.setSpeed(8); x.play(); while (x.frame(REFRESH) < steps); assert.equal(x.fingerprint(), want, JSON.stringify(views)); }
    }],
    ['says no to cameras and overlays it does not have', async () => {
      const [e] = await loaded(m.good), n = e.info().views;
      assert.throws(() => e.setViews([{ camera: { kind: 'nonsense' }, overlays: [] }])); assert.throws(() => e.setViews([{ camera: { kind: 'game' }, overlays: ['nonsense'] }]));
      assert.throws(() => e.setViews([{ camera: { kind: 'game' }, overlays: [] }], 'nonsense'));
      assert.throws(() => e.setViews([])); assert.throws(() => e.setViews(Array(n + 1).fill({ camera: { kind: 'game' }, overlays: [] })));
    }],
    ['a live match waits, goes on and ends like the same match from a file', async () => {
      const [f, { steps }] = await loaded(m.good); await f.seek(steps);
      const [e, r] = await loaded(m.live), seen = events(e); assert.equal(r.live, true); assert.notEqual(r.label, 'exact');
      e.setSpeed(8); e.play(); for (let i = 0; i < 400; i++) e.frame(REFRESH);
      assert.equal(e.frame(0), r.steps); assert.equal(count(seen, 'waiting'), 1, 'says once that it waits'); assert.equal(count(seen, 'ended'), 0);
      e.append(m.rest); for (let i = 0; i < 3; i++) e.frame(REFRESH); assert.ok(e.frame(0) > r.steps, 'goes on by itself');
      e.end(); while (e.frame(REFRESH) < steps); e.frame(REFRESH);
      assert.equal(count(seen, 'ended'), 1); assert.equal(e.fingerprint(), f.fingerprint());
      const [g] = await loaded(m.good); assert.throws(() => g.append(m.rest));
    }],
  ];
  return all.filter(([name]) => m.live || !name.startsWith('a live match'));
}
