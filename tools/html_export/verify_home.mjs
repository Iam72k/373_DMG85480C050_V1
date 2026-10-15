/*
 * verify_home.mjs —— 核对首页：按 work/layout.json 的 DGUS 控件 + OS 会写的变量值拼出整屏，和原型整屏截图逐像素比
 *
 * 用法：node home_dgus.mjs && node verify_home.mjs
 * osValues() 是 USER/home.c 里 refresh() 的 JS 版，两边要一起改。
 * 输出 work/verify/：ref_*.png 原型，cmp_*.png 拼出来的，diff_*.png 差异（红点 = 差得多的像素）
 */
import { readFileSync, writeFileSync, mkdirSync } from 'node:fs';
import { spawnSync } from 'node:child_process';
import { dirname, join } from 'node:path';
import { fileURLToPath, pathToFileURL } from 'node:url';
import { HI, VP, PAGE, TOAST_PER_LANG } from './home_dgus.mjs';
import { langJs } from './lang.mjs';
import { LIB } from './libs.mjs';

const HERE = dirname(fileURLToPath(import.meta.url));
const VD = join(HERE, 'work', 'verify');
mkdirSync(VD, { recursive: true });
const L = JSON.parse(readFileSync(join(HERE, 'work', 'layout.json'), 'utf8'));
const url = f => pathToFileURL(f).href;

const CASES = [
  { name: 'idle',     page: 'home',       st: { ready: 0, sel: null, slot: 1, shapes: [0, 1, 2], piece: 123, xz: 240, yz: 240, stc: 16, spd: 1600, tg: [1, 0, 1, 0] } },
  { name: 'ready',    page: 'home-ready', st: { ready: 1, sel: null, slot: 1, shapes: [0, 1, 2], piece: 123, xz: 240, yz: 240, stc: 16, spd: 1600, tg: [1, 0, 1, 0] } },
  { name: 'selX',     page: 'home',       st: { ready: 0, sel: 'xz', slot: 2, shapes: [4, 5, 6], piece: 60000, xz: 800, yz: 10, stc: 99, spd: 2400, tg: [0, 1, 0, 1] } },
  { name: 'selY',     page: 'home',       st: { ready: 0, sel: 'yz', slot: 3, shapes: [3, 9, 11], piece: 5, xz: 150, yz: 370, stc: 5, spd: 1000, tg: [1, 1, 0, 0] } },
  { name: 'selST',    page: 'home',       st: { ready: 0, sel: 'st', slot: 3, shapes: [7, 8, 9], piece: 7, xz: 330, yz: 120, stc: 8, spd: 1220, tg: [0, 0, 0, 0] } },
  { name: 'readyP17', page: 'home-ready', st: { ready: 1, sel: null, slot: 17, shapes: [10, 11, 12], piece: 45678, xz: 90, yz: 410, stc: 42, spd: 1980, tg: [1, 1, 1, 1], shape17: 12 } },
  { name: 'en_idle',  page: 'home',       st: { en: 1, ready: 0, sel: null, slot: 2, shapes: [0, 1, 2], piece: 321, xz: 240, yz: 250, stc: 16, spd: 1600, tg: [1, 0, 1, 0] } },
  { name: 'en_ready', page: 'home-ready', st: { en: 1, ready: 1, sel: null, slot: 5, shapes: [3, 4, 5], piece: 99, xz: 310, yz: 280, stc: 7, spd: 2020, tg: [0, 1, 0, 1], shape17: 4 } },
  { name: 'en_selY',  page: 'home',       st: { en: 1, ready: 0, sel: 'yz', slot: 1, shapes: [6, 7, 8], piece: 12000, xz: 100, yz: 790, stc: 30, spd: 900, tg: [1, 1, 1, 0] } },
  { name: 'en_selST', page: 'home',       st: { en: 1, ready: 0, sel: 'st', slot: 3, shapes: [9, 10, 11], piece: 0, xz: 200, yz: 200, stc: 99, spd: 1500, tg: [0, 0, 1, 1] } }
];

/* 在原型里设置状态 */
const setState = st => `
  const S = P.S; S.ready = !!${st.ready}; S.sel = ${JSON.stringify(st.sel)}; S.slot = ${st.slot};
  [${st.shapes}].forEach((k, i) => P.pat(i + 1).shape = k);
  ${st.shape17 != null ? `P.pat(${st.slot}).shape = ${st.shape17};` : ''}
  const p = P.cur(); p.xz = ${st.xz}; p.yz = ${st.yz}; p.st = ${st.stc}; p.spd = ${st.spd}; S.piece = ${st.piece};
  [S.tackF, S.tackB, S.led, S.sx] = [${st.tg}].map(Boolean); P.render();
  ${langJs(st.en ? 1 : 0)}`;

/* home.c refresh() 的 JS 版：返回 { 页号, VP → 值 } */
function osValues(st) {
  const th = st.ready ? 1 : 0, v = {};
  const lang = st.en ? 1 : 0;
  const page = PAGE.HOME + lang * PAGE.HOME_PER_LANG + (st.ready ? 1 : { xz: 2, yz: 3, st: 4 }[st.sel] || 0);
  const shape = i => (i > 3 ? st.shape17 : st.shapes[i - 1]);     /* shape17：P4 以后当前花样的花型 */
  v[VP.DISC] = HI.DISC + th * 13 + shape(st.slot);
  v[VP.PLAB] = HI.PLAB + th * 23 + st.slot - 1;
  st.tg.forEach((on, t) => v[VP.TG1 + t] = HI.TG + t * 3 + (on ? 2 : th));
  for (let q = 0; q < 3; q++) { const s = st.slot === q + 1 ? 2 : th;
    v[VP.QS_FRAME1 + q] = HI.QS_FRAME + q * 3 + s; v[VP.QS_DISC1 + q] = HI.QS_DISC + s * 13 + st.shapes[q]; }
  String(st.piece).padStart(5, '0').split('').forEach((d, i) => v[VP.PIECE1 + i] = HI.PIECE + +d);
  const cset = k => st.ready ? HI.ART_CARD_LK : st.sel === k ? HI.ART_CARD_SEL : HI.ART_CARD;
  const dec = (base, vp, z) => { const x = Math.floor(z / 10); v[vp] = base + Math.floor(x / 10); v[vp + 1] = base + 11; v[vp + 2] = base + x % 10; };
  dec(cset('xz'), VP.XZ_I, st.xz); dec(cset('yz'), VP.YZ_I, st.yz);
  v[VP.ST] = st.stc; v[VP.SPEED] = st.spd; v[VP.ADJ_ST] = st.stc;
  if (st.sel === 'xz' || st.sel === 'yz') dec(HI.ART_SPEED, VP.ADJ_I, st[st.sel]);
  v[VP.TOAST] = 0xFFFF;
  return { page, v };
}

const task = {
  out: VD,
  shots: CASES.map(c => ({ page: c.page, file: `ref_${c.name}.png`, js: setState(c.st) })),
  evals: CASES.map(c => ({ page: 'home', file: `result_${c.name}.json`, js: `
    const PAGES = ${JSON.stringify(Object.fromEntries(L.pages.map(p => [p.id, { bg: url(p.src), controls: p.controls }])))};
    const ICONS = ${JSON.stringify(Object.fromEntries(L.icons.filter(i => (i.lib || LIB.home) === LIB.home).map(i => [i.id, url(i.file)])))};   /* 只取首页图标库，别的库序号会重叠 */
    const RUNS = ${JSON.stringify([{ name: c.name, ...osValues(c.st) }])}, VD = ${JSON.stringify(url(VD))};
    const load = src => new Promise((ok, bad) => { const im = new Image(); im.onload = () => ok(im); im.onerror = () => bad(new Error('加载失败 ' + src)); im.src = src; });
    const cache = {}; const img = async s => cache[s] || (cache[s] = await load(s));
    const px = cv => cv.getContext('2d').getImageData(0, 0, 480, 854).data;
    const res = [];
    for (const r of RUNS) {
      const pg = PAGES[r.page];
      const cv = document.createElement('canvas'); cv.width = 480; cv.height = 854; const g = cv.getContext('2d');
      g.drawImage(await img(pg.bg), 0, 0);
      for (const c of pg.controls) {                       /* 按添加顺序画，和 DGUS 一样后画的在上 */
        const val = r.v[c.vp];
        if (c.type === 'icon') {
          if (val === undefined || val < c.vmin || val > c.vmax) continue;
          g.drawImage(await img(ICONS[c.imin + val - c.vmin]), c.x, c.y);
        } else if (c.type === 'art') {
          let s = String(val); if (c.show0) s = s.padStart(c.nint, '0'); s = s.slice(-c.nint);
          const w = s.length * c.cw, box = c.nint * c.cw;
          let x = c.align === 1 ? c.x + box - w : c.align === 2 ? c.x + Math.floor((box - w) / 2) : c.x;
          for (const ch of s) { g.drawImage(await img(ICONS[c.icon0 + +ch]), x, c.y); x += c.cw; }
        }
      }
      const ref = await img(VD + '/ref_' + r.name + '.png');
      const rc = document.createElement('canvas'); rc.width = 480; rc.height = 854; rc.getContext('2d').drawImage(ref, 0, 0);
      const a = px(cv), b = px(rc);
      const dc = document.createElement('canvas'); dc.width = 480; dc.height = 854; const dg = dc.getContext('2d'); dg.globalAlpha = .35; dg.drawImage(ref, 0, 0); dg.globalAlpha = 1;
      const di = dg.getImageData(0, 0, 480, 854);
      let sum = 0, bad = 0;
      for (let p = 0; p < a.length; p += 4) {
        const d = Math.max(Math.abs(a[p] - b[p]), Math.abs(a[p + 1] - b[p + 1]), Math.abs(a[p + 2] - b[p + 2]));
        sum += d; if (d > 48) { bad++; di.data[p] = 255; di.data[p + 1] = 0; di.data[p + 2] = 0; di.data[p + 3] = 255; }
      }
      dg.putImageData(di, 0, 0);
      res.push({ name: r.name, page: r.page, mean: +(sum / (480 * 854)).toFixed(2), badPx: bad, cmp: cv.toDataURL('image/png'), diff: dc.toDataURL('image/png') });
    }
    return res;` }))
};
const tf = join(HERE, 'work', 'verify_task.json');
writeFileSync(tf, JSON.stringify(task));
const r = spawnSync(process.execPath, [join(HERE, 'shot.mjs'), tf], { stdio: ['ignore', 'ignore', 'inherit'] });
if (r.status) process.exit(r.status);
for (const x of CASES.flatMap(c => JSON.parse(readFileSync(join(VD, `result_${c.name}.json`), 'utf8')))) {
  writeFileSync(join(VD, `cmp_${x.name}.png`), Buffer.from(x.cmp.split(',')[1], 'base64'));
  writeFileSync(join(VD, `diff_${x.name}.png`), Buffer.from(x.diff.split(',')[1], 'base64'));
  console.log(`${x.name.padEnd(9)} 页 ${x.page}  平均差 ${x.mean}  明显不同的像素 ${x.badPx}`);
}
