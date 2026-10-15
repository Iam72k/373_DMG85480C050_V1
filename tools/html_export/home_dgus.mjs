/*
 * home_dgus.mjs —— 欢迎页 + 首页的 DGUS 布局（唯一来源）
 *
 * 用法：node home_dgus.mjs   → 写 work/layout.json
 *   make_dgus.exe 用它写 DGUS 页面文件（TFT/*.tft、DWprj.hmi）
 *   pack_icl.cjs  用它打包 32-背景.icl 和各图标库（库号见 libs.mjs）
 *   verify_home.mjs 用它拼图，和原型逐像素比
 * VP、键码必须和 OS 工程 USER/vp_map.h 一致；图标序号和 USER/home.h 的 HI_xxx 一致。
 */
import { writeFileSync, readdirSync, mkdirSync, existsSync, readFileSync } from 'node:fs';
import { dirname, join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { LANG_SLOTS } from './lang.mjs';
import { LIB, RESERVED, LIB_FILE } from './libs.mjs';

const HERE = dirname(fileURLToPath(import.meta.url));
export const PRJ = resolve(HERE, '../../DGUS_PROJECT/373_DMG85480C050_DGUS_V100');
const IMG = join(PRJ, 'image');
const ICON_DIR = join(IMG, '首页图标');

/* ---- 图标序号（和 gen_home.mjs 生成顺序、home.h 的 HI_xxx 一致） ---- */
export const HI = { DISC: 0, PLAB: 26, TG: 72, TG_PK: 84, QS_FRAME: 88, QS_DISC: 97, PIECE: 136,
  ART_CARD: 146, ART_CARD_SEL: 158, ART_CARD_LK: 170, ART_SPEED: 182, TOAST: 194 };
export const TOAST_PER_LANG = 11;                /* 提示条每种语言 11 个：中文 194~204、英文 205~215、216~237 预留（2026-10-07 照 V0 加磨合提示，2026-10-14 照 V0 加寻找初始位置两条） */
HI.TOAST_END = HI.TOAST + TOAST_PER_LANG * LANG_SLOTS - 1;

/* ---- 页号：按 4 种语言分段（和 vp_map.h 一致） ----
 * 欢迎页 0~3：4 帧所有语言共用（2026-10-01 改，原来每种语言各 4 帧），4~15 不用（保留编号，首页仍从 16 开始）
 * 首页 16~35：页号 = 16 + 语言 × 5 + 变化（0 准备前 1 准备后 2 选中X 3 选中Y 4 选中针数），16~20 中文，21~25 英文，26~35 预留
 * 以后的页面从 36 开始 */
export const PAGE = { WELCOME: 0, WELCOME_FRAMES: 4, HOME: 16, HOME_PER_LANG: 5, NEXT: 36 };
const DOT = 11;                                  /* 每套数字里小数点的偏移（0~9、'-'、'.'） */

/* ---- VP / 键码（和 vp_map.h 一致） ---- */
export const VP = { KEY: 0x1000, DISC: 0x1010, PLAB: 0x1011, TG1: 0x1012, QS_FRAME1: 0x1016, QS_DISC1: 0x1019,
  PIECE1: 0x101C, TOAST: 0x1021, XZ_I: 0x1022, XZ_D: 0x1023, XZ_F: 0x1024, YZ_I: 0x1025, YZ_D: 0x1026, YZ_F: 0x1027,
  ST: 0x1028, SPEED: 0x1029, ADJ_I: 0x102A, ADJ_D: 0x102B, ADJ_F: 0x102C, ADJ_ST: 0x102D };
export const KEY = { WELCOME_SKIP: 0x0001, DK: 0x0101, PATSET: 0x0102, PIECE: 0x0103, SEL_XZ: 0x0104, SEL_YZ: 0x0105,
  SEL_ST: 0x0106, TG1: 0x0107, DEC: 0x010B, INC: 0x010C, QS1: 0x010D, READY: 0x0110, MENU: 0x0111 };

/* 变量图标：值 = 图标序号（V 和 Icon 范围取同一段，OS 直接写序号） */
const icon = (name, vp, x, y, w, h, i0, i1) => ({ type: 'icon', name, vp, x, y, w, h, vmin: i0, vmax: i1, imin: i0, imax: i1, mode: 1 });
/* 艺术字：cw = 每位宽度，align 0 左 1 右 2 居中，show0 = 显示前导 0，vtype 5 = 无符号整数 */
const art = (name, vp, x, y, cw, ch, icon0, nint, align) => ({ type: 'art', name, vp, x, y, cw, ch, icon0, nint, ndot: 0, align, show0: false, vtype: 5 });
const key = (name, code, x1, y1, x2, y2) => ({ type: 'key', name, code, x1, y1, x2, y2 });

/* ---- 首页 ---- */
const CARD_Y = [245, 342, 439];
function homeControls(v) {                       /* v：0 准备前 1 准备后 2 选中X 3 选中Y 4 选中针数 */
  const c = [];
  c.push(icon('大纽扣', VP.DISC, 122, 243, 214, 214, HI.DISC, HI.PLAB - 1));
  c.push(icon('P号', VP.PLAB, 255, 442, 77, 52, HI.PLAB, HI.TG - 1));
  [202, 278, 354, 430].forEach((y, i) => c.push(icon('开关' + (i + 1), VP.TG1 + i, 10, y, 100, 68, HI.TG, HI.QS_FRAME - 1)));
  [18, 168, 318].forEach((x, i) => c.push(icon('快捷底框' + (i + 1), VP.QS_FRAME1 + i, x, 632, 144, 107, HI.QS_FRAME, HI.QS_DISC - 1)));
  [18, 168, 318].forEach((x, i) => c.push(icon('快捷纽扣' + (i + 1), VP.QS_DISC1 + i, x + 32, 635, 80, 80, HI.QS_DISC, HI.TOAST - 1)));
  [217, 266, 314, 363, 411].forEach((x, i) => c.push(icon('计件' + (i + 1), VP.PIECE1 + i, x, 98, 48, 96, HI.PIECE, HI.PIECE + 9)));
  /* X、Y：固定"一位整数.一位小数"，三个变量图标；数字图标按当前状态从三套卡片数字里取 */
  const lo = HI.ART_CARD, hi = HI.ART_CARD_LK + DOT;
  [['X', VP.XZ_I], ['Y', VP.YZ_I]].forEach(([n, vp], k) => {
    c.push(icon(n + '整数', vp, 372, CARD_Y[k], 26, 42, lo, hi));
    c.push(icon(n + '小数点', vp + 1, 398, CARD_Y[k], 12, 42, lo, hi));
    c.push(icon(n + '小数', vp + 2, 410, CARD_Y[k], 26, 42, lo, hi));
  });
  const stSet = v === 1 ? HI.ART_CARD_LK : v === 4 ? HI.ART_CARD_SEL : HI.ART_CARD;
  c.push(art('针数', VP.ST, 378, CARD_Y[2], 26, 42, stSet, 2, 2));
  if (v <= 1) c.push(art('缝纫速度', VP.SPEED, 139, 541, 40, 64, HI.ART_SPEED, 4, 1));
  if (v === 2 || v === 3) {
    c.push(icon('调整整数', VP.ADJ_I, 188, 541, 40, 64, HI.ART_SPEED, HI.ART_SPEED + DOT));
    c.push(icon('调整小数点', VP.ADJ_D, 229, 541, 18, 64, HI.ART_SPEED, HI.ART_SPEED + DOT));
    c.push(icon('调整小数', VP.ADJ_F, 247, 541, 40, 64, HI.ART_SPEED, HI.ART_SPEED + DOT));
  }
  if (v === 4) c.push(art('调整针数', VP.ADJ_ST, 200, 541, 40, 64, HI.ART_SPEED, 2, 2));
  c.push(icon('提示条', VP.TOAST, 20, 656, 440, 88, HI.TOAST, HI.TOAST_END));   /* 最后添加：盖在最上面；取值覆盖 4 种语言 */

  c.push(key('对孔', KEY.DK, 10, 10, 235, 89));
  c.push(key('花样设置', KEY.PATSET, 244, 10, 469, 89));
  c.push(key('计件', KEY.PIECE, 10, 98, 469, 193));
  c.push(key('X卡片', KEY.SEL_XZ, 342, 208, 465, 298));
  c.push(key('Y卡片', KEY.SEL_YZ, 342, 305, 465, 395));
  c.push(key('针数卡片', KEY.SEL_ST, 342, 401, 465, 491));
  [202, 278, 354, 430].forEach((y, i) => c.push(key('开关' + (i + 1), KEY.TG1 + i, 10, y, 109, y + 67)));
  c.push(key('速度减', KEY.DEC, 10, 506, 105, 615));
  c.push(key('速度加', KEY.INC, 374, 506, 469, 615));
  [18, 168, 318].forEach((x, i) => c.push(key('快捷花样' + (i + 1), KEY.QS1 + i, x, 632, x + 143, 738)));
  c.push(key('准备', KEY.READY, 10, 755, 235, 850));
  c.push(key('菜单', KEY.MENU, 244, 755, 469, 850));
  return c;
}

/* ---- 页面表：页号 = image 里背景图文件名前的数字 ---- */
export function layout() {
  /* 只取欢迎页和首页（0~35 号）；36 号以后的页面由 gen_ui.mjs 生成，布局在 work/ui/ui_layout.json */
  const bgs = readdirSync(IMG).filter(f => /^\d+_.*\.jpg$/i.test(f) && parseInt(f, 10) < PAGE.NEXT).sort();
  const pages = bgs.map(f => {
    const id = parseInt(f, 10), file = f.replace(/\.jpg$/i, '');
    const controls = id < PAGE.HOME ? [key('跳过', KEY.WELCOME_SKIP, 0, 0, 479, 853)] : homeControls((id - PAGE.HOME) % PAGE.HOME_PER_LANG);
    return { id, file, src: join(IMG, f), controls };
  });
  const icons = readdirSync(ICON_DIR).filter(f => /\.jpg$/i.test(f)).sort()
    .map(f => ({ id: parseInt(f, 10), file: join(ICON_DIR, f) }));
  return { pages, icons };
}

if (process.argv[1] && resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  const L = layout();
  L.icons.forEach(i => i.lib = LIB.home);
  /* 首页的图标 / 艺术字控件都用首页图标库 */
  L.pages.forEach(p => p.controls.forEach(c => { if (c.type !== 'key' && c.lib === undefined) c.lib = LIB.home; }));
  /* 合并首页以外的页面（gen_ui.mjs 生成） */
  const U = join(HERE, 'work', 'ui', 'ui_layout.json');
  if (existsSync(U)) { const u = JSON.parse(readFileSync(U, 'utf8')); L.pages.push(...u.pages); L.icons.push(...u.icons); L.machineIcons = u.machineIcons; }
  /* 库号给 pack_icl.cjs、make_dgus.cs 用（它们不是 ES 模块，从这里读） */
  L.libs = LIB;
  L.libFiles = LIB_FILE;          /* 库号 → ICL 文件名（界面、机型库按语言分库） */
  L.reserved = RESERVED;          /* 固定占用的 Flash ID，pack_icl.cjs 检查图标库不能压上去 */
  mkdirSync(join(HERE, 'work'), { recursive: true });
  writeFileSync(join(HERE, 'work', 'layout.json'), JSON.stringify(L, null, 1));
  console.log('页面', L.pages.map(p => p.id + ':' + p.controls.length).join(' '), '图标', L.icons.length);
}
