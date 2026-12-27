// The game in a frame of its own: one frame per match, thrown away afterwards. game.mjs, on the page, calls `start` and does the rest.
import { rememberState } from './gl-state.mjs';
rememberState();
/** @param {{game: Record<string, Uint8Array>, replay: Uint8Array, hooks: object, env: object}} what the player's own game files, the match, and the calls of game.mjs */
window.start = ({ game, replay, hooks, env = {} }) => new Promise((ready, fail) => {
  const said = window.said = [], note = line => { said.push(line); if (said.length > 4000) said.splice(0, 2000); };
  window.Module = { canvas: document.getElementById('canvas'), arguments: [], locateFile: () => '../wasm/sloppi64.wasm', print: note, printErr: note, onAbort: why => fail(new Error(String(why))), ...hooks,
    preRun: [() => {
      for (const [name, data] of Object.entries(game)) FS.writeFile('/' + name, data, { canOwn: true });
      FS.writeFile('/match.ssb64r', replay); FS.mkdirTree('/home');
      const { width, height } = Module.canvas; FS.writeFile('/BattleShip.cfg.json', JSON.stringify({ Window: { Width: width, Height: height } }));
      Object.assign(Module.ENV, { SSB64_REPLAY_PLAY: '/match.ssb64r', HOME: '/home', SSB64_LOG_PATH: '/log', SDL_EMSCRIPTEN_ASYNCIFY: '0' }, env); // only port/viewer_control.cpp may sleep, not SDL after each picture
    }],
    onRuntimeInitialized() { try { const end = Module.callMain([]); end?.catch?.(fail); ready(Module); } catch (e) { fail(e); } } };
  const script = document.createElement('script'); script.src = '../wasm/sloppi64.js'; script.onerror = () => fail(new Error('The engine is missing.')); document.head.append(script);
});
window.dispatchEvent(new Event('loaded-frame'));
