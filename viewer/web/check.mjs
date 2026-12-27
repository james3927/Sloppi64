// Does the browser engine calculate every match exactly like the desktop game?
//   node viewer/web/check.mjs TRACES --game FOLDER --wasm FOLDER [--jobs 4] [--jumps]
// TRACES holds pairs: NAME.ssb64r, a recording, and NAME.txt, what the desktop game calculated: one line per step, "step full joints camera effects"
// (columns of SSB64_SYNC_TRACE, played with SSB64_RB_FORCE=0). Every step has to be equal. --jumps also goes back and forward in each match with other
// cameras and boxes, and compares again. Give an engine the id of a release (build.py --play-id) only when this finds nothing.
import { readFileSync, readdirSync } from 'node:fs';
import { join } from 'node:path';
import { parseArgs } from 'node:util';
import { browser, nap } from '../test/chrome.mjs';
import { serve } from '../serve.mjs';
const { values: o, positionals: [folder] } = parseArgs({ options: { game: { type: 'string' }, wasm: { type: 'string' }, jobs: { type: 'string', default: '4' }, jumps: { type: 'boolean' }, only: { type: 'string' } }, allowPositionals: true });
const names = readdirSync(folder).filter(f => f.endsWith('.ssb64r')).map(f => f.slice(0, -7)).filter(n => !o.only || o.only.split(',').includes(n)), s = await serve(0, o), home = new URL(s.url).origin;
const { playId } = await (await fetch(home + '/about.json')).json();
const inPage = async (file, trace, jumps, build) => {
  const { createEngine } = await import('../engine/game.mjs'), { readReplay } = await import('../engine/files.mjs'), data = Uint8Array.from(atob(file), c => c.charCodeAt(0)), want = new Map(trace.trim().split('\n').map(l => { const [t, ...v] = l.split(' '); return [+t + 1, v.join(' ')]; }));
  document.body.innerHTML = '<div id="p" style="position:fixed;inset:0"></div><style>.game{width:100%;height:100%;border:0}</style>'; let steps = 0, first = null, again = 0;
  const hex = x => (x >>> 0).toString(16).padStart(8, '0');
  const e = createEngine({ place: document.getElementById('p'), short: 1, build, env: { SSB64_RIG_EXIT: '1' }, watch(t, M) {
    if (first || !want.has(t)) return; M._viewer_column(0); const got = [0, 9, 10, 13].map(c => hex(M._viewer_column(c))).join(' '), as = want.get(t).toLowerCase();
    steps++; if (got !== as) first = [t, got, as]; } });
  try {
    const r = await e.load({ data }), once = steps;
    if (jumps && !first) {
      const box = ['attack', 'body', 'grab', 'contact'], views = [[[{ camera: { kind: 'side' }, overlays: box }]], [[{ camera: { kind: 'game' }, overlays: [] }, { camera: { kind: 'follow', player: 1 }, overlays: box }], 'pair'], [[{ camera: { kind: 'free', yaw: 1, pitch: 0.5, distance: 200, x: 0, y: 20 }, overlays: ['body'] }]], [[{ camera: { kind: 'stage' }, overlays: box }, { camera: { kind: 'top' }, overlays: [] }], 'corner']];
      for (const [i, part] of [0.9, 0.05, 0.6, 0.3, 1, 0.45].entries()) { e.setViews(...views[i % 4]); const to = Math.round(r.steps * part); await e.seek(to); const is = e.inside().module._viewer_tick(); if (to > 1 && is !== to) first ??= [to, 'the jump ended at step ' + is]; if (i < 4) { e.setSpeed(2); e.play(); for (let k = 0; k < 90; k++) e.frame(1000 / 60); e.pause(); } }
      again = steps - once;
    }
    return { steps: once, again, first, online: readReplay(data).build !== null, peak: e.inside().module._gmViewGetBufferPeak(), rest: want.size - once };
  } catch (x) { return { steps, again, first: first || ['failed', String((x.cause || x).stack).slice(0, 900)] }; }
};
let bad = 0, online = 0, peak = 0, all = 0, twice = 0, next = 0; const began = Date.now();
await Promise.all(Array.from({ length: Math.min(+o.jobs, names.length) }, async () => {
  let b = await browser(960, 720);
  try {
    while (next < names.length) {
      const name = names[next++], file = readFileSync(join(folder, name + '.ssb64r')).toString('base64'), trace = readFileSync(join(folder, name + '.txt'), 'utf8');
      await b.call('Page.navigate', { url: `${home}/engine/refused.mjs?${name}` }); await b.until(`document.body && location.search === '?${name}'`);
      const r = await Promise.race([b.run(`return (${inPage})(${JSON.stringify(file)}, ${JSON.stringify(trace)}, ${!!o.jumps}, ${JSON.stringify(playId || '')})`), nap(60000).then(() => ({ steps: 0, again: 0, first: ['no answer after a minute'] }))]);
      if (r.first?.length === 1) { await b.close(); b = await browser(960, 720); }
      all += r.steps; twice += r.again; online += !!r.online; peak = Math.max(peak, r.peak || 0);
      // `rest`: steps of the desktop game that this engine never reached. The last one or two have no picture any more. `peak`: how full the drawing buffers were, in percent.
      const why = r.first ? `then ${r.first.join(' | ')}` : r.steps < 60 ? 'and no more' : r.rest > 2 ? `but ${r.rest} more were never reached` : r.peak >= 100 ? `but a drawing buffer was full (${r.peak}%)` : '';
      if (why) { bad++; console.log(`${name}: ${r.steps} steps equal, ${why}`); }
    }
  } finally { await b.close(); }
}));
s.close(); console.log(`${names.length} recordings (${online} online matches), drawing buffers up to ${peak}% full, ${all} steps${o.jumps ? `, and ${twice} again after jumps with other views` : ''}: ${bad} differ. ${Math.round((Date.now() - began) / 1000)} s`); process.exitCode = bad ? 1 : 0;
