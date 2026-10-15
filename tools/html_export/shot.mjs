/*
 * shot.mjs —— 从 UI素材/界面跳转原型.html 渲染截图，给 DGUS 做背景图和图标
 *
 * 用法：node shot.mjs <任务.json>
 * 任务文件：
 * {
 *   "out": "输出目录",
 *   "shots": [
 *     { "page": "home",          // 同原型 #export-<页面>，"-ready" 结尾表示准备后
 *       "js":   "可选：截图前在页面里执行的脚本，可用 window.__P 访问原型内部",
 *       "file": "输出文件名.png",
 *       "clip": [x, y, w, h]      // 可选：只截这一块（屏幕坐标），不写截整屏 480×854
 *     }, ...
 *   ]
 * }
 * 不依赖任何 npm 包：直接启动本机 Chrome 无头模式，用 Node 自带的 WebSocket 走 CDP。
 */
import { spawn } from 'node:child_process';
import { readFileSync, writeFileSync, mkdirSync, existsSync } from 'node:fs';
import { join, dirname, resolve } from 'node:path';
import { tmpdir } from 'node:os';
import { fileURLToPath, pathToFileURL } from 'node:url';

const HERE = dirname(fileURLToPath(import.meta.url));
const SRC = resolve(HERE, '../../UI素材/界面跳转原型.html');
const CHROME = ['C:/Program Files/Google/Chrome/Application/chrome.exe',
                'C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe'].find(existsSync);
const PORT = 9333;

/* 原型的脚本包在一个立即执行函数里，外面拿不到状态。
 * 复制一份，在函数末尾把内部对象挂到 window.__P 上，原文件不动 */
function patchedHtml(){
  let s = readFileSync(SRC, 'utf8');
  const tail = s.lastIndexOf('})();');
  s = s.slice(0, tail) +
    'window.__P = {S, PAR, PAGES, SH, A, onAct, render, open, cur, pat, get stack(){return stack}, set stack(v){stack = v}, get curId(){return curId}, set curId(v){curId = v}};\n' +
    /* 快照：同一页连续截图时，每张图前恢复成刚加载时的状态（不用重新加载页面） */
    'window.__snap = () => { window.__S0 = JSON.stringify(S); window.__PAR0 = JSON.stringify(Object.values(PAR).map(p => [p.no, p.v, p.ma])); window.__ST0 = JSON.stringify([stack, curId]); window.__HEAD0 = document.head.children.length; };\n' +
    'window.__reset = () => { const h = document.head; while (h.children.length > window.__HEAD0) h.lastElementChild.remove(); document.querySelectorAll("#screen .toast").forEach(e => e.remove());\n' +
    '  for (const k of Object.keys(S)) delete S[k]; Object.assign(S, JSON.parse(window.__S0)); for (const [no, v, ma] of JSON.parse(window.__PAR0)) { PAR[no].v = v; PAR[no].ma = ma; }\n' +
    '  const [st, c] = JSON.parse(window.__ST0); stack = st; curId = c; render(); };\n' +
    s.slice(tail);
  const f = join(tmpdir(), 'proto_patched.html');
  writeFileSync(f, s);
  return pathToFileURL(f).href;
}

const sleep = ms => new Promise(r => setTimeout(r, ms));

async function main(){
  const task = JSON.parse(readFileSync(process.argv[2], 'utf8'));
  const out = resolve(dirname(process.argv[2]), task.out || '.');
  mkdirSync(out, { recursive: true });
  const url = patchedHtml();

  const prof = join(tmpdir(), 'proto_shot_profile');
  const ch = spawn(CHROME, ['--headless=new', `--remote-debugging-port=${PORT}`, `--user-data-dir=${prof}`,
    '--window-size=480,854', '--allow-file-access-from-files', '--hide-scrollbars', '--force-device-scale-factor=1', '--disable-gpu', 'about:blank'],
    { stdio: 'ignore' });

  let ws;
  try {
    let tabs;
    for (let i = 0; i < 50; i++) {
      try { tabs = await (await fetch(`http://127.0.0.1:${PORT}/json`)).json(); if (tabs.find(t => t.type === 'page')) break; } catch {}
      await sleep(200);
    }
    ws = new WebSocket(tabs.find(t => t.type === 'page').webSocketDebuggerUrl);
    await new Promise((ok, bad) => { ws.onopen = ok; ws.onerror = bad; });
    let id = 0; const wait = new Map();
    ws.onmessage = e => { const m = JSON.parse(e.data); if (m.id && wait.has(m.id)) { wait.get(m.id)(m); wait.delete(m.id); } };
    /* 每条命令最多等 60 秒，Chrome 卡死或崩溃时报错退出，不会一直挂着 */
    const cdp = (method, params = {}) => new Promise((ok, bad) => { const i = ++id;
      const t = setTimeout(() => { wait.delete(i); bad(new Error('CDP 超时: ' + method)); }, 60000);
      wait.set(i, m => { clearTimeout(t); ok(m); }); ws.send(JSON.stringify({ id: i, method, params })); });
    const evalJs = async expr => {
      const r = await cdp('Runtime.evaluate', { expression: expr, awaitPromise: true, returnByValue: true });
      if (r.result?.exceptionDetails) throw new Error('页面脚本出错：' + JSON.stringify(r.result.exceptionDetails.exception?.description || r.result.exceptionDetails));
      return r.result?.result?.value;
    };

    await cdp('Emulation.setDeviceMetricsOverride', { width: 480, height: 854, deviceScaleFactor: 1, mobile: false });
    let loaded = null;
    for (const s of task.shots || []) {
      /* 换页面时才重新加载；同一页面连续截图时恢复初始状态即可 */
      if (loaded !== s.page) {
        await cdp('Page.navigate', { url: url + '#export-' + s.page });
        await sleep(150);
        await cdp('Page.reload', { ignoreCache: true });
        for (let i = 0; i < 200 && !(await evalJs('!!window.__P && document.readyState === "complete"')); i++) await sleep(100);
        await evalJs('document.fonts.ready.then(() => 1)');
        await evalJs('window.__snap()');
        loaded = s.page;
      } else await evalJs('window.__reset()');
      /* 脚本返回 [x,y,w,h] 时用它当截取区域（用于按实际字形位置裁图） */
      const ret = s.js ? await evalJs(`(async () => { const P = window.__P; ${s.js} })()`) : null;
      await sleep(30);
      const c = Array.isArray(ret) && ret.length === 4 ? ret : s.clip;
      const clip = c ? { x: c[0], y: c[1], width: c[2], height: c[3], scale: 1 }
                     : { x: 0, y: 0, width: 480, height: 854, scale: 1 };
      /* .jpg 输出 JPEG（质量 100，DGUS 背景和图标库都用 JPG），其余 PNG */
      const jpg = /\.jpe?g$/i.test(s.file);
      const r = await cdp('Page.captureScreenshot', { format: jpg ? 'jpeg' : 'png', ...(jpg ? { quality: 100 } : {}), clip, captureBeyondViewport: false });
      mkdirSync(dirname(join(out, s.file)), { recursive: true });
      writeFileSync(join(out, s.file), Buffer.from(r.result.data, 'base64'));
      console.log('ok', s.file);
    }
    /* 可选：在页面里跑脚本取数据（坐标、尺寸），结果写 JSON。
     * "evals": [{ "page": "home", "js": "...; return 值", "file": "x.json" }] */
    for (const e of task.evals || []) {
      await cdp('Page.navigate', { url: url + '#export-' + e.page });
      await sleep(150); await cdp('Page.reload', { ignoreCache: true });
      for (let i = 0; i < 200 && !(await evalJs('!!window.__P && document.readyState === "complete"')); i++) await sleep(100);
      await evalJs('document.fonts.ready.then(() => 1)');
      const v = await evalJs(`(async () => { const P = window.__P; ${e.js} })().then(v => JSON.stringify(v))`);
      writeFileSync(join(out, e.file), v);
      console.log('eval', e.file, v.length > 2000 ? v.slice(0, 2000) + '…' : v);
    }
    /* 可选：打印元素位置，方便定 DGUS 控件坐标 */
    if (task.measure) {
      await cdp('Page.navigate', { url: url + '#export-' + task.measure.page });
      await sleep(150); await cdp('Page.reload', {});
      for (let i = 0; i < 200 && !(await evalJs('!!window.__P')); i++) await sleep(100);
      if (task.measure.js) await evalJs(`(async () => { const P = window.__P; ${task.measure.js} })()`);
      const v = await evalJs(`JSON.stringify([...document.querySelectorAll(${JSON.stringify(task.measure.sel)})].map(e => { const r = e.getBoundingClientRect(); return [e.className && e.className.baseVal !== undefined ? e.className.baseVal : e.className, e.dataset.a || '', e.dataset.v || '', Math.round(r.x), Math.round(r.y), Math.round(r.width), Math.round(r.height)]; }))`);
      writeFileSync(join(out, 'measure.json'), v);
      console.log('measure', v);
    }
  } finally {
    try { ws?.close(); } catch {}
    ch.kill();
  }
}
main().catch(e => { console.error(e); process.exit(1); });
