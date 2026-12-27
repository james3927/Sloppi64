// Every tool of the page. One list feeds the buttons, the panel, the search, the keys and the sets, so a new tool is one line here.
// A tool is offered only when the engine says that it has it.
export const GROUPS = [['cam', 'Camera'], ['box', 'Overlays'], ['inp', 'Input display'], ['scr', 'Screens']];
const BOXES = [
  ['attack', 'Attack boxes', 'Attack', 'a', 'hit hitbox', '#ff3b30'], ['body', 'Body boxes', 'Body', 'b', 'hurt hurtbox hit', '#ffe24a'], ['grab', 'Grab boxes', 'Grab', 'g', 'hit throw', '#4be38a'],
  ['shield', 'Shield', 'Shield', 's', 'guard bubble', '#7fe0ff'], ['contact', 'Where a fighter touches the stage', 'Contact', 'e', 'ecb diamond collision', '#d678ff'],
  ['floors', 'Floors and edges', 'Floors', 'l', 'stage collision ledge platform', '#fffaf0'], ['ghost', 'See-through fighters', 'Ghost', 'x', 'hide model transparent', '']];
export const OFF = Object.freeze({ cam: 'game', scr: 'one', cam2: 'stage', on: Object.freeze([]) });
export const SETS = { Watch: OFF, Practice: { ...OFF, on: ['attack', 'body', 'grab', 'shield', 'pads'] }, Analyse: { ...OFF, scr: 'pair', on: ['attack', 'body', 'contact', 'history'] }, Stream: { ...OFF, scr: 'corner', cam2: 'follow0', on: ['pads'] } };

export function toolsFor(info, players) {
  const has = k => info.cameras.includes(k), cams = [['game', 'The game’s own', 'Game', 'default normal reset']];
  if (has('follow')) players.forEach((p, n) => cams.push([`follow${n}`, `Follow ${p}`, p, 'player track']));
  for (const c of [['stage', 'Whole stage', 'Stage', 'wide far zoom out'], ['side', 'From the side', 'Side', 'angle'], ['top', 'From above', 'Above', 'angle'], ['free', 'Free', 'Free', 'drag zoom turn move angle']]) if (has(c[0])) cams.push(c);
  const list = [
    ...cams.map(([id, name, short, words], i) => ['cam', id, name, short, i < 9 ? String(i + 1) : '', words]),
    ...BOXES.filter(b => info.overlays.includes(b[0])).map(b => ['box', ...b]),
    ['inp', 'pads', 'Controllers on the picture', 'Controllers', 'i', 'display stick buttons'], ['inp', 'history', 'History on the picture', 'History', 'h', 'display list last'],
    ...[['one', 'One picture', 'One', 'o', 'single'], ['pair', 'Two side by side', 'Split', 'v', 'multi screen split double'], ['corner', 'Small one in the corner', 'Corner', 'w', 'multi screen picture in picture']].filter(s => info.layouts.includes(s[0])).map(s => ['scr', ...s])];
  return list.map(([group, id, name, short, key, words, colour]) => ({ group, id, name, short, key, words, colour, radio: group === 'cam' || group === 'scr' }));
}
export const lit = (S, t) => t.radio ? S[t.group] === t.id : S.on.includes(t.id);
/** Switches a tool. Tapping the camera or layout that is on goes back to the normal one. */
export const toggle = (S, t) => t.radio ? { ...S, [t.group]: lit(S, t) ? OFF[t.group] : t.id } : { ...S, on: lit(S, t) ? S.on.filter(k => k !== t.id) : [...S.on, t.id] };
/** Only what this engine has; also makes stored or outside values safe. */
export function clean(S, tools) {
  const ok = (group, id) => tools.some(t => t.group === group && t.id === id), on = Array.isArray(S?.on) ? S.on : [];
  return { cam: ok('cam', S?.cam) ? S.cam : OFF.cam, scr: ok('scr', S?.scr) ? S.scr : OFF.scr, cam2: S?.cam2 !== 'free' && ok('cam', S?.cam2) ? S.cam2 : ok('cam', OFF.cam2) ? OFF.cam2 : 'game', on: [...new Set(on)].filter(id => ok('box', id) || ok('inp', id)) };
}
export const same = (A, B, tools) => { const [a, b] = [A, B].map(S => { const c = clean(S, tools); return [c.cam, c.scr, c.scr === 'one' ? '' : c.cam2, ...c.on.sort()].join(); }); return a === b; };
export const search = (tools, text) => { const w = text.toLowerCase().split(/\s+/).filter(Boolean); return tools.filter(t => { const hay = `${t.name} ${t.short} ${t.words} ${GROUPS.find(g => g[0] === t.group)[1]}`.toLowerCase(); return w.every(x => hay.includes(x)); }); };

/** What the engine is told: [views, layout]. */
export function toViews(S, tools, free, strength) {
  const overlays = tools.filter(t => t.group === 'box' && S.on.includes(t.id)).map(t => t.id);
  const camera = id => id.startsWith('follow') ? { kind: 'follow', player: +id.slice(6) } : id === 'free' ? { kind: 'free', ...free } : { kind: id };
  return [(S.scr === 'one' ? [S.cam] : [S.cam, S.cam2]).map(id => ({ camera: camera(id), overlays, strength })), S.scr];
}
