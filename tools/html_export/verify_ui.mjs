/*
 * verify_ui.mjs —— 首页以外页面的拼图预览：node verify_ui.mjs [页key...] [--lang=语言序号]
 * 每个 DGUS 页：背景 + 每个图标区域取规格里 demo 指定的状态（默认 0）+ 字段填示例文字，
 * 左边是拼图，右边是原型同一页的截图，结果 work/ui/check_<页号>.png，用来检查图标和字段位置。
 */
import { readFileSync, writeFileSync } from 'node:fs';
import { spawnSync } from 'node:child_process';
import { dirname, join } from 'node:path';
import { fileURLToPath, pathToFileURL } from 'node:url';
import { SPEC } from './ui_spec.mjs';
import { GLYPHS } from './ui_engine.mjs';
import { LANGS, langJs } from './lang.mjs';
import { LIB } from './libs.mjs';

const HERE = dirname(fileURLToPath(import.meta.url));
const W = join(HERE, 'work', 'ui');
const L = JSON.parse(readFileSync(join(W, 'ui_layout.json'), 'utf8'));
const want = process.argv.slice(2).filter(x => !x.startsWith('--'));
const url = f => pathToFileURL(f).href;
/* 图标按 "库号:序号" 取：界面图标库和机型图标库的序号会重叠 */
const ICONS = Object.fromEntries(L.icons.map(i => [(i.lib || LIB.ui[0]) + ':' + i.id, url(i.file)]));

/* --lang=1 只看英文，默认各语言都出 */
const langArg = process.argv.find(x => x.startsWith('--lang='));
const langs = langArg ? [Number(langArg.slice(7))] : [...LANGS.keys()];
const jobs = [];
for (const pg of SPEC.pages) {
  if (want.length && !want.includes(pg.key)) continue;
  for (const l of langs) pg.variants.forEach((v, vi) => {
    const page = L.pages.find(p => p.file.replace(/^\d+_/, '') === pg.title + (v.name ? '_' + v.name : '') + LANGS[l].tag);
    const demo = {};
    for (const rg of pg.regions || []) demo[rg.name] = rg.demo ?? 0;
    const sample = {};
    for (const f of pg.fields || []) sample[f.name] = f.demo ?? '-12'.slice(0, f.n);
    jobs.push({ pg, v, l, page, demo, sample });
  });
}
/* 右边的原型截图：和出图时一样，先页面 CSS + 参数表，再换成该语言的文字 */
const shots = jobs.map((j, i) => ({ page: j.v.hash, file: `ref_${j.page.id}.png`, js: `${j.pg.css ? `{ const st = document.createElement('style'); st.textContent = ${JSON.stringify(j.pg.css)}; document.head.append(st); }` : ''} ${SPEC.parJs(SPEC.baseMachine, j.l)} ${j.v.js || ''} ${j.pg.domJs || ''} ${j.l ? langJs(j.l, true) + (j.pg.langJs || '') : ''}` }));
const evals = jobs.map(j => ({ page: 'home', file: `chk_${j.page.id}.json`, js: `
  const load = s => new Promise((ok, bad) => { const i = new Image(); i.onload = () => ok(i); i.onerror = () => bad(new Error(s)); i.src = s; });
  const ICONS = ${JSON.stringify(ICONS)}, G = ${JSON.stringify(GLYPHS)};
  const page = ${JSON.stringify(j.page)}, demo = ${JSON.stringify(j.demo)}, sample = ${JSON.stringify(j.sample)};
  const cv = document.createElement('canvas'); cv.width = 960; cv.height = 854; const g = cv.getContext('2d');
  g.drawImage(await load(${JSON.stringify(url(j.page.src))}), 0, 0);
  const fieldText = {};
  for (const c of page.controls) {
    if (c.type === 'icon') {
      const [pk, rest] = c.name.split('.');
      const m = rest.match(/^(.*?)(\\d+)(?:_(\\d+))?$/); const nm = m[1], slot = m[3];
      if (pk === 'toast') continue;
      if (slot === undefined) { const id = c.imin + (demo[nm] || 0); if (id <= c.imax) g.drawImage(await load(ICONS[(c.lib || LIB.ui[0]) + ':' + id]), c.x, c.y); }
      else {
        const key = nm + m[2]; const list = fieldText[key] || (fieldText[key] = []); list.push(c);
      }
    } else if (c.type === 'key') { g.strokeStyle = 'rgba(0,160,0,.8)'; g.lineWidth = 1; g.strokeRect(c.x1 + .5, c.y1 + .5, c.x2 - c.x1, c.y2 - c.y1); }
  }
  /* 字段：按对齐规则把示例文字放进格子 */
  for (const [key, slots] of Object.entries(fieldText)) {
    const nm = key.replace(/\\d+$/, ''), t = sample[nm] || '', n = slots.length;
    const al = slots[0].al, N = slots[0].fn; let pos = [];
    if (al === 'c') { const s0 = N - t.length; for (let k = 0; k < t.length; k++) pos.push(s0 + 2 * k); }
    else if (al === 'r') pos = t.split('').map((_, k) => n - t.length + k);
    else pos = t.split('').map((_, k) => k);
    for (let k = 0; k < t.length; k++) { const c = slots[pos[k]]; if (!c) continue; const gi = G.indexOf(t[k]); g.drawImage(await load(ICONS[(c.lib || LIB.ui[0]) + ':' + ((c.set0 ?? c.imin) + gi)]), c.x, c.y); }
  }
  g.drawImage(await load(${JSON.stringify(url(join(W, `ref_${j.page.id}.png`)))}), 480, 0);
  return cv.toDataURL('image/png');` }));
const tf = join(W, 'verify_task.json');
writeFileSync(tf, JSON.stringify({ out: W, shots, evals }));
const r = spawnSync(process.execPath, [join(HERE, 'shot.mjs'), tf], { stdio: ['ignore', 'ignore', 'inherit'] });
if (r.status) process.exit(r.status);
for (const j of jobs) {
  const d = JSON.parse(readFileSync(join(W, `chk_${j.page.id}.json`), 'utf8'));
  writeFileSync(join(W, `check_${j.page.id}.png`), Buffer.from(d.split(',')[1], 'base64'));
  console.log('check', j.page.id, j.page.file);
}
