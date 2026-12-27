// What a match tells: hits, stocks, moments and numbers. Everything here comes from the engine's scan() and the recorded inputs.
export const STEPS = 60, LEAD = 60;
export const clock = t => { const s = Math.floor(t / STEPS); return `${Math.floor(s / 60)}:${String(s % 60).padStart(2, '0')}`; };

/** Hits and lost stocks. Who landed a hit is only known with two players; otherwise `by` is -1. */
export function readScan({ damage, stocks }) {
  const hits = [], kos = [], two = damage.length === 2;
  for (let t = 1; t < damage[0].length; t++) for (let n = 0; n < damage.length; n++) {
    const d = damage[n][t] - damage[n][t - 1];
    if (d > 0) hits.push({ t, by: two ? 1 - n : -1, who: n, d, at: damage[n][t] });
    // Some engines put the damage back to zero on the very step on which the stock is lost.
    if (stocks[n][t] < stocks[n][t - 1]) kos.push({ t, who: n, at: Math.max(damage[n][t], damage[n][t - 1]), last: stocks[n][t] === 0 });
  }
  return { hits, kos };
}

/** Places worth a look: every lost stock, and runs of hits. `t` is where it starts, `end` where it is over. */
export function findMoments({ hits, kos }) {
  const runs = []; const open = {};
  for (const h of hits) {
    const r = open[h.who];
    if (r && h.t - r.end < 100) { r.end = h.t; r.n++; r.d += h.d; } else runs.push(open[h.who] = { kind: 'run', by: h.by, who: h.who, t: h.t, end: h.t, n: 1, d: h.d });
  }
  const used = new Set(), out = [];
  for (const k of kos) {
    const r = runs.filter(r => r.who === k.who && r.end <= k.t && k.t - r.end < 200).pop();
    if (r) used.add(r);
    out.push({ kind: 'ko', t: Math.max(0, r ? Math.max(r.t, k.t - 360) : k.t - 90), end: k.t, by: r ? r.by : -1, who: k.who, last: k.last, fell: !r, n: r ? r.n : 0, d: r ? r.d : 0, at: k.at });
  }
  for (const r of runs) if (!used.has(r) && (r.n > 2 || r.n > 1 && r.d >= 18)) out.push(r);
  return out.sort((a, b) => a.end - b.end);
}

const hitsWord = n => `${n} hit${n === 1 ? '' : 's'}`;
/** A moment in plain words: [what happened, the detail]. */
export function about(m, names) {
  const who = names[m.who], by = names[m.by];
  if (m.kind === 'run') return [by ? `${by} lands ${m.n} hits in a row` : `${who} is hit ${m.n} times in a row`, `${Math.round(m.d)}% damage`];
  if (m.fell) return [`${who} falls`, `at ${Math.round(m.at)}%${m.last ? ', last stock' : ''}`];
  return [by ? `${by} ${m.last ? 'wins the match' : 'takes a stock'}` : `${who} loses a stock`, `${hitsWord(m.n)}, ${who} at ${Math.round(m.at)}%`];
}

/** Numbers of the match up to a step: rows of [name, one value per player, unit]. */
export function matchNumbers({ hits, kos }, moments, players, upto) {
  const all = [...Array(players).keys()], sum = a => a.reduce((x, y) => x + y, 0), H = hits.filter(h => h.t <= upto), K = kos.filter(k => k.t <= upto);
  if (players !== 2) return [['Stocks lost', all.map(n => K.filter(k => k.who === n).length), ''], ['Damage taken', all.map(n => Math.round(sum(H.filter(h => h.who === n).map(h => h.d)))), '%'], ['Hits taken', all.map(n => H.filter(h => h.who === n).length), '']];
  const mine = n => H.filter(h => h.by === n), took = n => K.filter(k => k.who !== n);
  return [
    ['Stocks taken', all.map(n => took(n).length), ''],
    ['Damage dealt', all.map(n => Math.round(sum(mine(n).map(h => h.d)))), '%'],
    ['Hits landed', all.map(n => mine(n).length), ''],
    ['Best run of hits', all.map(n => Math.round(Math.max(0, ...moments.filter(m => m.end <= upto && m.by === n).map(m => m.d)))), '%'],
    ['Average damage when taking a stock', all.map(n => took(n).length ? Math.round(sum(took(n).map(k => k.at)) / took(n).length) : 0), '%'],
  ];
}
