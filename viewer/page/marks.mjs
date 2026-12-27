// Bookmarks: the viewer's own places in a match, kept in this browser per match. They never leave it.
export const NEAR = 30, MOST = 200;
/** Stored bookmarks, made safe: whole steps inside the match, short names, in order, no doubles. */
export function readMarks(list, steps) {
  const seen = new Set();
  return (Array.isArray(list) ? list : []).filter(m => Number.isInteger(m?.t) && m.t >= 0 && m.t <= steps && !seen.has(m.t) && seen.add(m.t)).slice(0, MOST)
    .map(m => ({ t: m.t, name: typeof m.name === 'string' ? m.name.slice(0, 40) : '' })).sort((a, b) => a.t - b.t);
}
export const nearMark = (marks, t) => marks.find(m => Math.abs(m.t - t) < NEAR);
export const addMark = (marks, t) => nearMark(marks, t) || marks.length >= MOST ? marks : [...marks, { t, name: '' }].sort((a, b) => a.t - b.t);
export const label = m => m.name.trim() || 'Bookmark';
