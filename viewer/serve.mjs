// The replay page on this computer only:
//   node viewer/serve.mjs [port] [--game FOLDER --wasm FOLDER [--replays FOLDER]]      then open the address it prints.
// --game is a Sloppi64 folder that has been started once with the player's ROM, --wasm the output of web/build.py (WORK/engine). Without them there are only made-up matches.
// --replays is a folder with replay_….slrp files for the list. Players get all of this from the game itself: viewer_server.cpp.
// It listens on 127.0.0.1, answers no other host name, and hands out only the page, the engine, the five game files below and, with --replays, that folder's replays.
import { createServer } from 'node:http';
import { createReadStream, existsSync, readdirSync, readFileSync, statSync } from 'node:fs';
import { join } from 'node:path';
import { fileURLToPath, pathToFileURL } from 'node:url';
import { parseArgs } from 'node:util';
const KIND = { html: 'text/html; charset=utf-8', css: 'text/css; charset=utf-8', mjs: 'text/javascript; charset=utf-8', js: 'text/javascript; charset=utf-8', wasm: 'application/wasm', json: 'application/json' };
const GAME = ['Sloppi64.o2r', 'Sloppi64.o2r.recipe', 'f3d.o2r', 'config.yml', 'gamecontrollerdb.txt'], WASM = ['sloppi64.js', 'sloppi64.wasm'], here = fileURLToPath(new URL('.', import.meta.url));
/** @param {{game?: string, wasm?: string, replays?: string}} folders */
export function serve(port = 0, { game, wasm, replays } = {}) {
  // The folder, or a file in it, can be deleted while this runs.
  const names = () => { try { return replays ? readdirSync(replays) : []; } catch { return []; } };
  const look = name => { try { return statSync(join(replays, name)); } catch { return null; } };
  const kept = () => names().filter(n => /^replay_[A-Za-z0-9.-]+\.slrp$/.test(n)).map(name => [name, look(name)]).filter(([, s]) => s).map(([name, s]) => ({ name, size: s.size, time: Math.floor(s.mtimeMs / 1000) })).sort((a, b) => b.time - a.time || (a.name < b.name ? -1 : 1)).slice(0, 500);
  const ready = !!game && !!wasm && GAME.every(f => existsSync(join(game, f))) && WASM.every(f => existsSync(join(wasm, f)));
  const about = JSON.stringify({ game: ready, playId: ready && existsSync(join(wasm, 'engine.json')) ? JSON.parse(readFileSync(join(wasm, 'engine.json'), 'utf8')).playId : null, folder: replays || '' });
  const find = path => {
    const m = /^\/(page|engine|game|wasm|replay)\/([A-Za-z0-9._-]+)$/.exec(path); if (!m) return;
    const [, folder, name] = m;
    if (folder === 'replay') return kept().some(r => r.name === name) ? join(replays, name) : undefined;
    if (folder === 'game') return ready && GAME.includes(name) ? join(game, name) : undefined;
    if (folder === 'wasm') return ready && WASM.includes(name) ? join(wasm, name) : undefined;
    return /^[a-z-]+\.(html|css|mjs)$/.test(name) ? join(here, folder, name) : undefined;
  };
  const server = createServer((ask, answer) => {
    const head = (code, kind, more) => answer.writeHead(code, { 'Content-Type': kind, 'Cache-Control': 'no-store', 'X-Content-Type-Options': 'nosniff', 'Cross-Origin-Resource-Policy': 'same-origin', ...more });
    const say = (code, body = '', kind = 'text/plain') => { head(code, kind); answer.end(body); };
    if ((ask.headers.host || '').split(':')[0] !== '127.0.0.1') return say(403);
    const path = ask.url.split('?')[0]; if (path === '/') { answer.writeHead(302, { Location: '/page/index.html' }); return answer.end(); }
    if (ask.method !== 'GET') return say(404); if (path === '/about.json') return say(200, about, KIND.json); if (path === '/replays.json') return say(200, JSON.stringify(kept()), KIND.json);
    const file = find(path); if (!file || !existsSync(file)) return say(404);
    head(200, KIND[file.split('.').pop()] || 'application/octet-stream', { 'Content-Length': statSync(file).size }); createReadStream(file).on('error', () => answer.destroy()).pipe(answer);
  });
  return new Promise((ok, no) => { server.once('error', no); server.listen(port, '127.0.0.1', () => ok({ url: `http://127.0.0.1:${server.address().port}/page/index.html`, close: () => { server.closeAllConnections(); server.close(); } })); });
}
if (import.meta.url === pathToFileURL(process.argv[1] || '').href) {
  const { values, positionals } = parseArgs({ options: { game: { type: 'string' }, wasm: { type: 'string' }, replays: { type: 'string' } }, allowPositionals: true });
  console.log((await serve(+positionals[0] || 8640, values)).url);
}
