/*
 * collect_text.mjs —— 收集首页以外各页面（含各区域的每种状态）里出现的中文文字，
 * 用来核对 lang.mjs 的翻译表有没有漏：node collect_text.mjs [语言序号，默认 1 英文]
 *   输出 work/ui/text_zh.json：全部中文文字（去重）
 *   输出 work/ui/text_miss.json：按该语言替换后仍含中文的文字（= 翻译表漏掉的）
 * 只读原型，不改任何素材。
 */
import { writeFileSync, readFileSync, mkdirSync, rmSync } from 'node:fs';
import { spawnSync } from 'node:child_process';
import { dirname, join } from 'node:path';
import { fileURLToPath } from 'node:url';
import { SPEC } from './ui_spec.mjs';
import { langJs, trText } from './lang.mjs';

/* 汉字 + 中文标点 + 全角符号（片假名"コ"是花样形状名，不算） */
const CJK_SRC = '[\\u4e00-\\u9fff\\u3000-\\u303f\\uff00-\\uffef]';
const CJK = new RegExp(CJK_SRC);

const HERE = dirname(fileURLToPath(import.meta.url));
const WORK = join(HERE, 'work', 'ui');
const L = Number(process.argv[2] ?? 1);
mkdirSync(WORK, { recursive: true });

const css = s => `{ const st = document.createElement('style'); st.textContent = ${JSON.stringify(s)}; document.head.append(st); }`;
const base = SPEC.parJs(SPEC.baseMachine, 0);
/* 页面里所有可见文字节点（#screen 内），含中文的才要 */
const GRAB = `[...(function*(){ const w = document.createTreeWalker(document.querySelector('#screen'), NodeFilter.SHOW_TEXT); let n; while ((n = w.nextNode())) yield n; })()]
  .filter(n => n.parentElement && n.parentElement.checkVisibility({ visibilityProperty: true })).map(n => n.data.trim()).filter(t => new RegExp(${JSON.stringify(CJK_SRC)}).test(t))`;

const evals = [];
SPEC.pages.forEach(pg => pg.variants.forEach((v, vi) => {
  /* 这一背景下要跑的状态：背景本身 + 各区域（属于这个背景的）每种状态 */
  const states = [{ js: '' }];
  for (const rg of pg.regions || []) if ((rg.vi || 0) === vi && !rg.machine) for (const st of rg.states) states.push({ js: st.js || '', hash: st.hash });
  const own = states.filter(s => !s.hash || s.hash === v.hash);
  evals.push({ page: v.hash, file: `txt_${pg.key}_${vi}.json`, js: `window.__snap(); const all = new Set(), miss = new Set();
    for (const s of ${JSON.stringify(own.map(s => s.js))}) for (const tr of [0, 1]) {
      window.__reset(); ${pg.css ? css(pg.css) : ''} ${base} ${v.js || ''} eval(s); if (tr) { ${langJs(L, true)} }
      for (const t of ${GRAB}) (tr ? miss : all).add(t);
    }
    return { all: [...all], miss: [...miss] };` });
}));
/* 提示条 */
const f = join(WORK, 'task_collect.json');
writeFileSync(f, JSON.stringify({ out: WORK, evals }));
const r = spawnSync(process.execPath, [join(HERE, 'shot.mjs'), f], { stdio: ['ignore', 'ignore', 'inherit'] });
rmSync(f);
if (r.status) process.exit(1);
const all = new Set(), miss = new Set();
for (const e of evals) { const j = JSON.parse(readFileSync(join(WORK, e.file), 'utf8')); j.all.forEach(t => all.add(t)); j.miss.forEach(t => miss.add(t)); rmSync(join(WORK, e.file)); }
/* 提示条不在原型页面上，直接按表翻译检查 */
SPEC.toast.states.forEach(t => { all.add(t); if (CJK.test(trText(L, t))) miss.add(t); });
writeFileSync(join(WORK, 'text_zh.json'), JSON.stringify([...all].sort(), null, 1));
writeFileSync(join(WORK, 'text_miss.json'), JSON.stringify([...miss].sort(), null, 1));
console.log('中文文字', all.size, '条；替换后仍含中文', miss.size, '条');
