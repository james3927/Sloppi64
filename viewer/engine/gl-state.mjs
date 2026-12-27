// The game asks the graphics card for its own settings many times per picture. In a browser each question waits for another process, so they are
// answered here, from what was set. Questions that this doesn't know go through.
export function rememberState(P = WebGL2RenderingContext.prototype) {
  const all = new WeakMap(), of = g => { let s = all.get(g); if (!s) all.set(g, s = { value: new Map(), unit: 0x84c0, texture: new Map(), sampler: new Map(), on: new Map() }); return s; };
  const note = (name, fn) => { const real = P[name]; P[name] = function (...a) { fn(of(this), a); return real.apply(this, a); }; };
  const blend = (s, sc, dc, sa, da) => { s.value.set(0x80c9, sc); s.value.set(0x80c8, dc); s.value.set(0x80cb, sa); s.value.set(0x80ca, da); };
  note('activeTexture', (s, [unit]) => { s.unit = unit; });
  note('bindTexture', (s, [target, t]) => { if (target === 0x0de1) s.texture.set(s.unit, t); });
  note('bindSampler', (s, [unit, t]) => { s.sampler.set(0x84c0 + unit, t); });
  note('useProgram', (s, [p]) => s.value.set(0x8b8d, p));
  note('bindVertexArray', (s, [v]) => s.value.set(0x85b5, v));
  note('bindBuffer', (s, [target, b]) => { if (target === 0x8892) s.value.set(0x8894, b); });
  note('viewport', (s, a) => s.value.set(0x0ba2, new Int32Array(a)));
  note('scissor', (s, a) => s.value.set(0x0c10, new Int32Array(a)));
  note('blendFunc', (s, [a, b]) => blend(s, a, b, a, b));
  note('blendFuncSeparate', (s, a) => blend(s, ...a));
  note('blendEquation', (s, [a]) => { s.value.set(0x8009, a); s.value.set(0x883d, a); });
  note('blendEquationSeparate', (s, [a, b]) => { s.value.set(0x8009, a); s.value.set(0x883d, b); });
  note('enable', (s, [k]) => s.on.set(k, true)); note('disable', (s, [k]) => s.on.set(k, false));
  const get = P.getParameter; P.getParameter = function (k) {
    const s = of(this); if (k === 0x84e0) return s.unit;
    if (k === 0x8069 && s.texture.has(s.unit)) return s.texture.get(s.unit); if (k === 0x8919) return s.sampler.get(s.unit) || null;
    return s.value.has(k) ? s.value.get(k) : get.call(this, k); };
  const enabled = P.isEnabled; P.isEnabled = function (k) { const s = of(this); return s.on.has(k) ? s.on.get(k) : enabled.call(this, k); };
  const gone = new WeakSet(), drop = P.deleteProgram; P.deleteProgram = function (p) { if (p) gone.add(p); return drop.call(this, p); }; P.isProgram = p => !!p && !gone.has(p);
}
