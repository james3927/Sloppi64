// Chrome without a window, with a profile of its own that is deleted afterwards. Set CHROME to use another one.
import { spawn } from 'node:child_process';
import { existsSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
export const CHROME = [process.env.CHROME, 'C:/Program Files/Google/Chrome/Application/chrome.exe', '/usr/bin/google-chrome', '/usr/bin/chromium', '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome'].find(p => p && existsSync(p));
export const nap = ms => new Promise(r => setTimeout(r, ms));

export async function browser(width = 1920, height = 1080) {
  const profile = mkdtempSync(join(tmpdir(), 'sloppi-page-')), child = spawn(CHROME, ['--headless=new', '--remote-debugging-port=0', `--user-data-dir=${profile}`, '--no-first-run', '--mute-audio', 'about:blank'], { stdio: 'ignore' });
  const file = join(profile, 'DevToolsActivePort'); let port = 0;
  for (let i = 0; i < 150 && !port; i++) { await nap(100); if (existsSync(file)) port = +readFileSync(file, 'utf8').split('\n')[0]; }
  if (!port) { child.kill(); await nap(500); try { rmSync(profile, { recursive: true, force: true, maxRetries: 10, retryDelay: 200 }); } catch { /* still held */ } throw new Error('Chrome opened no port within 15 seconds'); }
  const tab = (await (await fetch(`http://127.0.0.1:${port}/json`)).json()).find(t => t.type === 'page'), socket = new WebSocket(tab.webSocketDebuggerUrl);
  await new Promise((ok, no) => { socket.onopen = ok; socket.onerror = no; });
  let id = 0; const open = new Map(), errors = [], asked = [];
  socket.onmessage = e => {
    const m = JSON.parse(e.data), p = m.params;
    if (m.id) { open.get(m.id)?.(m); open.delete(m.id); }
    else if (m.method === 'Runtime.exceptionThrown') errors.push(p.exceptionDetails.exception?.description || p.exceptionDetails.text);
    else if (m.method === 'Runtime.consoleAPICalled' && p.type === 'error') errors.push(p.args.map(a => a.description || a.value).join(' '));
    else if (m.method === 'Log.entryAdded' && p.entry.level === 'error') { if (!/favicon/.test(p.entry.url)) errors.push(`${p.entry.text} ${p.entry.url || ''}`); }
    else if (m.method === 'Network.requestWillBeSent') asked.push(p.request.url);
  };
  const call = (method, params = {}) => new Promise((ok, no) => { open.set(++id, m => m.error ? no(new Error(`${method}: ${m.error.message}`)) : ok(m.result)); socket.send(JSON.stringify({ id, method, params })); });
  for (const d of ['Page', 'Runtime', 'Log', 'Network']) await call(d + '.enable');
  const size = (w, h, mobile = false) => call('Emulation.setDeviceMetricsOverride', { width: w, height: h, deviceScaleFactor: 1, mobile });
  await size(width, height);
  const run = async body => { const r = await call('Runtime.evaluate', { expression: `(async () => { const $ = id => document.getElementById(id); ${body} })()`, awaitPromise: true, returnByValue: true, userGesture: true }); if (r.exceptionDetails) throw new Error(r.exceptionDetails.exception?.description || r.exceptionDetails.text); return r.result.value; };
  const until = async (test, what = test, ms = 8000) => { for (const stop = Date.now() + ms; Date.now() < stop; await nap(50)) if (await run(`return !!(${test})`)) return; throw new Error(`waited in vain: ${what}`); };
  const mouse = (type, x, y, down = true) => call('Input.dispatchMouseEvent', { type, x, y, button: type === 'mouseMoved' && !down ? 'none' : 'left', buttons: down ? 1 : 0, clickCount: 1 });
  return {
    errors, asked, call, size, run, until, mouse,
    async go(url) { await call('Page.navigate', { url: 'about:blank' }); await call('Page.navigate', { url }); await until('document.readyState === "complete" && $("L")'); },
    async click(selector) { const [x, y] = await run(`const r = document.querySelector(${JSON.stringify(selector)}).getBoundingClientRect(); return [r.x + r.width / 2, r.y + r.height / 2]`); await mouse('mouseMoved', x, y, false); await mouse('mousePressed', x, y); await mouse('mouseReleased', x, y, false); },
    key: k => run(`document.body.dispatchEvent(new KeyboardEvent('keydown', { key: ${JSON.stringify(k)}, bubbles: true }))`),
    async picture(file) { writeFileSync(file, Buffer.from((await call('Page.captureScreenshot', { format: 'png' })).data, 'base64')); },
    async close() { const gone = new Promise(r => child.once('exit', r)); try { await Promise.race([call('Browser.close'), nap(2000)]); } catch { /* already gone */ } await Promise.race([gone, nap(3000)]); child.kill(); try { rmSync(profile, { recursive: true, force: true, maxRetries: 10, retryDelay: 200 }); } catch { /* something still holds a file: a left folder must not fail a test */ } },
  };
}
