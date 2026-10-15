/*
 * gen_home.mjs —— 生成欢迎页、首页的 DGUS 背景图和首页图标（全部从原型渲染）
 *
 * 用法：node gen_home.mjs   （生成任务文件后调用 shot.mjs）
 *
 * 输出到 DGUS 工程 image/：
 *   0~3   欢迎页 4 帧（所有语言共用，原型 #export-welcome 按 S.wIdx 画；4~15 不用）
 *   16~20 中文首页（准备前、准备后、选中 X、选中 Y、选中针数），21~25 英文，26~35 预留给第 3、4 种语言
 *   首页图标/NNN_xxx.jpg   —— 做成一个 ICL 图标库，NNN 就是图标序号
 *   图标最后是提示条，每种语言 11 个一段：中文 194~、英文 205~，216~237 预留（和 home_dgus.mjs 的 TOAST_PER_LANG 一致）
 *
 * 图标序号必须和 OS 工程 USER/home.h 里的 HI_xxx 常量一致，改了这里要同步改那边。
 */
import { writeFileSync, mkdirSync, rmSync } from 'node:fs';
import { spawnSync } from 'node:child_process';
import { dirname, join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { LANGS, langJs } from './lang.mjs';
import { PAGE } from './home_dgus.mjs';

const HERE = dirname(fileURLToPath(import.meta.url));
const OUT = resolve(HERE, '../../DGUS_PROJECT/373_DMG85480C050_DGUS_V100/image');
const ICON = '首页图标';

/* 背景图里要挖掉的动态内容（由图标 / 艺术字盖上去） */
const HIDE = `const st = document.createElement('style'); st.textContent = '.scr .pc,.scr .card .val,.scr .speed .big .num,.scr .cur,.scr .disc,.scr .tg,.scr .slot{visibility:hidden!important}'; document.head.append(st);`;
const css = s => `{ const st = document.createElement('style'); st.textContent = ${JSON.stringify(s)}; document.head.append(st); }`;

const shots = [];
const bg = (page, file, js = '') => shots.push({ page, file, js: js + HIDE });
/* 欢迎页：4 帧所有语言共用（2026-10-01 用户定稿，不放文字），页号 = PAGE.WELCOME + 帧。
 * 原型欢迎页是 SVG 画的：针上 / 下交替，钮扣按 Z 字顺序一帧缝一段红线 */
for (let k = 0; k < PAGE.WELCOME_FRAMES; k++)
  bg('welcome', `${String(PAGE.WELCOME + k).padStart(2, '0')}_欢迎页_0${k + 1}.jpg`, `P.S.wIdx = ${k}; P.render();`);
/* 首页背景：每种语言 5 页，页号 = PAGE.HOME + 语言 × 5 + 变化 */
const VARIANTS = [['home', '准备前', ''], ['home-ready', '准备后', ''], ['home', '选中X', "P.S.sel = 'xz'; P.render();"],
  ['home', '选中Y', "P.S.sel = 'yz'; P.render();"], ['home', '选中针数', "P.S.sel = 'st'; P.render();"]];
LANGS.forEach((L, l) => VARIANTS.forEach(([pg, nm, js], v) =>
  bg(pg, `${PAGE.HOME + l * PAGE.HOME_PER_LANG + v}_首页_${nm}${L.tag}.jpg`, js + langJs(l))));

let n = 0;
const icon = (page, name, js, clip) => {
  shots.push({ page, file: `${ICON}/${String(n).padStart(3, '0')}_${name}.jpg`, js, clip });
  return n++;
};
const TH = [['home', '橘'], ['home-ready', '蓝']];
const idx = {};

/* 大纽扣：13 个花型 × 2 底色。裁图时隐藏 P 号 */
idx.disc = n;
for (const [pg, t] of TH) for (let k = 0; k < 13; k++)
  icon(pg, `大纽扣_${t}_${k}`, `P.cur().shape = ${k}; P.render(); ${css('.scr .cur{visibility:hidden}')}`, [122, 243, 214, 214]);

/* P 号：P1~P23 × 2 底色。和大纽扣左上角有重叠，裁的时候保留纽扣（重叠处只有纽扣外圈和阴影，
 * 各花型一样），DGUS 里要先画大纽扣再画 P 号 */
idx.plab = n;
for (const [pg, t] of TH) for (let i = 1; i <= 23; i++)
  icon(pg, `P号_${t}_P${i}`, `P.S.slot = ${i}; P.cur().shape = 0; P.render();`, [255, 442, 77, 52]);

/* 四个开关：前加固、后加固、机头灯、扫线 × （关_橘、关_蓝、开） */
idx.tg = n;
const TG = [['tackF', '前加固', 202], ['tackB', '后加固', 278], ['led', '机头灯', 354], ['sx', '扫线', 430]];
for (const [k, nm, y] of TG) {
  icon('home', `${nm}_关_橘`, `P.S.${k} = false; P.render();`, [10, y, 100, 68]);
  icon('home-ready', `${nm}_关_蓝`, `P.S.${k} = false; P.render();`, [10, y, 100, 68]);
  icon('home', `${nm}_开`, `P.S.${k} = true; P.render();`, [10, y, 100, 68]);
}
/* 东昂机型第 3、4 个位置换成结束重针、压脚（只是入口，没有开关状态） */
idx.tgPk = n;
for (const [k, nm, y] of [['jscz', '结束重针', 354], ['yjq', '压脚', 430]])
  for (const [pg, t] of TH) icon(pg, `${nm}_${t}`, `P.S.m = 'PK'; P.render();`, [10, y, 100, 68]);

/* 快捷花样底框：3 个位置 × （橘、蓝、黄=当前花样），隐藏纽扣 */
idx.qsFrame = n;
const QX = [18, 168, 318];
for (let p = 0; p < 3; p++) {
  const hid = css('.scr .slot svg{visibility:hidden}');
  icon('home', `快捷底框${p + 1}_橘`, `P.S.slot = 9; P.render(); ${hid}`, [QX[p], 632, 144, 107]);
  icon('home-ready', `快捷底框${p + 1}_蓝`, `P.S.slot = 9; P.render(); ${hid}`, [QX[p], 632, 144, 107]);
  icon('home', `快捷底框${p + 1}_黄`, `P.S.slot = ${p + 1}; P.render(); ${hid}`, [QX[p], 632, 144, 107]);
}
/* 快捷花样纽扣：（橘、蓝、黄）× 13 花型，三个位置共用（渐变底色只随高度变，三个位置一样） */
idx.qsDisc = n;
for (const [pg, t, sel] of [['home', '橘', 9], ['home-ready', '蓝', 9], ['home', '黄', 1]])
  for (let k = 0; k < 13; k++)
    icon(pg, `快捷纽扣_${t}_${k}`, `P.pat(1).shape = ${k}; P.S.slot = ${sel}; P.render();`, [50, 635, 80, 80]);

const TOAST_CSS = css('#screen .toast{left:20px!important;top:656px!important;bottom:auto!important;transform:none!important;width:440px!important;max-width:none!important;height:88px;box-sizing:border-box;display:flex!important;align-items:center;justify-content:center;padding:0 18px!important;border-radius:0!important;background:#1b1e23!important;font-size:21px!important;font-weight:700;line-height:1.35;white-space:pre-line}');   /* pre-line：提示文字里的 \n 换行（磨合提示在"按准备键"前换行，2026-10-07 照 V0） */

/* 计件数字 0~9：80px 白底，5 个位置共用。数字实际间距 48.5，图宽取 48，相邻两位不互相压 */
idx.pc = n;
for (let d = 0; d < 10; d++)
  icon('home', `计件数字_${d}`, `P.S.piece = ${d * 11111}; P.render();`, [217, 98, 48, 96]);

/* 艺术字：每套 12 个，依次 0~9、'-'、'.'。按字形实际位置裁，宽度取整 */
const glyph = (sel, ch, cellY, cellH, setup) => `${setup} const el = document.querySelector(${JSON.stringify(sel)}); el.textContent = ${JSON.stringify(ch)};
  const r = document.createRange(); r.selectNodeContents(el); const b = r.getBoundingClientRect();
  return [Math.round(b.x), ${cellY}, Math.floor(b.width), ${cellH}];`;
const artSet = (key, nm, page, sel, cellY, cellH, setup = '') => {
  idx[key] = n;
  for (const ch of '0123456789-.')
    icon(page, `${nm}_${ch === '.' ? '点' : ch === '-' ? '负' : ch}`, glyph(sel, ch, cellY, cellH, setup));
};
artSet('artCard', '卡片数字_白', 'home', '.scr .card[data-v="yz"] .val .num', 342, 42);
artSet('artCardSel', '卡片数字_黄', 'home', '.scr .card[data-v="yz"] .val .num', 342, 42, "P.S.sel = 'yz'; P.render();");
artSet('artCardLk', '卡片数字_锁定', 'home-ready', '.scr .card[data-v="yz"] .val .num', 342, 42);
artSet('artSpeed', '速度数字', 'home', '.scr .speed .big .num', 541, 64);

/* 提示条：固定 440×88 不透明方框，位置和原型一样离底 110。放在最后，每种语言 TOAST_PER_LANG（11）个一段 */
idx.toast = n;
LANGS.forEach((L, l) => L.toasts.forEach((text, k) =>
  icon('home', `提示${L.tag || '_ZH'}_${k}`, `${TOAST_CSS} const el = document.createElement('div'); el.className = 'toast'; el.textContent = ${JSON.stringify(text)}; document.querySelector('#screen').append(el);` +
    /* 超过两行就把字号从 21 往下缩（最小 16），放得下两行为止；两行以内的提示条不变（2026-10-07 提示变长后加，照 V0） */
    ` const rg = document.createRange(); rg.selectNodeContents(el); for (let fs = 21; fs > 16 && rg.getBoundingClientRect().height > fs * 1.35 * 2 + 1; ) { fs--; el.style.setProperty('font-size', fs + 'px', 'important'); }`, [20, 656, 440, 88])));

const task = { out: OUT, shots };
/* 出图前清空首页图标目录：图标序号变了（例如 2026-10-07 提示条每种语言 6 条改成 9 条，英文提示条整体后移）以后，
 * 旧文件和新文件同号并存，home_dgus 按目录读会读到两份（make_dgus 报"已添加了具有相同键的项"）。照 V0 加 */
rmSync(join(OUT, ICON), { recursive: true, force: true });
mkdirSync(join(HERE, 'work'), { recursive: true });
const tf = join(HERE, 'work', 'home_task.json');
writeFileSync(tf, JSON.stringify(task, null, 1));
writeFileSync(join(HERE, 'work', 'home_index.json'), JSON.stringify({ ...idx, total: n }, null, 1));
console.log('图标序号起点', idx, '共', n);
const r = spawnSync(process.execPath, [join(HERE, 'shot.mjs'), tf], { stdio: 'inherit' });
process.exit(r.status);
