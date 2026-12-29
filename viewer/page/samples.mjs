// Made-up matches for the made-up engine. The page shows them only when there is no game behind it.
import { makeMatch, createEngine } from '../engine/made-up.mjs';
const cut = (m, a, b) => m.inputs.map(p => p.slice(a, b));
async function whole(seed) {
  const long = makeMatch({ seed, steps: 18000 }), e = createEngine(); await e.load(long);
  const { stocks } = await e.scan(), over = stocks[0].findIndex((_, i) => stocks.some(s => s[i] === 0)), steps = over < 0 ? long.inputs[0].length : Math.min(over + 120, long.inputs[0].length);
  return { ...long, inputs: cut(long, 0, steps), checkpoints: long.checkpoints.filter(([t]) => t <= steps) };
}
export const SAMPLES = [
  { id: 'exact', title: 'Comet vs Boulder', note: 'Exact replay', open: () => whole(8) },
  { id: 'open', title: 'Comet vs Boulder', note: 'Nothing in the file to compare with', open: async () => ({ ...await whole(3), checkpoints: [] }) },
  { id: 'live', title: 'Comet vs Boulder', note: 'Being played now', open: async () => { const m = await whole(31), n = Math.floor(m.inputs[0].length * 0.75); return { ...m, live: true, checkpoints: [], inputs: cut(m, 0, n), rest: cut(m, n) }; } },
  { id: 'old', title: 'Comet vs Boulder', note: 'From an older game version', open: async () => ({ ...makeMatch({ seed: 2, steps: 600 }), build: 'made-up-0' }) }];
/** Hands out the rest of the live sample bit by bit, as a server would. Answers a function that stops it. */
export function feed(match, engine, grew) {
  let at = 0; const all = match.rest[0].length, timer = setInterval(() => { const next = Math.min(all, at + 30); engine.append(match.rest.map(p => p.slice(at, next))); grew(match.rest.map(p => p.slice(at, next)), next === all); at = next; if (at === all) { engine.end(); clearInterval(timer); } }, 500);
  return () => clearInterval(timer);
}
