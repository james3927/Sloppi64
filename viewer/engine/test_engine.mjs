// node --test viewer/engine/test_engine.mjs
import test from 'node:test';
import assert from 'node:assert/strict';
import { readFile } from 'node:fs/promises';
import { engineChecks } from './check.mjs';
import * as madeUp from './made-up.mjs';

function samples({ makeMatch }) {
  const good = makeMatch({ seed: 7, steps: 1400 }), cut = (a, b) => good.inputs.map(p => p.slice(a, b));
  const wrong = structuredClone(good); wrong.checkpoints[2][1] ^= 1;
  return {
    good, wrong, plain: { ...good, checkpoints: [] },
    live: { ...good, live: true, inputs: cut(0, 900), checkpoints: [] }, rest: cut(900),
    refused: [{ ...good, build: 'other' }, { ...good, format: 'zip' }, { ...good, inputs: [good.inputs[0]] }, { ...good, inputs: [good.inputs[0], good.inputs[1].slice(1)] }, null],
  };
}
for (const [name, run] of engineChecks(() => madeUp.createEngine(), samples(madeUp))) test(`made-up engine ${name}`, run);

// The test must notice a fault. Each line breaks one thing in a copy of the made-up engine.
const source = await readFile(new URL('./made-up.mjs', import.meta.url), 'utf8');
async function failures(code) {
  const copy = await import('data:text/javascript,' + encodeURIComponent(code.replace('./refused.mjs', new URL('./refused.mjs', import.meta.url)))), failed = [];
  for (const [check, run] of engineChecks(() => copy.createEngine(), samples(copy))) await run().catch(() => failed.push(check));
  return failed;
}
const FAULTS = [
  ['a view moves the game\'s own camera', "views = list.map(", "if (state) state.cam += 5; views = list.map("],
  ['only the second picture touches the game', "views = list.map(", "if (state && list.length > 1) state.seen++; views = list.map("],
  ['only the corner picture touches the game', "corner = layout === 'corner';", "corner = layout === 'corner'; if (state && corner) state.seen++;"],
  ['jumping back forgets to restore the state', 'state = structuredClone(saved.get(near));', ''],
  ['saved states are shared, not copied', 'state = structuredClone(saved.get(near))', 'state = saved.get(near)'],
  ['always says exact', "return ['unproven', `The replay", "return ['exact', `The replay"],
  ['says exact without checkpoints', "return ['uncompared', 'This file has no", "return ['exact', 'This file has no"],
  ['plays a match from another version', 'if (next.build !== BUILD)', 'if (false)'],
  ['ignores the speed', '* speed * 60', '* 60'],
  ['races after a hidden tab', 'Math.min(ms, 250)', 'ms'],
  ['a step goes on playing', 'this.pause(); return go(at', 'return go(at'],
  ['reading the match moves it', 'const s = start(), out', 'at = 0; const s = start(), out'],
  ['a live match ends when it runs out of inputs', 'if (live) { if (!waiting)', 'if (false) { if (!waiting)'],
  ['says it is waiting again and again', 'waiting = true; tell', "tell"],
  ['leaves the match at the end', 'Math.min(length, to)', 'to'],
];
for (const [name, a, b] of FAULTS) test(`the test notices: ${name}`, { timeout: 20000 }, async t => {
  assert.equal(source.split(a).length, 2, 'the line to break must exist once');
  const failed = await failures(source.replace(a, () => b));
  assert.ok(failed.length, 'no check failed');
  t.diagnostic(failed.join('; '));
});
test('an unchanged copy passes, so the faults are what fails', async () => assert.deepEqual(await failures(source), []));

test('the made-up engine draws both fighters in every view', async () => {
  let boxes = [];
  const pen = new Proxy({}, { get: (_, name) => (...args) => { if (name === 'fillRect') boxes.push(args); }, set: () => true });
  const e = madeUp.createEngine({ canvas: { width: 640, height: 480, getContext: () => pen } });
  await e.load(samples(madeUp).good); await e.seek(300);
  for (const kind of e.info().cameras) {
    for (const layout of ['pair', 'corner']) {
      boxes = []; e.setViews([{ camera: { kind }, overlays: e.info().overlays }, { camera: { kind: 'game' } }], layout);
      assert.equal(boxes.length, 8, `${kind}: background, floor and two fighters, twice`); assert.ok(boxes.flat().every(Number.isFinite), kind);
      assert.ok(boxes[4][0] > 0 && boxes[4][2] < 640, `${layout}: the second picture has its own place`);
    }
  }
});
