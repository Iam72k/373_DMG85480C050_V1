/*
 * ui_engine.mjs —— 从原型生成 DGUS 页面的通用引擎（首页以外的所有页面）
 *
 * 每个页面在 ui_spec.mjs 里写一份规格：
 *   variants  这一页有几种背景（例如橘 / 蓝两种颜色、东昂机型另一种布局），每种背景一个 DGUS 页
 *   hide      背景里要挖掉的动态内容（CSS 选择器）
 *   regions   动态图标区域：选择器找到的每个元素放一个变量图标控件，states 列出要出图的各种状态
 *   fields    数字 / 短文字字段：每个字符一个变量图标，OS 按对齐方式决定哪几格显示。
 *             setV: [每种背景的字形名]（可选）——同一字段在不同背景用不同字形（例如橘底 / 蓝底页标题）。
 *             alt:  [字形名]（可选）——同一背景上 OS 还会临时换成这些字形（选中行黄底、关闭变淡等），
 *                   控件取值范围放宽到同时包含这几套（要求字形序号首尾相接，引擎会检查）。
 *             DGUS 控件的取值范围只认这一套字形，OS 写别的字形序号会超出范围、整格不显示，所以每种背景要配对的字形
 *   domJs     可选：每次渲染完（状态脚本之后、换语言之前）改 DOM 的脚本，量尺寸、截图标、截背景都会执行
 *             （原型每次改状态都会重画，所以包容器、固定宽度这类改动要放这里，例如参数列表把编号和名称包成一块）
 *   langJs    可选：非中文语言替换完文字后再执行的脚本（例如英文太长时缩小字号）
 *   按键      自动取原型页面里所有带 data-a 的元素（按下写键码到 VP 0x1000）
 *
 * 多语言（lang.mjs 的 LANGS，目前中文、英文）：
 *   - 背景：每种语言各一套，页号 = 组起点 + 语言 × 本组背景数 + 变体（每组按 LANG_SLOTS 种语言预留页号）
 *   - 尺寸：每种语言各量一次（英文字长，按键、字段的位置可能和中文不同）
 *   - 图标区域：自动检测里面有没有中文。有中文的区域每种语言各出一套图，排在所有中文图标后面；
 *     没有中文的（数字、形状、开关等）各语言共用中文那套
 *   - 英文页上的区域控件：V_Min / V_Max 仍是中文图标序号，Icon_Min / Icon_Max 指向英文那套图。
 *     DGUS 显示序号 = Icon_Min + (VP 值 - V_Min)，所以 OS 往 VP 写的值不分语言（IC_xxx + 状态），
 *     OS 只需要按语言算页号（ui.c 的 ui_page_no）
 *   - 字形（数字）各语言共用；全局提示条和区域一样按语言各一套
 *
 * 三步：
 *   1. 量尺寸：每种背景、每种语言在原型里渲染一次，量出区域、字段、按键的位置和字体；检测区域是否含中文
 *   2. 出图：背景图、区域图标、字形
 *   3. 写布局（work/ui_layout.json，给 make_dgus）和 C 头文件（OS 工程 USER/ui_res.h）
 */
import { writeFileSync, readFileSync, mkdirSync, existsSync, rmSync } from 'node:fs';
import { spawnSync } from 'node:child_process';
import { dirname, join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { LANG_SLOTS, LANGS, langJs, trText } from './lang.mjs';
import { LIB } from './libs.mjs';

const HERE = dirname(fileURLToPath(import.meta.url));
const PRJ = resolve(HERE, '../../DGUS_PROJECT/373_DMG85480C050_DGUS_V100');
const IMG = join(PRJ, 'image');
export const ICON_DIR_NAME = '界面图标';
/* 界面图标库、机型图标库按语言分库（库号见 libs.mjs，都在 Flash 前 16MB）：ICL_ID[语言]、MLIB_ID[语言]。
 * 数字字形和不含中文的区域只在中文库（ICL_ID[0]）里 */
export const ICL_ID = LIB.ui;
/* 机型图标库：随机型变化的图（参数行等）。三个机型各一个同名库，序号相同、内容不同，
 * 放在 DGUS_PROJECT/机型图标/<型号>/，换机型时把对应的拷进 DWIN_SET */
export const MLIB_ID = LIB.machine;
const libOf = (arr, l) => { if (arr[l] === undefined) throw new Error(`libs.mjs 里没有语言 ${l} 的图标库号`); return arr[l]; };
export const MLIB_DIR_NAME = '机型图标';
const ICON_DIR = join(IMG, ICON_DIR_NAME);
const WORK = join(HERE, 'work', 'ui');
const OS_HDR = resolve(HERE, '../../os代码/373_DMG854480C050_OS_V100/USER/ui_res.h');
const NL = LANGS.length;            /* 已出图的语言数（和 OS lang.h 的 LANG_AVAILABLE 一致） */

/* 字形：每套数字字体都按这个顺序出 21 个字符图标，OS 按字符在这里的位置取序号 */
export const GLYPHS = '0123456789-./ KSAVE°';

/* 判断"含中文"：汉字、中文标点、全角符号（花样形状名里的片假名"コ"各语言相同，不算） */
const CJK_SRC = '[\\u4e00-\\u9fff\\u3000-\\u303f\\uff00-\\uffef]';

const run = task => {
  const f = join(WORK, 'task_' + Math.random().toString(36).slice(2) + '.json');
  writeFileSync(f, JSON.stringify(task));
  const r = spawnSync(process.execPath, [join(HERE, 'shot.mjs'), f], { stdio: ['ignore', 'pipe', 'inherit'], maxBuffer: 1 << 28 });
  rmSync(f);
  if (r.status) throw new Error('shot.mjs 失败');
};
const css = s => `{ const st = document.createElement('style'); st.textContent = ${JSON.stringify(s)}; document.head.append(st); }`;
/* 元素的整数外框：左上、右下两个角各自四舍五入再算宽高，相邻元素（例如小数行高的列表行）
 * 正好首尾相接，触控区和图标不会互相压 1 像素 */
const R = 'const R = e => { const r = e.getBoundingClientRect(); const x = Math.round(r.left), y = Math.round(r.top); return [x, y, Math.round(r.right) - x, Math.round(r.bottom) - y]; };';

/* 在原型里量字段：位置、字体的上下沿（按基线 + 字形实际高度算，裁图不带上其他内容） */
const FIELD_JS = `const inkOf = el => {
  const cs = getComputedStyle(el); const c = document.createElement('canvas').getContext('2d');
  c.font = cs.fontStyle + ' ' + cs.fontWeight + ' ' + cs.fontSize + ' ' + cs.fontFamily;
  let asc = 0, desc = 0; for (const ch of ${JSON.stringify(GLYPHS)}) { const m = c.measureText(ch); asc = Math.max(asc, m.actualBoundingBoxAscent); desc = Math.max(desc, m.actualBoundingBoxDescent); }
  /* 基线 = 文字内容框的上沿 + 字体上沿高度（fontBoundingBoxAscent）。不在元素里插标记，
   * 这样元素是弹性布局（display:flex）时也准 */
  const rg = document.createRange(); rg.selectNodeContents(el); const tr = rg.getClientRects()[0] || el.getBoundingClientRect();
  const base = tr.top + c.measureText('0').fontBoundingBoxAscent;
  const r = el.getBoundingClientRect();
  return { top: Math.floor(base - asc) - 2, h: Math.ceil(asc + desc) + 4, l: r.left, r: r.right, c: (r.left + r.right) / 2 };
};`;

/* 每次渲染页面前先执行：页面自己的 CSS + 用参数表覆盖原型里的参数范围（SPEC.parJs，默认用基准机型；参数名按语言） */
let PAR_BASE = [];
const pgCss = (pg, l = 0) => (pg.css ? css(pg.css) : '') + ' ' + (PAR_BASE[l] || '');
/* 状态脚本跑完之后执行：换成语言 l 的文字，再跑页面的 langJs（中文不执行） */
const lj = (pg, l) => l ? `${langJs(l, true)} ${pg.langJs || ''}` : '';
/* 页面的 domJs（所有语言都执行，在 lj 之前） */
const dj = pg => pg.domJs || '';
const tagOf = l => LANGS[l].tag;

export function build(SPEC, opt = {}) {
  mkdirSync(WORK, { recursive: true });
  PAR_BASE = LANGS.map((_, l) => SPEC.parJs ? SPEC.parJs(SPEC.baseMachine, l) : '');
  const only = opt.only ? new Set(opt.only) : null;
  const langs = [...LANGS.keys()];

  /* ---------- 分配页号、VP、键码组 ---------- */
  let pageNo = SPEC.firstPage, vpNo = SPEC.firstVp;
  for (const pg of SPEC.pages) {
    pg.pageBase = pageNo; pageNo += pg.variants.length * LANG_SLOTS;
    pg.vpBase = vpNo; vpNo += 0x100;
  }

  /* ---------- 1. 量尺寸 ---------- */
  const evals = [];
  for (const pg of SPEC.pages) for (const l of langs) pg.variants.forEach((v, vi) => evals.push({ page: v.hash, file: `geo_${pg.key}_${vi}_${l}.json`, js: `${pgCss(pg, l)} ${v.js || ''} ${dj(pg)} ${lj(pg, l)} ${R} ${FIELD_JS}
    const q = s => [...document.querySelectorAll('#screen ' + s)];
    const out = { keys: [], regions: {}, fields: {} };
    for (const e of q('[data-a]')) { const r = e.getBoundingClientRect(); if (r.width < 2 || getComputedStyle(e).visibility === 'hidden') continue;
      out.keys.push({ a: e.dataset.a, v: e.dataset.v || '', r: R(e) }); }
    ${JSON.stringify((pg.regions || []).map(r => [r.name, r.sel]))}.forEach(([n, s]) => out.regions[n] = q(s).map(R));
    ${JSON.stringify((pg.fields || []).map(f => [f.name, f.sel]))}.forEach(([n, s]) => out.fields[n] = q(s).map(inkOf));
    return out;` }));
  /* 区域是否含中文：按中文渲染每种状态（和出图时一样执行 post），看元素里可见的文字有没有中文。
   * 有中文的区域其他语言要单独出图；机型区域（参数名）一律按语言出 */
  for (const pg of SPEC.pages) for (const rg of pg.regions || []) {
    if (rg.machine) continue;
    const rvi = rg.vi || 0, hash = pg.variants[rvi].hash;
    const sts = rg.states.filter(st => (st.hash || hash) === hash);
    evals.push({ page: hash, file: `cjk_${pg.key}_${rg.name}.json`, js: `window.__snap(); const re = new RegExp(${JSON.stringify(CJK_SRC)});
      const vis = e => { const w = document.createTreeWalker(e, NodeFilter.SHOW_TEXT); let n; while ((n = w.nextNode()))
        if (re.test(n.data) && n.parentElement.checkVisibility({ visibilityProperty: true })) return true; return false; };
      for (const [js, from, post] of ${JSON.stringify(sts.map(st => [st.js || '', st.from || 0, st.post || '']))}) {
        window.__reset(); ${pgCss(pg)} ${pg.variants[rvi].js || ''} eval(js); ${dj(pg)}
        const e = [...document.querySelectorAll('#screen ' + ${JSON.stringify(rg.sel)})][from]; if (!e) continue;
        eval(post); if (vis(e)) return true;
      }
      return false;` });
  }
  /* 字形尺寸：宿主元素里放 '0' 量宽度和上下沿 */
  for (const set of SPEC.glyphSets) evals.push({ page: set.hash, file: `set_${set.name}.json`, js: `${set.css ? css(set.css) : ''} ${set.js || ''} ${FIELD_JS}
    const el = document.querySelector('#screen ' + ${JSON.stringify(set.sel)}); el.textContent = '0';
    const rg = document.createRange(); rg.selectNodeContents(el); const w = rg.getBoundingClientRect().width;
    return { w: Math.round(w), ...inkOf(el) };` });
  if (!opt.skipGeo) run({ out: WORK, evals });
  const setGeo = {};
  const rd = f => JSON.parse(readFileSync(join(WORK, f), 'utf8'));
  for (const pg of SPEC.pages) {
    pg.geo = langs.map(l => pg.variants.map((v, vi) => rd(`geo_${pg.key}_${vi}_${l}.json`)));   /* pg.geo[语言][背景] */
    for (const rg of pg.regions || []) rg.lang = rg.machine ? true : rd(`cjk_${pg.key}_${rg.name}.json`);
  }
  for (const set of SPEC.glyphSets) setGeo[set.name] = rd(`set_${set.name}.json`);

  /* ---------- 2. 出图 ---------- */
  const shots = [], icons = [];
  /* lib：放进哪个图标库（语言 l 的图放 ICL_ID[l]）；序号在所有语言里连续编，不因分库重排 */
  const icon = (hash, name, js, clip, l = 0) => { const id = icons.length; const file = `${String(id).padStart(4, '0')}_${name}.jpg`;
    icons.push({ id, file: join(ICON_DIR, file), lib: libOf(ICL_ID, l) }); shots.push({ page: hash, file: `${ICON_DIR_NAME}/${file}`, js, clip }); return id; };
  /* idx.regions[语言][页.区域] = 该语言那套图的起始序号（不含中文的区域其他语言指向中文那套） */
  const idx = { sets: {}, regions: langs.map(() => ({})), toast: [] };
  /* 机型图标：每个机型一个列表，同一序号在各机型里是同一个东西 */
  const mIcons = Object.fromEntries((SPEC.machines || []).map(m => [m.model, []]));
  let mCount = 0;
  const mdir = m => join(IMG, MLIB_DIR_NAME, m.model);
  const regSize = (pg, rg, l) => pg.geo[l][rg.vi || 0].regions[rg.name][0];

  /* 字形 */
  for (const set of SPEC.glyphSets) {
    const g = setGeo[set.name]; idx.sets[set.name] = icons.length;
    for (const ch of GLYPHS) icon(set.hash, `字_${set.name}_${'0123456789'.includes(ch) ? ch : { '-': '负', '.': '点', '/': '斜', ' ': '空', '°': '度' }[ch] || ch}`,
      `${set.css ? css(set.css) : ''} ${set.js || ''} const el = document.querySelector('#screen ' + ${JSON.stringify(set.sel)});
       /* 空格：文字框宽度是 0，按它定位会截到元素外面（2026-09-30 版本信息页数字中间出现橘色块）。
        * 改成放一个透明的 '0'，截到的就是字框里的底色 */
       ${ch === ' ' ? "el.textContent = '0'; el.style.setProperty('color', 'transparent', 'important'); el.style.setProperty('-webkit-text-fill-color', 'transparent', 'important');" : `el.textContent = ${JSON.stringify(ch)};`}
       const rg = document.createRange(); rg.selectNodeContents(el); const b = rg.getBoundingClientRect();
       return [Math.round(b.x + b.width / 2 - ${g.w} / 2), ${g.top}, ${g.w}, ${g.h}];`);
  }
  /* 一个区域在语言 l 下的全部状态图：先中文（l = 0）排完，其他语言排在后面 */
  const regionShots = (pg, rg, l) => {
    const key = pg.key + '.' + rg.name, rvi = rg.vi || 0, sz = regSize(pg, rg, l);
    if (!sz) throw new Error(`区域 ${key} 在第 ${rvi} 种背景（语言 ${l}）里没找到元素`);
    if (!sz[2] || !sz[3]) throw new Error(`区域 ${key} 量出来宽或高是 0（${sz}），检查选择器或给它加固定宽度`);
    const js = (st, par) => `${par} ${pg.variants[rvi].js || ''} ${st.js || ''} ${dj(pg)} ${lj(pg, l)} ${R}
      const e = [...document.querySelectorAll('#screen ' + ${JSON.stringify(rg.sel)})][${st.from || 0}]; if (!e) throw new Error('找不到 ${key} 第 ${st.from || 0} 个');
      ${st.post || ''} const r = R(e); return [r[0], r[1], ${sz[2]}, ${sz[3]}];`;
    if (rg.machine) {
      /* 机型区域：每个机型用自己的参数表各出一套，文件名、序号都一样 */
      idx.regions[l][key] = mCount;
      for (const m of SPEC.machines) rg.states.forEach((st, si) => {
        const id = mCount + si, file = `${String(id).padStart(4, '0')}_${pg.key}_${rg.name}_${st.label ?? si}${tagOf(l)}.jpg`;
        mIcons[m.model].push({ id, file: join(mdir(m), file), lib: libOf(MLIB_ID, l) });
        shots.push({ page: st.hash || pg.variants[rvi].hash, file: `${MLIB_DIR_NAME}/${m.model}/${file}`,
          js: js(st, `${pg.css ? css(pg.css) : ''} ${SPEC.parJs(m.key, l)}`) });
      });
      mCount += rg.states.length;
      return;
    }
    idx.regions[l][key] = icons.length;
    rg.states.forEach((st, si) => icon(st.hash || pg.variants[rvi].hash, `${pg.key}_${rg.name}_${st.label ?? si}${tagOf(l)}`, js(st, pgCss(pg, l)), undefined, l));
  };
  /* 全局提示条：所有页面同一位置、同一套图（和首页提示条一样的样式），文字按语言翻译 */
  const toastShots = l => { idx.toast[l] = icons.length; SPEC.toast.states.forEach((t, i) => {
    const s = trText(l, t); if (l && new RegExp(CJK_SRC).test(s)) throw new Error(`提示条「${t}」没有翻译，在 lang.mjs 里补`);
    icon('home', `提示_${i}${tagOf(l)}`, SPEC.toast.js(s), SPEC.toast.rect, l); }); };

  for (const pg of SPEC.pages) for (const rg of pg.regions || []) regionShots(pg, rg, 0);
  if (SPEC.toast) toastShots(0);
  /* 其他语言：只有含中文的区域单独出图 */
  for (const l of langs.slice(1)) {
    for (const pg of SPEC.pages) for (const rg of pg.regions || []) {
      if (rg.lang) regionShots(pg, rg, l); else idx.regions[l][pg.key + '.' + rg.name] = idx.regions[0][pg.key + '.' + rg.name];
    }
    if (SPEC.toast) toastShots(l);
  }

  /* 背景：每种语言各一套 */
  const bgs = [];
  for (const pg of SPEC.pages) for (const l of langs) pg.variants.forEach((v, vi) => {
    const id = pg.pageBase + l * pg.variants.length + vi, file = `${id}_${pg.title}${v.name ? '_' + v.name : ''}${tagOf(l)}`;
    /* 只挖掉放在这种背景上的区域：vi 指定了背景的区域（例如故障页的故障名称只在普通故障页）
     * 在其他背景上不放控件，文字要留在背景里（电源关闭页的"电源关闭"） */
    const hideSel = [...(pg.hide || []), ...(pg.regions || []).filter(r => r.vi === undefined || r.vi === vi).map(r => r.sel)];
    const fieldSel = (pg.fields || []).map(f => f.sel);
    bgs.push({ id, file, pg, vi, l });
    shots.push({ page: v.hash, file: file + '.jpg', js: `${pgCss(pg, l)} ${v.js || ''} ${dj(pg)} ${lj(pg, l)} ${css(
      (hideSel.length ? hideSel.map(s => '#screen ' + s).join(',') + '{visibility:hidden!important}' : '') +
      (fieldSel.length ? fieldSel.map(s => '#screen ' + s).join(',') + '{color:transparent!important;-webkit-text-fill-color:transparent!important}' : ''))}` });
  });
  if (!opt.skipShots) {
    if (!only && existsSync(ICON_DIR)) rmSync(ICON_DIR, { recursive: true });   /* 只重出部分图时保留其他图 */
    if (!only && existsSync(join(IMG, MLIB_DIR_NAME))) rmSync(join(IMG, MLIB_DIR_NAME), { recursive: true });
    const sel = only ? shots.filter(s => [...only].some(k => s.file.includes('_' + k + '_') || s.file.includes(k))) : shots;
    /* 同一原型页面的图排在一起截，少重新加载几次 */
    const order = [...new Set(sel.map(s => s.page))];
    run({ out: IMG, shots: order.flatMap(p => sel.filter(s => s.page === p)) });
  }

  /* ---------- 3. 布局 + 头文件 ---------- */
  const pages = [];
  const hdr = [];
  const cname = s => s.replace(/[^A-Za-z0-9]+/g, '_').replace(/^_|_$/g, '').toUpperCase();
  for (const pg of SPEC.pages) {
    const G = cname(pg.key), keyMap = new Map(), nv = pg.variants.length;
    let vp = pg.vpBase;
    const vpOf = {};
    hdr.push(`\n/* ---- ${pg.title}（${pg.key}）：中文页 ${pg.pageBase}~${pg.pageBase + nv - 1}${nv > 1 ? '（' + pg.variants.map((v, i) => i + ' ' + (v.name || '默认')).join('、') + '）' : ''}，` +
      `语言 l 的页号 = PG_${G} + l × ${nv} + 变体 ---- */`);
    hdr.push(`#define PG_${G}  ${pg.pageBase}`);
    if (nv > 1) hdr.push(`#define PG_${G}_N  ${nv}`);
    /* 区域：每个元素一个 VP，同一区域在各背景里 VP 相同（按元素序号） */
    for (const rg of pg.regions || []) {
      const n = Math.max(...pg.geo[0].map(g => g.regions[rg.name].length));
      vpOf[rg.name] = vp; hdr.push(`#define VP_${G}_${cname(rg.name)}  0x${vp.toString(16).toUpperCase()}   /* 图标区域 ×${n} */`);
      hdr.push(`#define IC_${G}_${cname(rg.name)}  ${idx.regions[0][pg.key + '.' + rg.name]}   /* ${rg.machine ? '机型图标库 ' + MLIB_ID.join('/') + '；' : ''}${rg.lang ? '各语言各一套图；' : ''}状态：${rg.states.map((s, i) => i + '=' + (s.label ?? i)).join(' ')} */`);
      vp += n;
    }
    for (const f of pg.fields || []) {
      const n = Math.max(...pg.geo[0].map(g => g.fields[f.name].length));
      const slots = f.align === 'c' ? f.n * 2 - 1 : f.n;
      vpOf[f.name] = vp; hdr.push(`#define FD_${G}_${cname(f.name)}  0x${vp.toString(16).toUpperCase()}, ${f.n}, ${{ l: 0, r: 1, c: 2 }[f.align]}, ${idx.sets[f.set]}   /* 字段 ×${n}（每个 ${slots} 格，字体 ${f.set}） */`);
      vp += n * slots;
    }
    if (vp - pg.vpBase > 0x100) throw new Error(pg.key + ' VP 超过 256 个');
    for (const l of langs) pg.variants.forEach((v, vi) => {
      const g = pg.geo[l][vi], controls = [];
      for (const rg of pg.regions || []) {
        if (rg.vi !== undefined && rg.vi !== vi) continue;
        /* V_Min/V_Max：中文序号（OS 写的值）；Icon_Min/Icon_Max：本语言那套图 */
        const key = pg.key + '.' + rg.name, n = rg.states.length;
        const v0 = idx.regions[0][key], i0 = idx.regions[l][key];
        const sz = regSize(pg, rg, rg.lang ? l : 0);
        const gl = g.regions[rg.name];
        if (gl.length !== pg.geo[0][vi].regions[rg.name].length) throw new Error(`区域 ${key} 在语言 ${l} 里元素个数和中文不同`);
        gl.forEach((r, i) => controls.push({ type: 'icon', name: `${pg.key}.${rg.name}${i}`, vp: vpOf[rg.name] + i, x: r[0], y: r[1], w: sz[2], h: sz[3],
          vmin: v0, vmax: v0 + n - 1, imin: i0, imax: i0 + n - 1, mode: 1, lib: libOf(rg.machine ? MLIB_ID : ICL_ID, rg.lang ? l : 0) }));
      }
      for (const f of pg.fields || []) {
        const fs = f.setV ? f.setV[vi] : f.set;      /* 这种背景用的字形 */
        const s = setGeo[fs], slots = f.align === 'c' ? f.n * 2 - 1 : f.n, set0 = idx.sets[fs];
        /* 控件取值范围：本字形 + alt 里的字形，必须连成一段（OS 写的是绝对序号，DGUS 显示 Icon_Min + (值 - V_Min)） */
        const ranges = [fs, ...(f.alt || [])].map(n => { if (idx.sets[n] === undefined) throw new Error(pg.key + '.' + f.name + ' 的字形 ' + n + ' 不存在'); return idx.sets[n]; }).sort((p, q) => p - q);
        ranges.forEach((v, j) => { if (j && v !== ranges[j - 1] + GLYPHS.length) throw new Error(pg.key + '.' + f.name + ' 的几套字形序号不连续，不能放进同一个控件范围'); });
        const lo = ranges[0], hi = ranges[ranges.length - 1] + GLYPHS.length - 1;
        g.fields[f.name].forEach((a, i) => {
          for (let k = 0; k < slots; k++) {
            const x = f.align === 'l' ? a.l + k * s.w : f.align === 'r' ? a.r - (f.n - k) * s.w : a.c - f.n * s.w / 2 + k * s.w / 2;
            controls.push({ type: 'icon', name: `${pg.key}.${f.name}${i}_${k}`, vp: vpOf[f.name] + i * slots + k, x: Math.round(x), y: a.top, w: s.w, h: s.h,
              vmin: lo, vmax: hi, imin: lo, imax: hi, mode: 1, lib: ICL_ID[0], al: f.align, fn: f.n, set0 });
          }
        });
      }
      if (SPEC.toast) { const [x, y, w, h] = SPEC.toast.rect, n = SPEC.toast.states.length, v0 = idx.toast[0], i0 = idx.toast[l];
        controls.push({ type: 'icon', name: 'toast.toast0', vp: SPEC.toast.vp, x, y, w, h, vmin: v0, vmax: v0 + n - 1, imin: i0, imax: i0 + n - 1, mode: 1, lib: libOf(ICL_ID, l) }); }
      const ord = {};
      for (const k of g.keys) {
        if ((pg.noKeys || []).includes(k.a)) continue;
        /* keyRow：这些按键按出现顺序编号（行 0、1、2…），不用原型里的 data-v */
        const kv = (pg.keyRow || []).includes(k.a) ? String(ord[k.a] = (ord[k.a] ?? -1) + 1) : k.v;
        const id = k.a + (kv ? ':' + kv : '');
        /* 键码按中文页的出现顺序编；其他语言的页面按键相同，查同一张表 */
        if (!keyMap.has(id)) { if (l) throw new Error(`${pg.key} 语言 ${l} 多出按键 ${id}`); keyMap.set(id, (SPEC.groupOf(pg) << 8) | (keyMap.size + 1)); }
        controls.push({ type: 'key', name: id, code: keyMap.get(id), x1: k.r[0], y1: k.r[1], x2: k.r[0] + k.r[2] - 1, y2: k.r[1] + k.r[3] - 1 });
      }
      const bg = bgs.find(b => b.pg === pg && b.vi === vi && b.l === l);
      pages.push({ id: bg.id, file: bg.file, src: join(IMG, bg.file + '.jpg'), controls, lib: 'ui' });
    });
    for (const [id, code] of keyMap) hdr.push(`#define KY_${G}_${cname(id.replace(/:-/, ':M').replace(/-/g, 'M').replace('±', 'PM').replace('⌫', 'BS').replace('@', ''))}  0x${code.toString(16).toUpperCase().padStart(4, '0')}   /* ${id} */`);
  }
  const glyphHdr = Object.entries(idx.sets).map(([n, i]) => `#define GS_${cname(n)}  ${i}`);
  if (SPEC.toast) glyphHdr.push(`
/* 全局提示条（各语言各一套图，OS 写的值不分语言） */
#define VP_UI_TOAST  0x${SPEC.toast.vp.toString(16).toUpperCase()}
#define IC_UI_TOAST  ${idx.toast[0]}
` + SPEC.toast.states.map((t, i) => `#define TS_${SPEC.toast.names[i]}  ${i}   /* ${t} */`).join('\n'));
  /* icons：界面图标库 + 基准机型的机型图标（DWIN_SET 用）；machineIcons：三个机型各自的机型图标（各打一个库） */
  const base = (SPEC.machines || []).find(m => m.key === SPEC.baseMachine);
  writeFileSync(join(WORK, 'ui_layout.json'), JSON.stringify({ pages, icons: [...icons, ...(base ? mIcons[base.model] : [])], machineIcons: mIcons }, null, 1));
  const H = `#ifndef __UI_RES_H__
#define __UI_RES_H__

/*
 * ============================================================================
 * ui_res.h —— 界面资源编号（由 tools/html_export/gen_ui.mjs 自动生成，不要手改）
 * ============================================================================
 * PG_xxx   页号（中文）；每页组按 ${LANG_SLOTS} 种语言预留，页号 = PG_xxx + 语言 × 本组页数 + 变体（ui.c 的 ui_page_no）
 * VP_xxx   图标区域的 VP（同一区域有多个元素时依次 +1），值 = IC_xxx + 状态序号。
 *          各语言写同一个值：英文页的图标控件把这个值映射到英文那套图（DGUS 的 V_Min / Icon_Min）
 * FD_xxx   字段：VP, 最多字符数, 对齐(0 左 1 右 2 居中), 字形起始序号 —— 交给 ui.c 的 fd_text / fd_num
 * KY_xxx   按键码（写入 VP_KEY），各语言相同
 * GS_xxx   字形套的起始序号，字符顺序见 GLYPHS（各语言共用）
 * 图标库：界面 ${ICL_ID.join('/')}、机型 ${MLIB_ID.join('/')}（按语言分库，见 tools/html_export/libs.mjs）；已出图的语言 ${NL} 种（${LANGS.map(x => x.code).join(' / ')}）
 * ============================================================================
 */

#define UI_GLYPHS  ${JSON.stringify(GLYPHS)}
${glyphHdr.join('\n')}
${hdr.join('\n')}

#endif
`;
  writeFileSync(join(WORK, 'ui_res.h'), H);
  return { pages, icons, header: H, osHeader: OS_HDR };
}
