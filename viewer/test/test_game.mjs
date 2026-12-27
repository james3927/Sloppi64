// The page and the engine calls with the real game. Needs a Sloppi64 folder that was opened once with the ROM, the output of web/build.py, and a replay of that version in which somebody gets hurt in the first 20 seconds.
// Run it a second time with a replay that goes on after GAME SET, where the match ends before its inputs do:
//   SLOPPI_GAME=… SLOPPI_WASM=… SLOPPI_REPLAY=….slrp node --test viewer/test/test_game.mjs        (about a minute; skipped without them)
import { describe, test } from 'node:test';
import assert from 'node:assert/strict';
import { mkdtempSync, readFileSync, rmSync, utimesSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { browser, CHROME, nap } from './chrome.mjs';
import { serve } from '../serve.mjs';
const { SLOPPI_GAME: game, SLOPPI_WASM: wasm, SLOPPI_REPLAY: replay } = process.env, STEP = '+$("tl").getAttribute("aria-valuenow")';

/** The checks run inside the browser, where there is no node:assert. This has the few parts of it that they use. */
const ASSERT = `const fail = (m, d) => { throw new Error((m ? m + ': ' : '') + d); }, text = x => x instanceof RegExp ? String(x) : JSON.stringify(x), same = (a, b) => Object.is(a, b) || text(a) === text(b);
const a = { ok: (x, m) => x || fail(m, 'not true'), equal: (x, y, m) => Object.is(x, y) || fail(m, text(x) + ' is not ' + text(y)), notEqual: (x, y, m) => !Object.is(x, y) || fail(m, 'both ' + text(x)), deepEqual: (x, y, m) => same(x, y) || fail(m, 'different'),
  throws: (f, m) => { try { f(); } catch { return; } fail(m, 'did not throw'); }, rejects: async (p, f, m) => { try { await p; } catch (x) { return f && !f(x) ? fail(m, 'wrong reason: ' + x) : undefined; } fail(m, 'did not refuse'); } }; export default a;`;

describe('the real game', { concurrency: 3, skip: CHROME && game && wasm && replay ? false : 'set SLOPPI_GAME, SLOPPI_WASM and SLOPPI_REPLAY' }, () => {
  const names = ['starts', 'says', 'refuses', 'every jump', 'never leaves', 'plays in', 'many looks', 'a step', 'a screen', 'reads', 'no camera'];
  for (const [i, group] of [['no camera'], ['every jump', 'plays in', 'refuses'], names.filter(n => !['no camera', 'every jump', 'plays in', 'refuses'].includes(n))].entries()) test(`the calls of the engine, part ${i + 1}`, { timeout: 170000 }, async () => {
    const s = await serve(0, { game, wasm }), b = await browser(800, 600), home = new URL(s.url).origin;
    try {
      await b.call('Page.navigate', { url: home + '/engine/refused.mjs' }); await b.until('document.body');
      const said = await b.run(`const map = document.createElement('script'); map.type = 'importmap'; map.textContent = JSON.stringify({ imports: { 'node:assert/strict': 'data:text/javascript,' + encodeURIComponent(${JSON.stringify(ASSERT)}) } }); document.head.append(map);
        const { engineChecks } = await import('../engine/check.mjs'), { createEngine } = await import('../engine/game.mjs'), { readReplay } = await import('../engine/files.mjs'), { playId } = await (await fetch('/about.json')).json(), bytes = t => Uint8Array.from(atob(t), c => c.charCodeAt(0)), good = bytes('${readFileSync(replay).toString('base64')}');
        const p = document.createElement('div'); document.body.replaceChildren(p); const short = Math.max(0, readReplay(good).steps - 1300), create = () => { p.replaceChildren(); return createEngine({ place: p, build: playId, short }); };
        const other = good.slice(); other[8] ^= 1; const m = { good: { data: good }, refused: [{ data: bytes('aGVsbG8=') }, { data: good.slice(0, 900) }, { data: other }] }, out = [];
        for (const [name, run] of engineChecks(create, m)) if (${JSON.stringify(group)}.some(g => name.startsWith(g))) try { await run(); out.push([name, 'ok']); } catch (e) { out.push([name, String(e.stack).slice(0, 500)]); }
        return out;`);
      assert.ok(said.length >= group.length); assert.deepEqual(said.filter(x => x[1] !== 'ok'), []); assert.deepEqual(b.errors, []);
    } finally { await b.close(); s.close(); }
  });

  test('after the end of the match every jump still arrives', { timeout: 100000 }, async () => {
    const s = await serve(0, { game, wasm }), b = await browser(800, 600), home = new URL(s.url).origin;
    try {
      await b.call('Page.navigate', { url: home + '/engine/refused.mjs' }); await b.until('document.body');
      const [steps, went] = await b.run(`const { createEngine } = await import('../engine/game.mjs'), { playId } = await (await fetch('/about.json')).json(), p = document.createElement('div'); document.body.replaceChildren(p);
        const e = createEngine({ place: p, build: playId }), { steps } = await e.load({ data: Uint8Array.from(atob('${readFileSync(replay).toString('base64')}'), c => c.charCodeAt(0)) }), went = [];
        for (const t of [steps, 900, steps, 299, 601, steps - 1, 1201]) went.push([t, await e.seek(t), e.inside().module._viewer_tick()]); return [steps, went];`);
      assert.ok(steps > 1201); for (const [to, said, is] of went) assert.deepEqual([said, is], [to, to]); assert.deepEqual(b.errors, []);
    } finally { await b.close(); s.close(); }
  });

  test('sounds: none from the way there after a jump, none left over after going back', { timeout: 100000 }, async () => {
    const s = await serve(0, { game, wasm }), b = await browser(800, 600), home = new URL(s.url).origin;
    try {
      await b.call('Page.navigate', { url: home + '/engine/refused.mjs' }); await b.until('document.body');
      const got = await b.run(`const { createEngine } = await import('../engine/game.mjs'), { playId } = await (await fetch('/about.json')).json(), p = document.createElement('div'); document.body.replaceChildren(p);
        const e = createEngine({ place: p, build: playId }), { steps } = await e.load({ data: Uint8Array.from(atob('${readFileSync(replay).toString('base64')}'), c => c.charCodeAt(0)) }), M = e.inside().module, out = { jumped: [], left: [], heard: 0 };
        const play = n => { e.play(); for (let i = 0; i < n; i++) { e.frame(1000 / 60); out.heard = Math.max(out.heard, M._viewer_voices(0)); } e.pause(); };
        for (const t of [900, 1200, Math.min(steps - 60, 1500)]) { await e.seek(0); play(1); const before = M._viewer_voices(0); await e.seek(t); play(1); out.jumped.push(M._viewer_voices(0) - before); }
        await e.seek(600); play(240); for (const back of [-1, -3, -7, -100]) { await e.step(back); play(1); out.left.push(M._viewer_voices(1)); play(30); }
        return out;`);
      assert.ok(got.heard > 3, 'the match has sounds'); for (const n of got.jumped) assert.ok(n <= 3, `${n} sounds start at once after a jump`); assert.deepEqual(got.left, [0, 0, 0, 0]); assert.deepEqual(b.errors, []);
    } finally { await b.close(); s.close(); }
  });

  test('on the page: play again after the end, and what it says when the game is closed', { timeout: 100000 }, async () => {
    const dir = mkdtempSync(join(tmpdir(), 'sloppi-replays-')); writeFileSync(join(dir, 'replay_aa.slrp'), readFileSync(replay));
    let s = await serve(0, { game, wasm, replays: dir }); const b = await browser();
    try {
      await b.go(s.url); await b.until('document.querySelector("#rows button:not(:disabled)")'); await b.click('#rows button'); await b.until('!$("ctl").hidden && +$("tl").getAttribute("aria-valuemax") > 100', 'the match is open', 40000);
      const end = +await b.run('return $("tl").getAttribute("aria-valuemax")'), atEnd = async () => { await b.click('#go'); await b.key('End'); await b.until(`${STEP} === ${end}`, 'the end', 20000); await b.until('$("go").ariaLabel === "Play"', 'it stops at the end'); };
      await atEnd(); await b.click('#go'); await b.until(`${STEP} > 20 && ${STEP} < 400`, 'Play starts again from the beginning', 15000); assert.equal(await b.run('return $("go").ariaLabel'), 'Pause'); await b.click('#go');
      await atEnd(); await b.click('#pm'); const from = +await b.run(`return ${STEP}`); await b.until(`${STEP} < ${end} && ${STEP} > ${from < end ? from : 0} + 20 && $("go").ariaLabel === "Pause"`, 'a moment plays from the end, too', 15000);
      // At once after End, while that jump still runs: the moment counts, not the start of the match.
      await b.key('Home'); await b.until(`${STEP} < 30`, 'the start', 15000); if (await b.run('return $("go").ariaLabel') === 'Pause') await b.click('#go');
      await b.run('for (const k of ["End", "["]) document.body.dispatchEvent(new KeyboardEvent("keydown", { key: k, bubbles: true }));'); await nap(1500); assert.ok(+await b.run(`return ${STEP}`) > from - 30 && from > 200, 'the match began again');
      await b.click('#back'); await b.until('!$("open").hidden'); s.close(); await nap(300); await b.click('#rows button');
      await b.until('!$("refused").hidden && $("refused").innerText.includes("Sloppi64 is closed")', 'it says that the game is closed', 20000);
      assert.deepEqual(b.errors.filter(e => !/ERR_CONNECTION_REFUSED/.test(e)), []);
    } finally { await b.close(); s.close(); rmSync(dir, { recursive: true }); }
  });

  test('a list with nothing to play says why', { timeout: 60000 }, async () => {
    const dir = mkdtempSync(join(tmpdir(), 'sloppi-replays-')), s = await serve(0, { game, wasm, replays: dir }), b = await browser(), said = () => b.run('return document.querySelector("#rows .empty")?.textContent || ""');
    try {
      await b.go(s.url); await b.until('document.querySelector("#rows .empty")'); assert.match(await said(), /^Nothing here yet\. Play a match online/);
      const old = readFileSync(replay); old.writeUInt32LE(0x12345678, 8); if (old.readUInt32LE(4) === 2) old.writeUInt32BE(0x12345678, 21); writeFileSync(join(dir, 'replay_bb.slrp'), old);
      await b.go(s.url); await b.until('document.querySelector("#rows .empty")'); assert.match(await said(), /on this version of Sloppi64 yet/); assert.equal(await b.run('return document.querySelectorAll("#rows button").length'), 1);
      writeFileSync(join(dir, 'replay_aa.slrp'), readFileSync(replay)); await b.go(s.url); await b.until('document.querySelector("#rows button:not(:disabled)")'); await nap(300); assert.equal(await said(), ''); assert.deepEqual(b.errors, []);
    } finally { await b.close(); s.close(); rmSync(dir, { recursive: true }); }
  });

  test('a match that ended before it began is not in the list', { timeout: 60000 }, async () => {
    const dir = mkdtempSync(join(tmpdir(), 'sloppi-replays-')), whole = readFileSync(replay), v2 = whole.readUInt32LE(4) === 2;
    const players = whole[v2 ? 12 : 20], head = v2 ? 13 + 2 + whole.readUInt16LE(13) + 2 + 485 : 21 + 2 * players, none = Buffer.concat([whole.subarray(0, head), Buffer.alloc(4)]);
    const s = await serve(0, { game, wasm, replays: dir }), b = await browser(), rows = () => b.run('return document.querySelectorAll("#rows button").length'), said = () => b.run('return document.querySelector("#rows .empty")?.textContent || ""');
    try {
      writeFileSync(join(dir, 'replay_aa.slrp'), none); writeFileSync(join(dir, 'replay_bb.slrp'), none);
      await b.go(s.url); await b.until('document.querySelector("#rows .empty")'); assert.match(await said(), /^Nothing here yet\. Play a match online/); assert.equal(await rows(), 0);
      writeFileSync(join(dir, 'replay_cc.slrp'), whole); writeFileSync(join(dir, 'replay_dd.slrp'), 'broken');
      await b.go(s.url); await b.until('document.querySelector("#rows button:not(:disabled)") && document.querySelector("#rows em")'); await nap(500); assert.equal(await rows(), 2); assert.equal(await said(), ''); assert.deepEqual(b.errors, []);
    } finally { await b.close(); s.close(); rmSync(dir, { recursive: true }); }
  });

  test('the list shows the replays that the game keeps, and opens only its own version', { timeout: 60000 }, async () => {
    const dir = mkdtempSync(join(tmpdir(), 'sloppi-replays-')), old = readFileSync(replay); old.writeUInt32LE(0x12345678, 8); if (old.readUInt32LE(4) === 2) old.writeUInt32BE(0x12345678, 21);
    const put = (name, data, age) => { writeFileSync(join(dir, name), data); const t = Date.now() / 1000 - age; utimesSync(join(dir, name), t, t); };
    put('replay_aa.slrp', readFileSync(replay), 60); put('replay_bb.slrp', old, 7200); put('replay_cc.slrp', 'broken', 90000); put('other.slrp', readFileSync(replay), 5); for (let i = 0; i < 22; i++) put(`replay_e${i}.slrp`, 'broken', 100000 + i);
    const s = await serve(0, { game, wasm, replays: dir }), b = await browser();
    try {
      await b.go(s.url); await b.until('document.querySelectorAll("#rows em").length === 19', 'twenty rows are read');
      const rows = await b.run('return [...document.querySelectorAll("#rows button")].map(x => [x.disabled, x.querySelector("b")?.textContent, x.querySelector("em")?.textContent, x.textContent])'); assert.equal(rows.length, 21);
      assert.equal(rows[0][0], false); assert.match(rows[0][1], /.+ vs .+|.+, .+/); assert.deepEqual([rows[1][0], rows[1][1], rows[1][2]], [true, rows[0][1], 'Another version']); assert.equal(rows[2][1], 'Can’t be read'); assert.equal(rows[20][3], 'Show more (5)');
      await b.run('document.querySelector("#rows .more").scrollIntoView()'); await b.click('#rows .more'); await b.until('document.querySelectorAll("#rows em").length === 24', 'the rest is read'); assert.equal(await b.run('return document.querySelectorAll("#rows .more").length'), 0);
      await b.run('document.querySelector("#rows button").scrollIntoView({ block: "center" })'); await b.click('#rows button'); await b.until('!$("tl").hidden && +$("tl").getAttribute("aria-valuemax") > 100', 'the match is open', 40000); assert.equal(await b.run('return $("title").textContent'), rows[0][1]);
      await b.click('#back'); await b.until('!$("open").hidden'); assert.equal(await b.run('return document.querySelectorAll("#rows button").length'), 25); assert.deepEqual(b.errors, []);
    } finally { await b.close(); s.close(); rmSync(dir, { recursive: true }); }
  });

  test('the page opens a file, plays it at real speed, and keeps bookmarks for it', { timeout: 100000 }, async () => {
    const s = await serve(0, { game, wasm }), b = await browser();
    const open = async () => { const { root } = await b.call('DOM.getDocument'), { nodeId } = await b.call('DOM.querySelector', { nodeId: root.nodeId, selector: '#file' }); await b.call('DOM.setFileInputFiles', { nodeId, files: [replay] }); await b.until('!$("ctl").hidden && document.querySelector("#tl svg path")', 'the match is open', 30000); };
    try {
      await b.go(s.url); await open(); assert.equal(await b.run('return $("label").offsetParent'), null); await b.click('#more'); assert.match(await b.run('return $("how").innerText'), /^This match: (Calculated again from the recorded buttons\. The file holds nothing to compare it with\.|The file does not hold all rules of the match\. Assumed: .+)$/); await b.click('#dmore .big');
      await b.click('#f5'); await b.until(`${STEP} === 300`); await b.click('[data-a=side]'); await b.click('[data-a=body]'); await b.click('[data-a=corner]'); await b.click('#mark');
      await b.click('#go'); await nap(500); const [n, ms] = await b.run(`const a = ${STEP}, t = performance.now(); await new Promise(r => setTimeout(r, 3000)); return [${STEP} - a, performance.now() - t]`); assert.ok(Math.abs(n / ms * 1000 - 60) < 4, `${n / ms * 1000} steps a second`);
      await b.click('#go'); assert.ok(await b.run(`return !!document.querySelector('.game')`));
      await b.click('#back'); await b.until('!$("open").hidden'); await b.until('!document.querySelector(".game")', 'the game is gone when nobody watches');
      await open(); assert.equal(await b.run('return document.querySelectorAll("#flags button").length'), 1, 'the bookmark is still there'); assert.deepEqual(b.errors, []);
      const home = new URL(s.url).origin; assert.deepEqual(b.asked.filter(u => !u.startsWith(home) && !u.startsWith('data:') && u !== 'about:blank'), [], 'nothing leaves this computer');
    } finally { await b.close(); s.close(); }
  });
});
