// node --test viewer/test/test_page.mjs       (the page in a Chrome without a window; skipped where there is no Chrome)
import { describe, test } from 'node:test';
import assert from 'node:assert/strict';
import { browser, CHROME, nap } from './chrome.mjs';
import { serve } from '../serve.mjs';

const STEP = '+$("tl").getAttribute("aria-valuenow")', READY = '$("tl").getAttribute("aria-valuemax") > 500 && document.querySelector("#tl path[fill]")';
/** One page of its own per test. Afterwards: no error was reported and nothing was asked of another computer. */
const page = (name, run, { width, height, match = 'exact', layout } = {}) => test(name, { timeout: 60000 }, async () => {
  const s = await serve(), b = await browser(width, height);
  try {
    await b.go(s.url + (match ? '#' + match : '')); if (match && match !== 'old') await b.until(READY, 'the match is open');
    if (layout) await b.click(`[data-l=${layout}]`);
    await run(b, s); assert.deepEqual(b.errors, []);
    const home = new URL(s.url).origin; assert.deepEqual(b.asked.filter(u => !u.startsWith(home) && !u.startsWith('data:') && u !== 'about:blank'), []);
  } finally { await b.close(); s.close(); }
});
const step = b => b.run(`return ${STEP}`);
const at = async (b, want) => b.until(`${STEP} === ${want}`, `step ${want}`);
/** Buttons on the main page that are outside the window or lie under something else. */
const covered = (b, not = 'nav') => b.run(`return [...document.querySelectorAll('button, select, input')].filter(e => e.offsetParent && !e.closest('dialog, #pop, #body, #flags, .pins, #drop, ${not}')).filter(e => { const r = e.getBoundingClientRect(), x = r.x + r.width / 2, y = r.y + r.height / 2; return r.right > innerWidth + 1 || r.bottom > innerHeight + 1 || r.left < 0 || r.top < 0 || !e.contains(document.elementFromPoint(x, y)); }).map(e => e.id || e.textContent)`);

describe('the replay page', { concurrency: 4, skip: CHROME ? false : 'no Chrome here' }, () => {
  page('opens at the start, says exact, and plays at real speed', async b => {
    assert.equal(await step(b), 0); assert.equal(await b.run('return $("label").textContent.trim()'), '✓Exact'); await b.click('#more'); assert.equal(await b.run('return $("how").offsetParent'), null); await b.click('#dmore .big');
    await b.click('#go'); await b.until(`${STEP} > 5`);
    const [n, ms] = await b.run(`const a = ${STEP}, t = performance.now(); await new Promise(r => setTimeout(r, 2500)); return [${STEP} - a, performance.now() - t]`), rate = n / ms * 1000;
    assert.ok(Math.abs(rate - 60) < 4, `${rate} steps a second`);
    await b.click('#go'); const here = await step(b); await nap(300); assert.equal(await step(b), here, 'paused');
  });
  page('skips 5 seconds, goes step by step, and stays inside the match', async b => {
    await b.click('#f5'); await at(b, 300); await b.click('#f5'); await b.click('#f5'); await at(b, 900); await b.click('#b5'); await at(b, 600);
    await b.key('ArrowRight'); await at(b, 900); await b.key('ArrowLeft'); await b.key('ArrowLeft'); await at(b, 300);
    await b.click('#sf'); await at(b, 301); await b.click('#sb'); await b.click('#sb'); await at(b, 299);
    await b.key('Home'); await b.click('#b5'); await b.click('#sb'); await at(b, 0);
    await b.key('End'); const end = await b.run('return +$("tl").getAttribute("aria-valuemax")'); await b.click('#f5'); await b.click('#sf'); await at(b, end);
    await b.click('#go'); await b.until(`${STEP} > 0 && ${STEP} < 300`, 'play at the end starts again');
    await b.click('#f5'); await b.until(`${STEP} > 300`); assert.equal(await b.run('return $("go").getAttribute("aria-label")'), 'Pause', 'a skip goes on playing');
  });
  page('bookmarks: set, name, play from, keep, remove', async b => {
    for (const [i, t] of [300, 900].entries()) { await b.run(`$('f5').click(); ${i ? '$("f5").click();' : ''}`); await at(b, t); await b.click('#mark'); }
    assert.equal(await b.run('return document.querySelectorAll("#flags button").length'), 2);
    const [flag, head] = await b.run(`const c = e => { const r = e.getBoundingClientRect(); return r.x + r.width / 2; }; return [c($('flags').lastElementChild), c($('ph').lastElementChild)]`); assert.ok(Math.abs(flag - head) < 1.5, 'the flag stands where it was set');
    await b.click('#mark'); await b.until('$("pop").matches(":popover-open")', 'a second one at the same place opens its menu');
    await b.run(`const i = document.querySelector('#pop input'); i.value = '<img src=x onerror=alert(1)>'; i.dispatchEvent(new Event('input')); $('pop').hidePopover()`);
    await b.click('#list'); assert.match(await b.run('return $("pop").textContent'), /0:05Bookmark.*0:15<img src=x onerror=alert\(1\)>/); assert.equal(await b.run('return document.querySelectorAll("#pop img, #flags img").length'), 0, 'a name is text');
    await b.click('#pop .bm button'); await b.until(`${STEP} >= 300 && ${STEP} < 420`, 'plays from the first'); assert.equal(await b.run('return $("go").getAttribute("aria-label")'), 'Pause'); await b.click('#go');
    await b.click('#flags button:last-child'); await b.click('#pop button:nth-of-type(2)'); await at(b, 900); await nap(200); await at(b, 900);
    await b.call('Page.reload'); await nap(300); await b.until(READY); assert.equal(await b.run('return document.querySelectorAll("#flags button").length'), 2, 'still there after a reload');
    await b.click('#flags button'); await b.click('#pop button:last-child'); assert.equal(await b.run('return document.querySelectorAll("#flags button").length'), 1);
  });
  for (const layout of ['full', 'simple']) page(`${layout}: at 1920 x 1080 everything is on the main page and nothing is covered`, async b => {
    assert.deepEqual(await covered(b), []);
    const seen = await b.run(`return [...document.querySelectorAll('.rack [data-a]')].filter(e => e.offsetParent).map(e => e.dataset.a)`);
    for (const id of ['game', 'follow0', 'follow1', 'stage', 'side', 'top', 'free', 'attack', 'body', 'contact', 'pads', 'history', 'one', 'pair', 'corner']) assert.ok(seen.includes(id), id);
    const [w, h] = await b.run(`return [$('cv').clientWidth, $('cv').clientHeight]`); assert.ok(Math.abs(w / h - 4 / 3) < 0.01); assert.ok(layout === 'simple' ? w === 1440 && h === 1080 : h > 800, `${w} x ${h}`);
    await b.click('[data-a=free]'); await b.click('[data-a=corner]'); assert.deepEqual(await covered(b), [], 'with the free camera and a second picture');
    if (layout === 'simple') { await b.click('#panel'); assert.deepEqual(await covered(b), [], 'with the panel open'); assert.ok(await b.run('return document.querySelectorAll(".mo").length') > 5, 'and it lists the moments'); await b.click('#panel'); }
    await b.size(1366, 768); await nap(200); assert.deepEqual(await covered(b, layout === 'full' ? '.rack' : undefined), [], 'on a small laptop; in Full the tools scroll');
  }, { layout });
  page('opens in Simple, and remembers the switch to Full', async b => {
    const now = () => b.run('return [document.body.className, document.querySelector("#seg [aria-pressed=true]").dataset.l]');
    assert.deepEqual(await now(), ['wide simple', 'simple']); await b.click('[data-l=full]'); assert.deepEqual(await now(), ['wide full', 'full']);
    await b.call('Page.reload'); await nap(300); await b.until(READY); assert.deepEqual(await now(), ['wide full', 'full']); await b.click('[data-l=simple]'); assert.deepEqual(await now(), ['wide simple', 'simple']);
  });
  page('Simple leaves only the picture while the match plays, and comes back on a touch', async b => {
    const shown = () => b.run(`return +getComputedStyle(document.querySelector('.ctl')).opacity`);
    await b.mouse('mouseMoved', 900, 500, false); await nap(3000); assert.equal(await shown(), 1, 'stays while paused');
    await b.key(' '); await b.until('document.body.classList.contains("idle")'); await nap(400); assert.equal(await shown(), 0);
    await b.mouse('mouseMoved', 910, 500, false); await nap(400); assert.equal(await shown(), 1);
    await b.mouse('mouseMoved', 100, 200, false); await nap(3000); assert.equal(await shown(), 1, 'stays while the mouse is on the tools');
  }, { layout: 'simple' });
  page('tools change the picture and never the place in the match', async b => {
    await b.run(`$('f5').click()`); await at(b, 300); const look = () => b.run(`return $('cv').toDataURL().length + ':' + [...$('cv').toDataURL()].reduce((h, c) => Math.imul(h, 31) + c.charCodeAt(0) | 0, 0)`), pictures = new Set([await look()]);
    for (const id of ['body', 'contact', 'follow0', 'follow1', 'stage', 'side', 'top', 'free', 'pair', 'corner']) { await b.click(`[data-a=${id}]`); assert.equal(await b.run(`return document.querySelector('.rack [data-a=${id}]').getAttribute('aria-pressed')`), 'true'); pictures.add(await look()); }
    assert.equal(pictures.size, 11, 'each one shows'); assert.equal(await step(b), 300);
    await b.click('[data-a=one]'); const before = await look(); await b.mouse('mouseMoved', 900, 400, false); await b.mouse('mousePressed', 900, 400); await b.mouse('mouseMoved', 1000, 450); await b.mouse('mouseReleased', 1000, 450, false);
    assert.notEqual(await look(), before, 'dragging turns the free camera'); assert.equal(await b.run('return $("go").getAttribute("aria-label")'), 'Play', 'and does not start the match');
    await b.click('[data-s=Watch]'); assert.ok(pictures.has(await look()), 'one tap back to normal');
    await b.click('[data-a=pads]'); assert.ok(await b.run(`return document.querySelector('.hud .pad').getBoundingClientRect().width > 50`));
  }, { layout: 'full' });
  page('dragging on the timeline, and hiding what is still to come', async b => {
    const [x, y, w] = await b.run('const r = $("tl").getBoundingClientRect(); return [r.x, r.y + r.height / 2, r.width]'), end = await b.run('return +$("tl").getAttribute("aria-valuemax")');
    await b.mouse('mousePressed', x + w * 0.2, y); for (let i = 3; i <= 14; i++) await b.mouse('mouseMoved', x + w * i / 20, y); await b.mouse('mouseReleased', x + w * 0.7, y, false);
    await b.until(`Math.abs(${STEP} - ${end * 0.7}) < 4`); await b.click('#mark'); const all = await b.run('return document.querySelectorAll(".mo").length'); assert.ok(all > 5);
    await b.run(`$('hide').click()`); await b.key('Home'); await at(b, 0); await b.until('!document.querySelector(".mo")', 'no moment is given away');
    assert.deepEqual(await b.run('return [document.querySelectorAll("#flags button").length, $("now").textContent, document.querySelectorAll("#tl svg > g[opacity]").length]'), [0, '0:00 / –:––', 0]);
    await b.key('End'); await b.until(`document.querySelectorAll('.mo').length === ${all}`);
  }, { layout: 'full' });
  page('says why a match can’t be played', async b => {
    await b.until('!$("refused").hidden'); assert.equal(await b.run('return $("why").textContent'), 'This replay needs another game version.'); assert.equal(await b.run('return $("ctl").offsetParent'), null);
    await b.click('#other'); await b.until('!$("open").hidden'); await b.click('[data-o=open]'); await b.until(READY); assert.equal(await b.run('return $("refused").hidden'), true);
    assert.equal(await b.run('return $("label").offsetParent'), null); await b.click('#more'); assert.equal(await b.run('return $("how").innerText'), 'This match: This file has no checkpoints to compare with.');
  }, { match: 'old' });
  page('a live match grows, and there is a way back to live', async b => {
    const end = () => b.run('return +$("tl").getAttribute("aria-valuemax")'), first = await end(); await nap(1500); assert.ok(await end() > first); assert.ok(await end() - await step(b) < 200, 'close behind the players');
    assert.equal(await b.run('return $("golive").hidden'), true); await b.click('#b5'); await b.click('#b5'); await b.until('!$("golive").hidden'); await b.click('#golive'); await b.until(`$("tl").getAttribute("aria-valuemax") - ${STEP} < 120 && $("golive").hidden`);
    assert.equal(await b.run('return $("label").innerText.trim().replace(/\\s+/g, " ")'), '● Live'); await b.until('$("label").hidden', 'over', 40000); await b.click('#more'); assert.match(await b.run('return $("how").innerText'), /You watched this match live/);
  }, { match: 'live' });
  page('on a phone: no sideways scrolling, the controls in reach, tools and numbers work', async b => {
    assert.equal(await b.run('return document.documentElement.scrollWidth'), 390); assert.deepEqual(await covered(b), []);
    const small = await b.run(`return [...document.querySelectorAll('button, select')].filter(e => e.offsetParent && !e.closest('#flags')).filter(e => { const r = e.getBoundingClientRect(); return r.height < 40 || r.width < 40; }).map(e => e.id || e.textContent)`); assert.deepEqual(small, []);
    await b.click('#t1'); assert.match(await b.run('return $("body").textContent'), /Stocks taken/); await b.click('[data-u=inputs]'); assert.match(await b.run('return $("body").textContent'), /Inputs a minute/);
    await b.click('#t2'); await b.run(`$('q').value = 'hitbox'; $('q').dispatchEvent(new Event('input', { bubbles: true }))`); await b.click('#tb [data-a]'); assert.equal(await b.run(`return document.querySelector('.pins [data-a=attack]').getAttribute('aria-pressed')`), 'true');
  }, { width: 390, height: 844 });
});
