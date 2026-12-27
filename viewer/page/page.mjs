// The replay page: puts the engine's picture, the timeline, the tools and the numbers together. It knows no game.
// Layouts: `full` and `simple` for big windows (drawn for 1920 x 1080), `small` for everything else.
import { createEngine as makeBelieve } from '../engine/made-up.mjs';
import { createEngine as theGame, plays } from '../engine/game.mjs';
import { STAGES, fighterNames, readReplay } from '../engine/files.mjs';
import { Refused, Empty } from '../engine/refused.mjs';
import { LEAD, STEPS, clock, readScan, findMoments, about, matchNumbers } from './match.mjs';
import { BUTTONS, fromMadeUp, padAt, history, inputNumbers } from './inputs.mjs';
import { GROUPS, OFF, SETS, toolsFor, lit, toggle, clean, same, search, toViews } from './tools.mjs';
import { readMarks, nearMark, addMark, label as markName } from './marks.mjs';
import { SAMPLES, feed } from './samples.mjs';

const $ = id => document.getElementById(id), SKIP = 5 * STEPS;
const esc = s => String(s).replace(/[&<>"']/g, c => `&#${c.charCodeAt(0)};`);
const keep = {
  get(k, or) { try { return JSON.parse(localStorage.getItem('sloppi-viewer.' + k)) ?? or; } catch { return or; } },
  put(k, v) { try { localStorage.setItem('sloppi-viewer.' + k, JSON.stringify(v)); } catch { /* private window: works, only not kept */ } },
};
const el = (tag, text, cls, onclick) => { const e = document.createElement(tag); e.textContent = text; if (cls) e.className = cls; if (onclick) e.onclick = onclick; return e; };
const drawing = d => `<svg class="ic" viewBox="0 0 24 24"><path fill-rule="evenodd" d="${d}"/></svg>`;
const ICON = {
  cam: 'M4 6h10a2 2 0 0 1 2 2v2l5-3v10l-5-3v2a2 2 0 0 1-2 2H4a2 2 0 0 1-2-2V8a2 2 0 0 1 2-2z', box: 'M3 3h12v12H3zM5.500 5.500v7h7v-7zM17 9h4v12H9v-4h2.500v1.500h7v-7H17z',
  inp: 'M7 7h10a5 5 0 0 1 0 10c-2 0-2.500-2-5-2s-3 2-5 2A5 5 0 0 1 7 7zM7 9.500v1.500H5.500v2H7v1.500h2V13h1.500v-2H9V9.500zM16 10.500a1.500 1.500 0 1 0 0 3 1.500 1.500 0 0 0 0-3z', scr: 'M2 5h9v14H2zM13 5h9v14h-9zM15 7v10h5V7z',
  back: 'M15 4l2 2-6 6 6 6-2 2-8-8z', play: 'M7 4l13 8-13 8z', pause: 'M6 5h4v14H6zM14 5h4v14h-4z',
};
const LABELS = { exact: ['✓', 'Exact', 'This is the match as it was played'], unproven: ['?', 'Not proven exact', 'Probably right, but not proven'], live: ['●', 'Live', 'You are watching this match live'], refused: ['✕', 'Can’t be played', 'Not played'] };

/* ---- the open match ---- */
// Real replays go to the game, the samples to the made-up engine. What the server has is in about.json: the player's own game files stay with it.
const HAS = await fetch('../about.json').then(r => r.json()).catch(() => ({ game: false })), engines = {};
let engine, INFO;
function take(kind) {
  if (!engines[kind]) { engines[kind] = kind === 'game' ? theGame({ place: $('scr'), build: HAS.playId || '' }) : makeBelieve({ canvas: $('cv') }); engines[kind].mute?.(!keep.get('sound', true)); engines[kind].on('ended', () => { if (engine === engines[kind]) run(false); }); }
  engine = engines[kind]; INFO = engine.info(); $('scr').classList.toggle('real', kind === 'game');
}
take('made-up');
$('about').textContent = HAS.game ? '' : 'These matches are made up. This page has no game with it, so it can’t play real replay files.';
let open = null;                       // {id, title, sub, label, why, live, players, pads, scan, moments, marks, stop}
let at = 0, end = 0, on = false, speed = 1, dragging = false, busy = false, want = null;
let tools = toolsFor(INFO, ['Player 1', 'Player 2']), S = { ...OFF, on: [] }, strength = 0.8, hide = false;
let layout = 'small', chosen = keep.get('layout', 'simple') === 'full' ? 'full' : 'simple';
let tab = 0, filter = 'all', part = 'match', group = null, note = '', shownList = '';
const free = { yaw: 0.6, pitch: 0.35, distance: 190, x: 0, y: 14 };
let dragMode = 'turn';
const tool = id => tools.find(t => t.id === id);
const seen = () => hide ? at : end;
const known = () => open?.scan ? open.scan.damage[0].length - 1 : -1;
const value = (kind, n, t) => open?.scan ? open.scan[kind][n][Math.min(t, known())] : undefined;

async function openMatch(sample) {
  leave();
  const mine = open = { id: sample.id, title: sample.title, sub: sample.note, players: [], pads: [], hits: [], kos: [], moments: [], marks: [] };
  $('open').hidden = true; $('play').hidden = false; $('back').hidden = false; at = end = 0; shownList = ''; take(sample.kind || 'made-up');
  $('refused').hidden = true; $('side').hidden = $('ctl').hidden = $('pins').hidden = $('cam').hidden = $('label').hidden = true; $('title').textContent = sample.title; $('sub').textContent = '';
  const progress = part => { if (open === mine) $('opening').textContent = part ? `Reading the match… ${Math.round(part * 100)}%` : 'Opening the match…'; }; progress(0); $('opening').hidden = false;
  let match, r;
  try { match = { ...await sample.open(), progress }; r = await engine.load(match); } catch (e) { if (open === mine) refuse(e instanceof Refused ? e.message : 'Something went wrong while opening this file.'); if (!(e instanceof Refused)) console.error(e); return; }
  if (open !== mine) return;
  $('opening').hidden = true; if (match.id) mine.id = match.id;
  Object.assign(mine, { players: r.players, live: r.live, label: r.live ? 'live' : r.label, why: r.why, pads: r.pads || fromMadeUp(match.inputs) });
  end = r.steps; mine.marks = readMarks(keep.get('marks.' + mine.id, []), end);
  tools = toolsFor(INFO, r.players); S = clean(S, tools);
  $('refused').hidden = true; $('play').classList.remove('no'); $('side').hidden = $('ctl').hidden = $('pins').hidden = false;
  $('title').textContent = r.players.join(' vs '); $('sub').textContent = mine.sub; showLabel();
  $('who').innerHTML = r.players.map((p, n) => `<div style="color:var(--p${n})"><span>${esc(p)}</span><b></b><span class="pips"></span></div>`).join('');
  buildPads(); setSpeed(1); changed(); timeline();
  if (mine.live) { mine.stop = feed(match, engine, (more, over) => grow(mine, more, over)); await go(end); run(true); }
  else show(true);
  await readMatch(mine);
}
function leave() { open?.stop?.(); run(false); want = null; open = null; engine.close?.(); }
function refuse(why) {
  $('opening').hidden = true; open.label = 'refused'; open.why = why; showLabel(); $('title').textContent = open.title; $('sub').textContent = open.sub; $('why').textContent = why;
  $('refused').hidden = false; $('play').classList.add('no'); $('side').hidden = $('ctl').hidden = $('pins').hidden = $('cam').hidden = true;
}
/** Nothing to compare with is no reason to worry anybody: the header then says nothing, and the settings explain it. */
function showLabel() { $('label').hidden = open.label === 'uncompared'; if ($('label').hidden) return; const [sign, text] = LABELS[open.label]; $('label').className = { exact: 'ok', unproven: 'open', live: 'live', refused: 'no' }[open.label]; $('label').firstElementChild.textContent = sign; $('label').lastElementChild.textContent = text; }
/** Damage and stocks of the whole match. The match can already be watched while this runs. */
async function readMatch(mine) {
  $('wait').hidden = !!mine.scan;
  const scan = await engine.scan(); if (open !== mine) return;
  mine.scan = scan; Object.assign(mine, readScan(scan)); mine.moments = findMoments(mine);
  $('wait').hidden = true; timeline(); show(true);
}
function grow(mine, more, over) {
  if (open !== mine) return;
  fromMadeUp(more).forEach((p, n) => { for (const k of ['x', 'y', 'b']) { const old = mine.pads[n][k], all = new old.constructor(old.length + p[k].length); all.set(old); all.set(p[k], old.length); mine.pads[n][k] = all; } });
  end = mine.pads[0].b.length;
  if (over) { mine.live = false; mine.label = 'uncompared'; mine.why = 'You watched this match live. There is nothing to compare it with.'; showLabel(); }
  if (over || !mine.reading) { mine.reading = true; readMatch(mine).finally(() => setTimeout(() => { mine.reading = false; }, over ? 0 : 1500)); }
}

/* ---- playing ---- */
/** Goes to a step. While the engine is still on its way only the newest wish counts, so dragging stays quick. */
async function go(t) {
  if (!open) return;
  want = Math.max(0, Math.min(end, Math.round(t))); if (busy) return;
  busy = true; const mine = open;
  try { while (want !== null && open === mine) { const w = want; want = null; at = w; const r = await engine.seek(w); if (open === mine && want === null) at = r; } } catch (e) { fail(e); } finally { busy = false; }
  if (open === mine) { if (on) engine.play(); show(); }
}
function run(v) {
  if (v && !open?.live && (want ?? at) >= end) { on = true; go(0); } // `want`: on the way to a moment, with an earlier jump still running
  on = v; if (v) engine.play(); else engine.pause();
  $('go').setAttribute('aria-label', v ? 'Pause' : 'Play'); $('go').querySelector('path').setAttribute('d', v ? ICON.pause : ICON.play); wake(); if (open) show();
}
const stepBy = n => { if (on) run(false); go((want ?? at) + n); };
const skip = n => go((want ?? at) + n);
function setSpeed(x) { speed = x; engine.setSpeed(x); $('speed').value = String(x).replace(/^0/, ''); if (open) show(); }
function hop(way) {
  const from = want ?? at, l = open.moments.filter(m => m.end <= seen()), start = m => Math.max(0, m.t - LEAD), m = way > 0 ? l.find(m => start(m) > from + 1) : l.filter(m => start(m) < from - 45).pop();
  if (m) { go(start(m)); if (!on) run(true); } else if (way < 0) go(0);
}
function fail(e) { console.error(e); on = false; if (open) refuse('The game stopped while it was playing this match.'); }
let last = 0;
function refresh(now) {
  const ms = Math.min(250, now - last); last = now; requestAnimationFrame(refresh);
  if (!open || open.label === 'refused' || busy || dragging || !open.players.length) return;
  if (on) { try { at = engine.frame(ms); } catch (e) { return fail(e); } show(); } else if (open.live) show();
}

/* ---- picture ---- */
function size() {
  const b = $('pic').getBoundingClientRect(), pair = S.scr === 'pair' && !INFO.file, // the game divides its own picture in two
     w = Math.floor(pair ? b.width : Math.min(b.width, b.height * 4 / 3)), h = Math.floor(pair ? b.height : w * 0.75), d = Math.min(2, devicePixelRatio || 1);
  if (!w || !h) return;
  const s = $('scr').style; s.width = w + 'px'; s.height = h + 'px'; s.fontSize = Math.max(Math.min(w, h * 4 / 3) / 100, 4.3) + 'px';
  if ($('cv').width !== Math.round(w * d) || $('cv').height !== Math.round(h * d)) { $('cv').width = Math.round(w * d); $('cv').height = Math.round(h * d); }
  if (open?.players.length) engine.setViews(...toViews(S, tools, free, strength));
}
const views = () => engine.setViews(...toViews(S, tools, free, strength));
function use(id) { const t = tool(id); if (t) { S = toggle(S, t); note = ''; changed(); } }
function changed() {
  size(); front(); const c = $('cam'), t = tool(S.cam); c.hidden = S.cam === 'game' || !open?.players.length; c.textContent = `${t.name}\u2002✕`; c.setAttribute('aria-label', `Camera: ${t.name}. Back to the game’s own camera`);
  $('cv').style.touchAction = S.cam === 'free' ? 'none' : ''; $('cv').style.cursor = S.cam === 'free' ? 'grab' : ''; $('hud').hidden = !S.on.some(k => k === 'pads' || k === 'history'); $('hud').classList.toggle('corner', S.scr === 'corner'); if (tab === 2) toolPanel(); show();
}

/* ---- controllers: built once per match, then only moved ---- */
let padViews = [];
const padMarkup = n => `<div class="pad" style="--c:var(--p${n})"><h2>${esc(open.players[n])}</h2><p><b></b><span class="pips"></span></p><svg viewBox="-55 -55 110 110" aria-hidden="true"><path d="M0-50 35-35 50 0 35 35 0 50-35 35-50 0-35-35z" fill="#141212" stroke="#8a7d74" stroke-width="2"/><circle r="17" fill="var(--c)"/></svg><div class="keys">${BUTTONS.map(([l]) => `<b>${l}</b>`).join('')}</div></div>`;
function putPads(box) { box.innerHTML = open.players.map((_, n) => padMarkup(n)).join(''); return [...box.children].map((e, n) => ({ n, box, stick: e.querySelector('circle'), state: e.querySelector('p'), keys: [...e.querySelectorAll('.keys b')] })); }
function buildPads() {
  $('hud').innerHTML = `<div class="high">${open.players.map((_, n) => `<ol style="--c:var(--p${n})"></ol>`).join('')}</div><div class="low"></div>`; $('live').innerHTML = '<div class="pads"></div>';
  padViews = [...putPads($('hud').lastElementChild), ...putPads($('live').firstElementChild)];
}
/** Damage and stocks as text. Empty until the match has been read. */
function putState(box, n) {
  const s = value('stocks', n, at), most = value('stocks', n, 0), [damage, stocks] = box.querySelectorAll('b,.pips');
  damage.textContent = s === undefined ? '' : s ? `${Math.round(value('damage', n, at))}%` : '–'; stocks.textContent = s === undefined ? '' : '●'.repeat(s) + '○'.repeat(Math.max(0, most - s));
}
function movePads() {
  const low = S.on.includes('pads'), high = S.on.includes('history'); $('hud').lastElementChild.hidden = !low; $('hud').firstElementChild.hidden = !high;
  padViews = padViews.filter(v => v.stick.isConnected);
  for (const v of padViews) { if (!v.box.offsetParent) continue; const p = padAt(open.pads[v.n], at); v.stick.setAttribute('cx', p.x * 32); v.stick.setAttribute('cy', -p.y * 32); v.keys.forEach((k, i) => k.classList.toggle('on', !!(p.b & BUTTONS[i][1]))); putState(v.state, v.n); }
  if (high) open.pads.forEach((p, n) => { $('hud').firstElementChild.children[n].innerHTML = history(p, at).map(([w, c], i) => `<li style="opacity:${1 - i * 0.11}"><b>${w || '–'}</b><span>${Math.min(c, 999)}</span></li>`).join(''); });
}

/* ---- timeline: with two players one damage curve up and one down, otherwise one row each; a lost stock is a line to the edge ---- */
let tw = 0, th = 0;
const laneOf = n => open.players.length === 2 ? { base: th / 2, way: n ? 1 : -1, room: th / 2 } : { base: (n + 1) * th / open.players.length, way: -1, room: th / open.players.length };
function timeline() {
  const b = $('tl').getBoundingClientRect(); tw = b.width; th = b.height; if (!tw || !open?.players.length) return;
  const X = t => (t / Math.max(1, end) * tw).toFixed(1), upto = Math.min(end, known());
  const curve = n => { const { base, way, room } = laneOf(n), y = v => (base + way * (2 + Math.min(1, v / 150) * (room - Math.min(14, room * 0.35)))).toFixed(1), stop = upto / Math.max(1, end) * tw; let s = `M0 ${base + way * 2}`; for (let x = 0; x <= stop; x += 1.5) s += `L${x.toFixed(1)} ${y(value('damage', n, Math.round(x / tw * end)))}`; return `${s}L${stop} ${base + way * 2}Z`; };
  const art = open.scan ? open.players.map((_, n) => `<path d="${curve(n)}" fill="var(--p${n})"/>`).join('') + open.kos.map(k => { const { base, way, room } = laneOf(k.who), z = th < 50 ? 3.5 : 5.5, e = base + way * (room - z - 0.5); return `<path d="M${X(k.t)} ${base}V${e}" stroke="#fffaf0" stroke-width="2"/><circle cx="${X(k.t)}" cy="${e}" r="${z}" fill="var(--p${open.players.length === 2 ? 1 - k.who : k.who})" stroke="#fffaf0" stroke-width="2"/>`; }).join('') : '';
  $('tl').firstElementChild.innerHTML = `<defs><clipPath id="cp"><rect id="cr" y="-9" height="${th + 18}"/></clipPath></defs>${hide ? '' : `<g opacity=".36">${art}</g>`}<g clip-path="url(#cp)">${art}</g>${open.players.map((_, n) => `<path d="M0 ${laneOf(n).base}H${tw}" stroke="#5c524d"/>`).join('')}<g id="ph"><path d="M0 0V${th}" stroke="#fffaf0" stroke-width="3"/><circle cy="${th / 2}" r="8" fill="#fbe67c" stroke="#141212" stroke-width="2"/></g>`;
  head(); flags();
}
function head() { const r = $('cr'); if (!r) return; const x = Math.min(1, at / Math.max(1, end)) * tw; r.setAttribute('width', x); $('ph').setAttribute('transform', `translate(${x})`); }

/* ---- bookmarks ---- */
const FLAG = '<svg viewBox="0 0 20 24"><path d="M9 2h2v22H9zM10 3h8l-3 4 3 4h-8z"/></svg>';
const seenMarks = () => open.marks.filter(m => m.t <= seen());
const saveMarks = () => { keep.put('marks.' + open.id, open.marks); flags(); };
function flags() {
  const l = seenMarks();
  fill($('flags'), l.map(m => `<button data-k="${m.t}" style="left:${m.t / Math.max(1, end) * 100}%;--h:${th + 4}px" aria-haspopup="true" title="${esc(`${markName(m)}, ${clock(m.t)}`)}" aria-label="${esc(`Bookmark: ${markName(m)}, ${clock(m.t)}`)}">${FLAG}</button>`).join(''));
  const c = $('list').querySelector('em'); c.textContent = l.length; c.hidden = !l.length;
}
function bookmark() {
  const t = want ?? at, near = nearMark(open.marks, t); if (near) return markMenu(near, $('mark'));
  open.marks = addMark(open.marks, t); saveMarks(); $('say').textContent = `Bookmark at ${clock(t)}`;
}
function pop(from, build) {
  const p = $('pop'); p.replaceChildren(); build(p); if (!p.matches(':popover-open')) p.showPopover();
  const a = from.getBoundingClientRect(), b = p.getBoundingClientRect(); p.style.left = Math.max(8, Math.min(innerWidth - b.width - 8, a.left + a.width / 2 - b.width / 2)) + 'px'; p.style.top = Math.max(8, a.top - b.height - 8) + 'px'; p.querySelector('button')?.focus();
}
const playFrom = m => { $('pop').hidePopover(); go(m.t); run(true); };
function markMenu(m, from) {
  pop(from, p => {
    const name = document.createElement('input'); name.value = m.name; name.maxLength = 40; name.placeholder = 'Name this bookmark'; name.setAttribute('aria-label', 'Name');
    name.oninput = () => { m.name = name.value; saveMarks(); }; name.onkeydown = e => { if (e.key === 'Enter') p.hidePopover(); };
    p.append(el('h2', clock(m.t)), name, el('button', 'Play from here', 'big', () => playFrom(m)), el('button', 'Go here and stay paused', '', () => { p.hidePopover(); run(false); go(m.t); }), el('button', 'Remove bookmark', '', () => { p.hidePopover(); open.marks = open.marks.filter(x => x !== m); saveMarks(); }));
  });
}
function markList() {
  pop($('list'), p => {
    const l = seenMarks(); p.append(el('h2', 'Bookmarks')); if (!l.length) p.append(el('p', 'None yet. Press the green bookmark button, or m, to keep the place you are at.'));
    for (const m of l) {
      const row = el('div', '', 'bm'), play = el('button', '', '', () => playFrom(m)), more = el('button', '⋯', '', () => markMenu(m, $('list')));
      play.append(el('time', clock(m.t)), markName(m)); play.setAttribute('aria-label', `Play from ${markName(m)}, ${clock(m.t)}`); more.setAttribute('aria-label', `Rename or remove ${markName(m)}`); more.style.justifyContent = 'center'; row.append(play, more); p.append(row);
    }
  });
}

/* ---- tools: the same buttons in every layout, only their place differs ---- */
/** Draws a part again without losing the keyboard's place or the scroll position. */
function fill(box, html) {
  const f = document.activeElement, key = f !== box && box.contains(f) ? (f.id ? '#' + f.id : Object.entries(f.dataset).map(([a, v]) => `[data-${a}="${v}"]`)[0]) : null, y = box.scrollTop, x = box.scrollLeft;
  box.innerHTML = html; box.scrollTop = y; box.scrollLeft = x; if (key) (box.querySelector(key) || box.querySelector('button'))?.focus({ preventScroll: true });
}
const inGroup = g => tools.filter(t => t.group === g), colour = t => t.colour ? `<u style="--c:${t.colour}"></u>` : '';
const button = t => `<button class="tb" data-a="${t.id}" aria-pressed="${lit(S, t)}" title="${esc(t.name)}${t.key ? ` ( ${t.key} )` : ''}">${colour(t)}<span>${esc(t.short)}</span><kbd>${t.key}</kbd></button>`;
const mySet = () => keep.get('mine', null);
const sets = () => { const mine = mySet(); return Object.entries({ ...SETS, ...(mine ? { 'My set': mine } : {}) }); };
const plain = (data, text, pressed) => `<button class="tb" data-${data}${pressed === undefined ? '' : ` aria-pressed="${pressed}"`}><span>${text}</span></button>`;
const freeButtons = () => S.cam !== 'free' ? '' : plain('d="turn"', 'Drag turns', dragMode === 'turn') + plain('d="move"', 'Drag moves', dragMode === 'move') + plain('z=".8"', 'Closer') + plain('z="1.25"', 'Further');
const seconds = () => inGroup('cam').filter(t => t.id !== 'free');
const options = (list, now) => list.map(t => `<option value="${t.id}"${now === t.id ? ' selected' : ''}>${esc(t.name)}</option>`).join('');
function front() {
  const part = (n, title, g, more = '') => { const l = inGroup(g); return l.length ? `<section style="--n:${n}"><h2>${title}</h2>${l.map(button).join('')}${more}</section>` : ''; };
  const cams = n => part(n, 'Camera', 'cam', freeButtons()), screens = n => part(n, 'Screens', 'scr', S.scr === 'one' ? '' : `<label>Second<select id="sec">${options(seconds(), S.cam2)}</select></label>`), inputs = n => part(n, 'Input display', 'inp');
  const boxes = n => part(n, 'Overlays', 'box', INFO.strength !== false ? `<label>Strength<input type="range" id="str2" min=".2" max="1" step=".1" value="${strength}"></label>` : '');
  if (layout === 'full') { fill($('L'), `<section><h2>Ready-made sets</h2>${sets().map(([n, v]) => plain(`s="${n}"`, n, same(S, v, tools))).join('')}${plain('save="1"', 'Save as my set')}</section>${cams(2)}${boxes(2)}${inputs(2)}${screens(3)}`); $('R').innerHTML = ''; }
  else if (layout === 'simple') { fill($('L'), boxes(1) + inputs(1)); fill($('R'), cams(1) + screens(1)); }
  else fill($('pins'), `<select id="qcam" aria-label="Camera">${inGroup('cam').map(t => `<option value="${t.id}"${S.cam === t.id ? ' selected' : ''}>${t.id === 'game' ? 'Camera' : esc(t.short)}</option>`).join('')}</select>${[...inGroup('box'), ...inGroup('inp')].map(button).join('')}`);
}
const row = t => `<div class="tool"><button class="sw" role="${t.radio ? 'radio' : 'switch'}" aria-checked="${lit(S, t)}" data-a="${t.id}">${colour(t)}<span>${esc(t.name)}</span><kbd>${t.key}</kbd><em></em></button></div>`;
const says = g => { const l = inGroup(g).filter(t => lit(S, t)); return g === 'scr' && S.scr !== 'one' ? `${tool(S.scr).name}, second: ${tool(S.cam2).name}` : l.length ? l.map(t => t.radio ? t.name : t.short).join(', ') : 'Off'; };
function toolPanel() {
  const b = $('tb'); if (!b) return; const q = $('q').value.trim(), hint = note ? `<p class="hint" role="status">${note}</p>` : ''; $('q').hidden = !!group;
  if (group) {
    const more = { cam: S.cam === 'free' ? `<div class="xtra"><div class="two"><button data-d="turn" aria-pressed="${dragMode === 'turn'}">Drag turns</button><button data-d="move" aria-pressed="${dragMode === 'move'}">Drag moves</button></div><div class="two"><button data-z=".8">Closer</button><button data-z="1.25">Further</button></div><p class="hint">Drag on the picture. Pinch or use the mouse wheel to zoom.</p></div>` : '',
      box: INFO.strength !== false ? `<div class="xtra"><label>Strength<input type="range" id="str" min=".2" max="1" step=".1" value="${strength}"></label></div>` : '', inp: '<button class="save" data-n="1">Show input numbers</button>',
      scr: S.scr === 'one' ? '' : `<h2 class="hint">Second picture shows</h2>${seconds().map(t => `<div class="tool"><button class="sw" role="radio" aria-checked="${S.cam2 === t.id}" data-c="${t.id}"><span>${esc(t.name)}</span><em></em></button></div>`).join('')}` }[group];
    fill(b, `<div class="grp"><button data-g="" aria-label="Back to all tools">${drawing(ICON.back)}</button><h2>${GROUPS.find(g => g[0] === group)[1]}</h2></div>${hint}${inGroup(group).map(row).join('')}${more}`);
  } else if (q) { const l = search(tools, q); fill(b, hint + (l.length ? l.map(row).join('') : '<p class="none">No tool found. Try “camera”, “box” or “input”.</p>')); }
  else fill(b, `<div class="sets">${sets().map(([n, v]) => `<button data-s="${n}" aria-pressed="${same(S, v, tools)}">${n}</button>`).join('')}</div><div class="grps">${GROUPS.filter(([g]) => inGroup(g).length).map(([g, n]) => `<button data-g="${g}">${drawing(ICON[g])}<b>${n}</b><small>${esc(says(g))}</small><i>›</i></button>`).join('')}</div><button class="save" data-save="1">Save what is on now as my set</button>${hint}`);
}
function act(d) {
  if (d.a) use(d.a);
  else if ('g' in d) { group = d.g || null; note = ''; $('body').scrollTop = 0; toolPanel(); }
  else if (d.s) { S = clean(d.s === 'My set' ? mySet() : SETS[d.s], tools); note = ''; changed(); }
  else if (d.save) { keep.put('mine', S); note = 'Saved. “My set” brings it back.'; $('say').textContent = note; if (tab === 2) toolPanel(); front(); }
  else if (d.c) { S = { ...S, cam2: d.c }; changed(); }
  else if (d.d) { dragMode = d.d; if (tab === 2) toolPanel(); front(); }
  else if (d.z) zoom(+d.z);
  else if (d.n) { part = 'inputs'; setTab(1); }
}

/* ---- side panel ---- */
const chips = (data, list, now, cls = '') => `<div class="chips ${cls}">${list.map(([k, n]) => `<button data-${data}="${k}" aria-pressed="${now === k}">${n}</button>`).join('')}</div>`;
const bars = (name, list, unit) => { const top = Math.max(1, ...list), two = list.length === 2; return `<div class="cmp"><dl style="grid-template-columns:${two ? '1fr auto 1fr' : `repeat(${list.length},1fr)`}"><dt${two ? '' : ' style="grid-area:1/1/2/-1"'}>${name}</dt>${list.map((v, n) => `<dd${two ? '' : ` style="grid-row:2;text-align:left;color:var(--p${n})"`}>${v}${unit}</dd>`).join('')}</dl>${two ? `<div class="bar">${list.map((v, n) => `<span style="--c:var(--p${n})"><b style="width:${v / top * 100}%"></b></span>`).join('')}</div>` : ''}</div>`; };
function inputsPanel() {
  const I = inputNumbers(open.pads, open.hits, seen()), names = open.players.map(esc);
  const map = (q, n) => { const top = Math.max(1, ...q.map); return `<svg viewBox="-1 -1 92 92" role="img" aria-label="Stick map of ${names[n]}"><path d="M45 0 77 13 90 45 77 77 45 90 13 77 0 45 13 13z" fill="#141212" stroke="#5c524d"/>${[...q.map].map((c, k) => c ? `<rect x="${k % 9 * 10 + 0.5}" y="${Math.floor(k / 9) * 10 + 0.5}" width="9" height="9" rx="2" fill="var(--p${n})" opacity="${(0.15 + 0.85 * Math.sqrt(c / top)).toFixed(2)}"/>` : '').join('')}</svg>`; };
  return bars('Inputs a minute', I.map(q => q.perMinute), '') + bars('Button presses', I.map(q => q.presses), '') + bars('Steps a button is held', I.map(q => q.held), '')
    + `<div class="sum"><h2>Where the stick goes</h2><p>Brighter means more often. The middle is left out.</p><div class="maps">${I.map(map).join('')}</div></div>`
    + (open.players.length === 2 ? `<div class="sum"><h2>Pressed just before a hit</h2><div class="maps">${I.map((q, n) => `<div>${q.before.map(([l, c]) => `<p style="color:var(--ink)"><b style="color:var(--p${n})">${c}%</b> ${l}</p>`).join('') || '<p>No hits yet</p>'}</div>`).join('')}</div></div>` : '');
}
let current = null, drawnAt = -1;
function panel(force) {
  const b = $('body'); if (!open?.players.length || !b.offsetParent) return;
  const moving = hide || open.live, due = force || moving && Math.abs(at - drawnAt) >= 60;
  if (tab === 0) {
    const l = open.moments.filter(m => m.end <= seen() && (filter === 'all' || m.kind === filter)), key = `${open.id} ${filter} ${l.length} ${l.at(-1)?.end}`;
    if (force || key !== shownList) {
      shownList = key; fill(b, chips('f', [['all', 'All'], ['ko', 'Stocks'], ['run', 'Runs of hits']], filter, 'flt') + (l.length ? l.map(m => { const [what, more] = about(m, open.players); return `<button class="mo ${m.kind}" data-m="${open.moments.indexOf(m)}" style="--c:var(--p${m.by < 0 ? m.who : m.by})"><time>${clock(m.end)}</time><i></i><span><b>${esc(what)}</b><small>${esc(more)}</small></span></button>`; }).join('') : `<p class="none">${open.scan ? 'Nothing yet. Moments appear here as the match goes on.' : 'Reading the match…'}</p>`));
      current = null;
    }
    let now = null; for (const e of b.querySelectorAll('.mo')) { const m = open.moments[e.dataset.m]; if (!now && at >= m.t - LEAD - 1 && at <= m.end + 60) now = e; e.setAttribute('aria-current', 'false'); }
    if (now) { now.setAttribute('aria-current', 'true'); if (now !== current) { current = now; const y = now.offsetTop - b.offsetTop; if (y < b.scrollTop || y + now.offsetHeight > b.scrollTop + b.clientHeight) b.scrollTop = y - b.clientHeight / 3; } }
  } else if (tab === 1 && due) {
    drawnAt = at; const top = chips('u', [['match', 'Match'], ['inputs', 'Inputs']], part);
    if (!open.scan) fill(b, `${top}<p class="none">Reading the match…</p>`);
    else if (part === 'match') fill(b, top + matchNumbers(open, open.moments, open.players.length, seen()).map(r => bars(...r)).join(''));
    else { fill(b, `${top}${layout === 'full' ? '' : '<div class="pads" id="pd"></div>'}${inputsPanel()}`); if ($('pd')) padViews.push(...putPads($('pd'))); }
  } else if (tab === 2 && force) { b.innerHTML = '<input id="q" type="search" placeholder="Search tools" aria-label="Search tools" autocomplete="off"><div id="tb"></div>'; toolPanel(); }
}
function setTab(n) { tab = n; group = null; note = ''; [0, 1, 2].forEach(k => $('t' + k).setAttribute('aria-selected', k === n)); $('play').classList.toggle('tools', n === 2); $('body').scrollTop = 0; panel(true); movePadsIfOpen(); }
const movePadsIfOpen = () => { if (open?.players.length) movePads(); };

function show(force) {
  if (!open?.players.length) return;
  head(); panel(force); movePads();
  $('now').textContent = `${clock(at)} / ${hide ? '–:––' : clock(end)}`; $('tick').textContent = on ? (speed === 1 ? '' : `${speed}× speed`) : `step ${at}`;
  [...$('who').children].forEach(putState);
  const T = $('tl'); T.setAttribute('aria-valuemax', end); T.setAttribute('aria-valuenow', at); T.setAttribute('aria-valuetext', clock(at));
  const behind = end - at; $('golive').hidden = !open.live || on && speed === 1 && behind < 5 * STEPS; $('golive').textContent = `Back to live (${clock(behind)} behind)`;
  if (hide && at % 30 === 0) flags();
}

/* ---- layout ---- */
function setLayout() {
  const next = innerWidth >= 1200 && innerHeight >= 620 ? chosen : 'small', fresh = next !== layout; layout = next; if (next === 'full' && tab === 2) setTab(0);
  document.body.className = next === 'small' ? '' : `wide ${next}`; for (const b of $('seg').children) b.setAttribute('aria-pressed', b.dataset.l === chosen);
  front(); if (fresh) { size(); timeline(); shownList = ''; show(true); wake(); }
}
/** Simple: while the match plays and nobody touches anything, only the picture stays. */
let idle = 0;
function wake() {
  clearTimeout(idle); document.body.classList.remove('idle');
  idle = setTimeout(() => { if (on && layout === 'simple' && !document.querySelector('.rack:hover,.ctl:hover,.top:hover,dialog[open],:popover-open,.rack :focus-visible') && !$('play').classList.contains('drawer')) document.body.classList.add('idle'); }, 2500);
}
for (const e of ['pointermove', 'pointerdown', 'keydown']) addEventListener(e, wake);
function drawer(v) { $('panel').setAttribute('aria-expanded', $('play').classList.toggle('drawer', v)); panel(true); movePadsIfOpen(); }
async function fullScreen() {
  try { await (document.fullscreenElement ? document.exitFullscreen() : document.documentElement.requestFullscreen()); }
  catch { pop($('fs'), p => p.append(el('p', 'Full screen is not allowed here. On a PC, press F11 instead.'), el('button', 'OK', '', () => p.hidePopover()))); }
}
function library() { leave(); $('play').hidden = true; $('open').hidden = false; $('back').hidden = $('label').hidden = true; $('title').textContent = 'Replays'; $('sub').textContent = ''; }
const route = () => { const s = SAMPLES.find(m => m.id === location.hash.slice(1)); if (s) openMatch(s); else library(); };
const visit = id => { if (location.hash.slice(1) === id) route(); else location.hash = id; };

/* ---- wiring ---- */
if (!HAS.game) $('rows').innerHTML = SAMPLES.map(m => `<button data-o="${m.id}"${m.id === 'live' ? ' class="live"' : ''}><b>${esc(m.title)}</b><small>${esc(m.note)}</small></button>`).join('');
$('rows').onclick = e => { const b = e.target.closest('[data-o]'); if (b) visit(b.dataset.o); };
$('back').onclick = $('other').onclick = () => visit('matches');
/** A replay file of the person. It stays in this tab. Bookmarks are kept under a number made from its content. */
const fromFile = (file, title = file.name, note = 'Your file') => ({ id: 'file', kind: HAS.game ? 'game' : 'made-up', title, note, open: async () => {
  if (!HAS.game) throw new Refused('This page has no game to play it with. Start it with a Sloppi64 folder that has been opened once with your ROM.');
  if (file.size > 64 << 20) throw new Refused('This file is too large to be a replay.');
  const data = new Uint8Array(await file.arrayBuffer()), sum = new Uint8Array(await crypto.subtle.digest('SHA-256', data));
  return { data, id: 'r' + [...sum.slice(0, 8)].map(x => x.toString(16).padStart(2, '0')).join('') };
} });
/* The replays that the game keeps, newest first. Who played whom is in each file, so they are read as the list grows. */
const SHOWN = 20, day = new Intl.DateTimeFormat(undefined, { dateStyle: 'medium', timeStyle: 'short' });
async function ownReplays() {
  const list = await fetch('../replays.json').then(r => r.ok ? r.json() : null).catch(() => null), box = $('rows'); if (!list) return;
  const where = HAS.folder ? `the folder ${HAS.folder}` : 'its folder';
  $('about').textContent = `Sloppi64 keeps your last 200 online matches, up to 100 MB, on this PC. Keeping them sends nothing. To delete them, open ${where}. To keep one for good, copy it somewhere else. Leave the game open while you watch.`;
  const nothing = () => box.append(el('p', 'Nothing here yet. Play a match online with this version of Sloppi64, and you can watch it here right afterwards.', 'empty'));
  if (!list.length) return nothing();
  let playable = 0;
  const more = async () => {
    const next = list.splice(0, SHOWN), rows = next.map(r => { const b = document.createElement('button'); b.append(el('b', 'Reading…'), el('small', day.format(r.time * 1000))); b.disabled = true; return b; }); box.append(...rows);
    if (list.length) { const b = el('button', `Show more (${list.length})`, 'more', () => { b.remove(); more(); }); box.append(b); }
    for (const [i, r] of next.entries()) {
      const b = rows[i], [name, line] = b.children, when = day.format(r.time * 1000); b.dataset.r = r.name;
      try {
        const got = await fetch('../replay/' + r.name); if (!got.ok) throw new Refused('This file is gone.');
        const data = await got.arrayBuffer(), m = readReplay(new Uint8Array(data)), title = fighterNames(m.picks).join(m.players > 2 ? ', ' : ' vs ');
        name.textContent = title; line.textContent = [when, clock(m.steps), STAGES[m.stage]].filter(Boolean).join(' · ');
        if (!plays(HAS.playId, m.build)) throw new Refused('Another version');
        playable++; b.disabled = false; b.onclick = () => openMatch(fromFile(new File([data], r.name), title, when));
      } catch (e) { if (e instanceof Empty) { b.remove(); continue; } if (name.textContent === 'Reading…') name.textContent = 'Can’t be read'; b.append(el('em', e instanceof Refused ? e.message : 'Can’t be read')); }
    }
    if (list.length || playable || box.querySelector('.empty')) return;
    if (!box.querySelector('button')) nothing(); else box.prepend(el('p', 'You haven’t played online on this version of Sloppi64 yet. Your next match can be watched here; the ones below need the version they were played on.', 'empty'));
  };
  await more();
}
if (HAS.game) ownReplays();
$('file').onchange = () => { const f = $('file').files[0]; $('file').value = ''; if (f) openMatch(fromFile(f)); };
$('drop').ondragover = e => { e.preventDefault(); $('drop').classList.add('over'); }; $('drop').ondragleave = () => $('drop').classList.remove('over'); $('drop').ondrop = e => { e.preventDefault(); $('drop').classList.remove('over'); const f = e.dataTransfer.files[0]; if (f) openMatch(fromFile(f)); };
$('go').onclick = () => run(!on); $('cv').onclick = () => { if (!moved) run(!on); };
$('sb').onclick = () => stepBy(-1); $('sf').onclick = () => stepBy(1); $('b5').onclick = () => skip(-SKIP); $('f5').onclick = () => skip(SKIP); $('pm').onclick = () => hop(-1); $('nm').onclick = () => hop(1);
$('lsound').hidden = !HAS.game; $('sound').checked = keep.get('sound', true); $('sound').onchange = e => { keep.put('sound', e.target.checked); for (const x of Object.values(engines)) x.mute?.(!e.target.checked); };
$('speed').onchange = e => setSpeed(+e.target.value);
$('golive').onclick = () => { setSpeed(1); go(end - STEPS); run(true); };
$('mark').onclick = bookmark; $('list').onclick = markList; $('panel').onclick = () => drawer(); $('fs').onclick = fullScreen;
$('flags').onclick = e => { const b = e.target.closest('[data-k]'), m = b && open.marks.find(m => m.t === +b.dataset.k); if (m) markMenu(m, b); };
$('seg').onclick = e => { const l = e.target.dataset.l; if (l) { chosen = l; keep.put('layout', l); setLayout(); } };
[0, 1, 2].forEach(n => { $('t' + n).onclick = () => setTab(n); });
$('cam').onclick = () => { S = { ...S, cam: 'game' }; changed(); };
$('L').onclick = $('R').onclick = $('pins').onclick = e => { const b = e.target.closest('button'); if (b) act(b.dataset); };
$('body').onclick = e => {
  const d = e.target.closest('button')?.dataset; if (!d) return;
  if (d.f) { filter = d.f; panel(true); } else if (d.m) { go(Math.max(0, open.moments[d.m].t - LEAD)); run(true); } else if (d.u) { part = d.u; panel(true); movePads(); } else act(d);
};
$('body').onkeydown = e => { if (e.target.id === 'q' && e.key === 'Enter') { const a = $('q').value.trim() && $('tb').querySelector('[data-a]'); if (a) use(a.dataset.a); } };
$('play').oninput = e => { const x = e.target; if (x.id === 'q') { note = ''; toolPanel(); } if (x.id === 'str' || x.id === 'str2') { strength = +x.value; views(); } if (x.id === 'qcam') { S = { ...S, cam: x.value }; changed(); } if (x.id === 'sec') { S = { ...S, cam2: x.value }; changed(); } };
$('label').onclick = () => { const d = $('dlabel'); d.children[0].textContent = LABELS[open.label][2]; d.children[1].textContent = open.why || ''; d.showModal(); };
$('more').onclick = () => { $('how').hidden = open?.label !== 'uncompared'; $('how').lastElementChild.textContent = open?.why || ''; $('dmore').showModal(); }; $('hide').onchange = e => { hide = e.target.checked; timeline(); show(true); };

// Free camera: one finger turns or moves, two fingers or the wheel zoom.
const fingers = new Map(); let moved = false, gap = 0; const limit = (v, a, b) => Math.max(a, Math.min(b, v)), zoom = f => { free.distance = limit(free.distance * f, 60, 420); views(); };
const cv = $('cv');
cv.onpointerdown = e => { moved = false; if (S.cam !== 'free') return; cv.setPointerCapture(e.pointerId); fingers.set(e.pointerId, [e.clientX, e.clientY]); gap = 0; };
cv.onpointermove = e => {
  const o = fingers.get(e.pointerId); if (!o) return; const dx = e.clientX - o[0], dy = e.clientY - o[1]; if (!moved && fingers.size < 2 && Math.hypot(dx, dy) < 5) return;
  moved = true; fingers.set(e.pointerId, [e.clientX, e.clientY]);
  if (fingers.size > 1) { const [a, b] = [...fingers.values()], d = Math.hypot(a[0] - b[0], a[1] - b[1]); if (gap) zoom(gap / Math.max(1, d)); gap = d; return; }
  const w = cv.clientWidth; if (dragMode === 'turn' && !e.shiftKey) { free.yaw -= dx / w * 3; free.pitch = limit(free.pitch + dy / w * 3, -0.2, 1.4); } else { const k = free.distance / w; free.x = limit(free.x - dx * k * Math.cos(free.yaw), -150, 150); free.y = limit(free.y + dy * k, -60, 130); } views();
};
cv.onpointerup = cv.onpointercancel = e => { fingers.delete(e.pointerId); gap = 0; };
cv.addEventListener('wheel', e => { if (S.cam === 'free') { e.preventDefault(); zoom(e.deltaY > 0 ? 1.1 : 0.9); } }, { passive: false });

const T = $('tl'), place = e => { const b = T.getBoundingClientRect(); return limit((e.clientX - b.left) / b.width, 0, 1) * end; };
const tip = e => { const v = Math.round(place(e)), p = $('tip'); p.hidden = false; p.style.left = limit(v / Math.max(1, end) * tw, 60, tw - 60) + 'px'; p.textContent = clock(v) + (hide && v > at || v > known() ? '' : `  ${open.players.map((_, n) => Math.round(value('damage', n, v)) + '%').join(' – ')}`); };
T.onpointerdown = e => { dragging = true; T.setPointerCapture(e.pointerId); go(place(e)); tip(e); }; T.onpointermove = e => { if (dragging) go(place(e)); tip(e); }; T.onpointerup = T.onpointercancel = () => { dragging = false; $('tip').hidden = true; }; T.onpointerleave = () => { if (!dragging) $('tip').hidden = true; };

addEventListener('keydown', e => {
  const x = e.target; if (e.ctrlKey || e.metaKey || e.altKey || $('play').hidden || !open?.players.length || open.label === 'refused' || document.querySelector('dialog[open]') || x.id === 'q' || $('pop').contains(x)) return;
  if (x.tagName === 'SELECT' && (e.key.length > 1 || e.key === ' ') || x.type === 'range' && e.key.startsWith('Arrow') || e.key === ' ' && x.closest?.('button')) return;
  const toTools = () => { if (layout === 'simple') drawer(true); setTab(2); };
  const f = { ' ': () => run(!on), ArrowLeft: () => skip(-SKIP), ArrowRight: () => skip(SKIP), ',': () => stepBy(-1), '.': () => stepBy(1), '[': () => hop(-1), ']': () => hop(1), Home: () => go(0), End: () => go(end), f: fullScreen, m: bookmark, k: markList, p: () => layout === 'simple' && drawer(),
    t: () => { if (layout === 'full') return $('L').querySelector('button').focus(); if (tab === 2) setTab(0); else toTools(); $('t' + tab).focus(); }, '/': () => { if (layout !== 'full') { toTools(); $('q').focus(); } } }[e.key] || (t => t && (() => use(t.id)))(tools.find(t => t.key === e.key));
  if (f) { e.preventDefault(); f(); }
});
new ResizeObserver(() => { size(); timeline(); show(); }).observe($('pic')); new ResizeObserver(timeline).observe(T);
addEventListener('resize', setLayout); addEventListener('hashchange', route);
setLayout(); route(); requestAnimationFrame(refresh);
