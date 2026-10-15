/*
 * ui_spec.mjs —— 首页以外各页面的 DGUS 规格（给 ui_engine.mjs 用）
 *
 * 写法见 ui_engine.mjs 开头。原型页面的 hash 就是 #export-<hash>，"-ready" 结尾是准备后（蓝色）。
 * 页号从 36 开始按顺序分配，每页组按 4 种语言预留；VP 每组 256 个，从 0x1100 开始。
 * 改完运行 node gen_ui.mjs，会同时更新 OS 工程的 USER/ui_res.h。
 */
import { loadParams, levelLists, rangeText, paramName, MACHINE } from './params.mjs';

const range = n => Array.from({ length: n }, (_, i) => i);
const PARAMS = loadParams(), LISTS = levelLists(PARAMS);
/* 参数行图：参数号 1~270 每个一张，序号 = 参数号 - 1（三个机型序号一样、内容按各自参数表），最后一张是空行 */
export const ROW_PARAMS = range(270).map(i => i + 1);

/* 三个机型：key 和 params.mjs / 环境变量 MACHINE 一致，model 是机型图标库的文件夹名 */
const MACHINES = [{ key: '373', model: 'A565' }, { key: 'PK', model: 'A608' }, { key: 'NW', model: 'A622' }];

/*
 * 用机型 m 的参数表覆盖原型里的参数：window.__ROWDEF[n] = 名称、最小、最大、单位说明（参数列表行图用），
 * 原型 PAR 里已有的参数把最小 / 最大改成参数表的值（加固缝、计件、系统设置、原点等页上的 "Pxxx · 最小 ~ 最大" 用）
 */
const parJs = (m, lang = 0) => {
  const def = {};
  for (const p of loadParams(m)) {
    /* lang：0 中文、1 英文（参数表英文列）；原型页面上其他参数名走 lang.mjs 的翻译表 */
    const r = rangeText(p, lang), u = r.includes(' · ') ? r.slice(r.indexOf(' · ') + 3) : '';
    def[p.no] = { n: paramName(p, lang), mi: p.min, ma: p.max, u };
  }
  return `window.__ROWDEF = ${JSON.stringify(def)}; for (const n in __ROWDEF) if (P.PAR[n]) { P.PAR[n].mi = __ROWDEF[n].mi; P.PAR[n].ma = __ROWDEF[n].ma; } P.render();`;
};
export { LISTS, PARAMS };
/* 故障码（和原型 ERR 表一致），每个出一张故障名称图 */
export const ERR_CODES = [1, 2, 4, 5, 7, 12, 27, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57];
/* 计件页 "目标 60000"：把数字包进 span，数字单独做字段 */
const WRAP_TGT = "{ const t = [...document.querySelectorAll('#screen .lab')].find(e => e.textContent.startsWith('目标')); if (t && !t.querySelector('.tgtv')) t.innerHTML = '目标 <span class=\"tgtv\">' + t.textContent.slice(3) + '</span>'; }";
/* 全局提示条的样式：和首页提示条一样 */
const TOAST_CSS = '#screen .toast{left:20px!important;top:656px!important;bottom:auto!important;transform:none!important;width:440px!important;max-width:none!important;height:88px;box-sizing:border-box;display:flex!important;align-items:center;justify-content:center;padding:0 18px!important;border-radius:0!important;background:#1b1e23!important;font-size:21px!important;font-weight:700;line-height:1.35}';
const TH = [['', '橘'], ['-ready', '蓝']];        /* 跟随准备状态的页面：两种颜色各一页 */
/* 功能菜单跳转格能放的功能，顺序必须和原型 MENU_FN、OS pg_sys.c 的 MF_xxx（1 起）一致；新功能只能加在最后，
 * 加了以后原型 MENU_FN 补上标题 / 图标 / 说明，再填进某个机型的 MENU_CFG（出图要靠它找到这个格子） */
const MENU_FN = ['p1', '@p2', '@p3', 'piece', 'tack', 'sys', 'e:112', 'ver', 'dbg', 'reset', 'mon'];
const slotOf = n => `P.S.slot = ${n}; P.render();`;
/* 非中文语言（英文字长）：文字放不下时改成单行并缩小字号，最小 min 像素。给规格里的 langJs 用 */
/* 文字最多 lines 行（可以换行），超过就缩小字号，最小 min 像素。行高固定 lh 倍字号。
 * 行数 = 实际高度 / 行高 四舍五入（直接和 lines × 行高比会因为字形上下沿多出 1~2 像素而一直缩成一行） */
const FIT_LINES = (sel, lines, min = 14, lh = 1.15) => `document.querySelectorAll(${JSON.stringify('#screen ' + sel)}).forEach(t => {
  t.style.setProperty('white-space', 'normal', 'important'); t.style.setProperty('line-height', '${lh}', 'important'); t.style.overflowWrap = 'anywhere';
  let f = parseFloat(getComputedStyle(t).fontSize); while (Math.round(t.scrollHeight / (f * ${lh})) > ${lines} && f > ${min}) t.style.setProperty('font-size', (--f) + 'px', 'important'); });`;
/* 字号用 setProperty(..., 'important')：原型 CSS 里不少字号带 !important，普通行内样式压不住 */
const FIT = (sel, min = 15) => `document.querySelectorAll(${JSON.stringify('#screen ' + sel)}).forEach(t => { t.style.whiteSpace = 'nowrap'; t.style.overflow = 'hidden';
  let f = parseFloat(getComputedStyle(t).fontSize); while (t.scrollWidth > t.clientWidth + 0.5 && f > ${min}) t.style.setProperty('font-size', (--f) + 'px', 'important'); });`;
/* 和 FIT 一样，但不改元素自己的 style（元素是用 [style*=...] 选出来的，改了 style 属性区域就找不到了）：
 * 把内容包进一个不换行的 span，缩 span 的字号 */
const FIT_IN = (sel, min = 15) => `document.querySelectorAll(${JSON.stringify('#screen ' + sel)}).forEach(t => {
  let s = t.querySelector(':scope > .fitin'); if (!s) { s = document.createElement('span'); s.className = 'fitin'; s.style.whiteSpace = 'nowrap'; while (t.firstChild) s.append(t.firstChild); t.append(s); }
  let f = parseFloat(getComputedStyle(s).fontSize); while (s.getBoundingClientRect().width > t.clientWidth - 2 && f > ${min}) s.style.fontSize = (--f) + 'px'; });`;
/* 非中文语言：把 sel 的字号固定成 px（行里有加减键时，文字缩小才放得下，FIT 量不出可用宽度） */
const SIZE = (sel, px) => `document.querySelectorAll(${JSON.stringify('#screen ' + sel)}).forEach(t => t.style.setProperty('font-size', '${px}px', 'important'));`;
/* 裁"外框"状态时把里面的动态内容藏起来 */
const hideIn = sel => `e.querySelectorAll(${JSON.stringify(sel)}).forEach(x => x.style.visibility = 'hidden');`;

export const SPEC = {
  machines: MACHINES,
  baseMachine: MACHINE,          /* 其他图（背景、界面图标）按这个机型的参数表出；三个机型这些页上的范围文字相同。
                                  * 不相同的区域要标 machine: true（参数列表行、原点设置参数名、加固缝针数行——东昂 K111/K112 是 0~4） */
  parJs,
  firstPage: 36,
  firstVp: 0x1100,
  toast: { vp: 0x10F0, rect: [20, 656, 440, 88],
    names: ['PIECE_READY', 'PARAM_UNREADY', 'TACKF_OFF', 'TACKB_OFF', 'SAVED', 'PATT_SAVED', 'RESET_DONE', 'TRIGGERED', 'DK', 'COMM_FAIL', 'PC_DEC_ONLY', 'DBG_UNREADY', 'RESET_UNREADY', 'AGING_UNREADY', 'AGING_BUSY', 'RUN_BUSY', 'HOME_FAIL'],   /* names 和 states 一一对应；OS 用生成的 TS_ 宏，增删、调顺序后重新出图并编译即可 */
    states: ['请先准备再进入计件设置', '请先取消准备再进入参数设置', '请先开启前加固缝', '请先开启后加固缝', '已保存', '花样已保存', '已恢复出厂', '已触发', '压脚 / 对孔', '通讯故障需重新上电', '当前设置只能减计件', '请先取消准备再进入系统调试', '请先取消准备再恢复出厂', '请准备后再进行磨合', '磨合运行中，无效动作', '主控运行中，面板部分功能锁定', '机器未在初始位置，请重新上电'],
    js: t => `{ const st = document.createElement('style'); st.textContent = ${JSON.stringify(TOAST_CSS)}; document.head.append(st); } const el = document.createElement('div'); el.className = 'toast'; el.textContent = ${JSON.stringify(t)}; document.querySelector('#screen').append(el);` },
  groupOf: pg => SPEC.pages.indexOf(pg) + 2,       /* 键码高字节：1 是首页，从 2 开始 */

  glyphSets: [
    { name: 'e44', hash: 'edit', sel: '.rnd[data-a="pspd"] + .v' },                                /* 花样编辑步进值 */
    { name: 'dk46w', hash: 'dk', js: 'P.S.dkSel = 1; P.render();', sel: '.gl.tap[data-a="dksel"] .num' },   /* 对孔卡片白底 */
    /* 对孔卡片选中黄底。选中卡片有 3px 红色描边（原型 outline），数字离卡片左边只有 10px；
     * 字形按字中心截 29px 宽，"点"很窄，单独渲染时截图左边会越过描边截到卡片外的橘色底
     * （2026-10-09 V0 用户发现选中 X / Y 尺寸缩放时小数点左边有红线，V1 照 V0 开发记录 11.5 同步）。
     * 截字形时把数字往右挪 16px，只改水平位置，上下不动（底部那条红色描边和屏上背景对得上，要保留） */
    { name: 'dk46y', hash: 'dk', sel: '.gl.tap[data-a="dksel"] .num', css: '#screen .pg .gl.tap[data-a="dksel"] .num{padding-left:16px!important}' },
    { name: 'dk60', hash: 'dk', sel: '.gl:last-child > div > .num' },                             /* 对孔调整值 */
    /* 参数列表 / 参数修改 */
    { name: 'pl34', hash: 'p1', sel: '.li .end .num' },                                             /* 参数行的值 */
    { name: 'pl28', hash: 'p1', sel: '.foot .num' },                                                /* 页码 "1 / 3" */
    { name: 'hdrO', hash: 'e_1', sel: '.sb .ttl' },                                                 /* 页头标题 "K001"（橘） */
    { name: 'hdrB', hash: 'e_1-ready', sel: '.sb .ttl' },                                           /* 页头标题（蓝） */
    { name: 'pv86', hash: 'e_1', sel: '.num[style*="font-size:86px"]' },                            /* 参数大数值 */
    /* 加固缝 */
    { name: 'tk46', hash: 'tack', sel: '.li:not(.tkoff) .stp .v' },
    { name: 'tk46d', hash: 'tack', sel: '.li.tkoff .stp .v' },                                      /* 关闭时变淡 */
    /* 计件 */
    { name: 'pc94', hash: 'piece-ready', sel: '.num[style*="font-size:94px"]' },
    { name: 'pcl', hash: 'piece-ready', js: WRAP_TGT, sel: '.tgtv' },                               /* "目标 60000" 的数字 */
    { name: 'pr31', hash: 'piece-ready', sel: '.li[data-a="pedit"] .end .num' },
    { name: 'ps40', hash: 'piece-ready', sel: '.stp .v' },
    /* 系统设置、原点设置 */
    { name: 'sy40', hash: 'sys', sel: '.stp .v' },
    { name: 'or40', hash: 'origin', sel: '.stp .v' },
    /* 监控、版本 */
    { name: 'mo65', hash: 'mon', sel: '.num[style*="font-size:65px"]' },
    { name: 'mo41', hash: 'mon', sel: '.grid .gl .num' },
    { name: 've30', hash: 'ver', sel: '.li .end.num' },
    /* 踏板、角度、故障 */
    { name: 'pd34', hash: 'pedal', sel: '.num[style*="font-size:34px"]' },
    { name: 'pd31w', hash: 'pedal', js: 'P.S.pedalSel = 1; P.render();', sel: '.li[data-a="psel"] .end .num' },
    { name: 'pd31y', hash: 'pedal', js: 'P.S.pedalSel = 0; P.render();', sel: '.li[data-a="psel"] .end .num' },
    { name: 'an100', hash: 'angle', sel: '.num[style*="font-size:100px"]' },   /* 角度数值（2026-10-01 去掉表盘后放大到 100 像素） */
    { name: 'er115', hash: 'err-40', sel: '.num[style*="font-size:115px"]' },
  ],

  pages: [
    /* ---------------- 花样选择 ---------------- */
    { key: 'choice', title: '花样选择', theme: 'stop',
      variants: [{ hash: 'choice' }],
      css: '.cprow .cpno{min-width:140px} .cprow .cpnm{min-width:220px}',
      regions: [
        { name: 'row', sel: '.cprow', states: [
          { label: '普通', js: 'P.S.choose = 99; P.render();', post: hideIn('svg,.cpno,.cpnm') },
          { label: '选中', js: 'P.S.choose = 1; P.render();', post: hideIn('svg,.cpno,.cpnm') },
          { label: '空', js: 'P.S.choose = 99; P.render();', post: "e.style.visibility = 'hidden';" }] },
        { name: 'disc', sel: '.cprow svg', states: [0, 1].flatMap(on => range(13).map(k => ({ label: (on ? '选中' : '普通') + k,
          js: `P.pat(1).shape = ${k}; P.S.choose = ${on ? 1 : 99}; P.render();` }))) },
        { name: 'no', sel: '.cprow .cpno', states: [0, 1].flatMap(on => range(23).map(i => ({ label: (on ? '选中P' : 'P') + (i + 1),
          js: `P.S.cpage = ${Math.floor(i / 4)}; P.S.choose = ${on ? i + 1 : 99}; P.render();`, from: i % 4 }))) },
        { name: 'name', sel: '.cprow .cpnm', states: [0, 1].flatMap(on => range(13).map(k => ({ label: (on ? '选中' : '普通') + k,
          js: `P.pat(1).shape = ${k}; P.S.choose = ${on ? 1 : 99}; P.render();` }))) },
        { name: 'page', sel: '.foot .num', states: range(6).map(i => ({ label: i + 1, js: `P.S.cpage = ${i}; P.render();` })) }
      ] },

    /* ---------------- 花样编辑 ---------------- */
    { key: 'edit', title: '花样编辑', theme: 'stop',
      variants: [{ hash: 'edit' }],
      css: '.sb .badge{min-width:92px;justify-content:center} .eprow .epnm{min-width:240px}',
      langJs: SIZE('.eptl', 26),          /* 英文 "Stitches" 太宽，会把右边的 + 键挤出去 */
      regions: [
        { name: 'badge', sel: '.sb .badge', states: range(23).map(i => ({ label: 'P' + (i + 1), js: slotOf(i + 1) })) },
        { name: 'row', sel: '.eprow', states: [
          { label: '普通', from: 1, post: hideIn('svg,.epnm') },
          { label: '选中', from: 0, post: hideIn('svg,.epnm') },
          { label: '不可用', from: 1, post: hideIn('svg,.epnm') + "e.style.opacity = '.35';" },
          { label: '空', from: 0, post: "e.style.visibility = 'hidden';" }] },
        ...['svg', '.epnm'].map((sub, si) => ({ name: si ? 'name' : 'disc', sel: '.eprow ' + sub,
          states: ['普通', '选中', '不可用'].flatMap((st, s) => range(13).map(k => ({ label: st + k,
            js: `P.S.epage = ${Math.floor(k / 4)}; P.cur().shape = ${s === 1 ? k : (k < 4 ? 12 : 0)}; P.render();`, from: k % 4,
            post: s === 2 ? "e.closest('.eprow').style.opacity = '.35';" : '' }))) })),
        { name: 'page', sel: '.foot .num', states: range(4).map(i => ({ label: i + 1, js: `P.S.epage = ${i}; P.render();` })) }
      ],
      fields: [
        { name: 'spd', sel: '.rnd[data-a="pspd"] + .v', set: 'e44', n: 4, align: 'c' },
        { name: 'st', sel: '.rnd[data-a="pst"] + .v', set: 'e44', n: 2, align: 'c' }
      ] },

    /* ---------------- 对孔 ---------------- */
    { key: 'dk', title: '对孔', theme: 'run',
      variants: [{ hash: 'dk' }, { hash: 'dk', name: '东昂', js: "P.S.m = 'PK'; P.render();" }],
      css: '.sb .badge{min-width:92px;justify-content:center}',
      regions: [
        { name: 'badge', sel: '.sb .badge', states: range(23).map(i => ({ label: 'P' + (i + 1), js: slotOf(i + 1) })) },
        /* 数值卡片（外框 + 名称）：8 项 × 普通 / 选中；东昂 4 项卡片更大，单独一组 */
        { name: 'card', vi: 0, sel: '.gl.tap[data-a="dksel"]', states: [0, 1].flatMap(on => range(8).map(i => ({ label: (on ? '选中' : '普通') + i,
          js: `P.S.dkSel = ${on ? i : (i ? 0 : 1)}; P.render();`, from: i, post: hideIn('.num') }))) },
        { name: 'cardPk', vi: 1, sel: '.gl.tap[data-a="dksel"]', states: [0, 1].flatMap(on => range(4).map(i => ({ label: (on ? '选中' : '普通') + i,
          js: `P.S.dkSel = ${on ? i : (i ? 0 : 1)}; P.render();`, from: i, post: hideIn('.num') }))) },
        /* 调整行的名称"X 原点位置 · 步距 n"：8 项（通用步距），再加东昂、纽王的 X/Y 原点（步距 2、4） */
        { name: 'adjLab', sel: '.gl:last-child > div > .lab', states: [
          ...range(8).map(i => ({ label: '通用' + i, js: `P.S.dkSel = ${i}; P.render();` })),
          ...[['PK', '东昂'], ['NW', '纽王']].flatMap(([m, n]) => [0, 1].map(i => ({ label: n + i, js: `P.S.m = '${m}'; P.S.dkSel = ${i}; P.render();` })))] }
      ],
      fields: [
        /* 选中的卡片 OS 换黄底字形 dk46y：控件范围要包含它，否则选中卡片的数字不显示（2026-10-01 发现） */
        { name: 'val', sel: '.gl.tap[data-a="dksel"] .num', set: 'dk46w', alt: ['dk46y'], n: 5, align: 'l' },
        { name: 'adj', sel: '.gl:last-child > div > .num', set: 'dk60', n: 5, align: 'c' }
      ] },

    /* ---------------- 功能菜单 ---------------- */
    { key: 'menu', title: '功能菜单', theme: 'follow',
      variants: TH.map(([h, n]) => ({ hash: 'menu' + h, name: n })),
      css: '.sb .badge{min-width:92px;justify-content:center}',
      /* 英文：卡片标题统一 22 像素（"参数"分组里的 "Level 1 params" 去掉 params，分组标题已经是 Params），
       * 标题和小字都单行，放不下再缩小字号 */
      langJs: `document.querySelectorAll('#screen .gl.tap[data-a="mslot"] > div > div:first-child').forEach(t => t.textContent = t.textContent.replace(/^(Level \d) params$/, '$1'));` +
        SIZE('.gl.tap[data-a="mslot"] > div > div:first-child', 22) + FIT('.gl.tap[data-a="mslot"] > div > div:first-child', 15) + FIT('.gl.tap[data-a="mslot"] > div > div:last-child', 10),
      regions: [
        { name: 'badge', sel: '.sb .badge', states: TH.flatMap(([h, n]) => range(23).map(i => ({ label: n + 'P' + (i + 1), hash: 'menu' + h, js: slotOf(i + 1) }))) },
        /* 跳转格（用户 2026-10-01 要求按机型配置）：参数 / 快捷设置 / 维护三组各 6 格，共 18 格，按出现顺序 VP +0~+17、键码 mslot:0~17。
         * 18 格共用一套图：每种底色（橘 / 蓝）各 [空, MENU_FN 里的每个功能]；页面底色是纯色、格子大小都一样，所以哪一格都能用。
         * 出图方法：找一个配置里有这个功能的机型渲染，把那一格复制到第 0 格的位置再截；"空" = 第 0 格隐藏后截底色。
         * OS 写的值 = IC_MENU_TILE + 底色 × (功能数 + 1) + 功能编号（0 = 空），功能编号见 pg_sys.c 的 MF_xxx */
        { name: 'tile', sel: '[data-a="mslot"]', states: TH.flatMap(([h, n]) => [
          { label: n + '空', hash: 'menu' + h, post: "e.style.setProperty('visibility', 'hidden', 'important');" },
          ...MENU_FN.map(fn => ({ label: n + fn.replace(/[:@]/g, ''),   /* 标签进文件名：去掉 Windows 文件名不能用的 : 和 @ */ hash: 'menu' + h, js: `for (const m of ['373', 'PK', 'NW']) { P.S.m = m; P.render();
              const s = [...document.querySelectorAll('#screen [data-a="mslot"]')], t = s.find(e => e.dataset.f === ${JSON.stringify(fn)});
              if (t) { if (t !== s[0]) s[0].replaceWith(t.cloneNode(true)); break; } }` }))]) }
      ] },
    /* ---------------- 参数列表（一级 / 二级 / 三级 / 压脚参数组） ----------------
     * 每行一张图，按参数表出图；行高固定为 1/7，最后一页行数不足时位置不变。
     * 【2026-09-30 用户要求改】行图只含左边的"编号 + 名称 + 范围说明"（x 24~316，宽 292），
     * 右边的数值区（最长 5 位，x 323~428）和箭头不进行图，箭头直接留在底图上。好处：名称再长也不会压到数值，行图也小。
     * 名称最多两行（放不下就缩小字号），范围说明小字在名称下面。
     * 最后一页行数不足时，空行显示底图上的白行和箭头（行图是"空"状态）。 */
    { key: 'plist', title: '参数列表', theme: 'stop',
      variants: [{ hash: 'p1' }],
      /* 行高固定 93 像素（原型是 1/7 高、约 93.7 的小数）：行高是整数，7 行的图和触控区才能首尾相接、不互相压 */
      css: '.pg:has([data-a="lpage"]) .gl>.li{flex:0 0 93px!important;min-height:0!important} .sb .ttl{min-width:300px}' +
        /* .plbox：编号 + 名称块，固定宽 292（行内左边距 8，从 x=24 到 316）；数值区靠右（margin-left:auto），位置不随名称变。
         * 数值后面原型有"值≠默认值"的小圆点，屏上不做（见 CLAUDE.md），这里隐藏：不隐藏的话有圆点的那行数值会被推左 17 像素，
         * 量出来第一行的数值控件和其他行不对齐（2026-09-30 用户在 DGUS 里发现） */
        ' .gl>.li[data-a="pedit"]>.plbox{flex:0 0 292px;width:292px;display:flex;align-items:center;gap:8px;align-self:stretch;overflow:hidden}' +
        ' .gl>.li[data-a="pedit"]>.plbox>div:last-child{flex:1;min-width:0}' +
        ' .gl>.li[data-a="pedit"]>.plbox .t{font-size:23px!important}' +
        ' .gl>.li[data-a="pedit"]>.plbox .s{font-size:15px!important;white-space:nowrap;overflow:hidden;margin-top:3px}' +
        ' .gl>.li[data-a="pedit"]>.end{margin-left:auto} .gl>.li[data-a="pedit"]>.end>span:not(.num){display:none!important}',
      keyRow: ['pedit'],
      /* 每次重画后把每行的编号框和名称块包进 .plbox（行图就截它），然后名称最多两行、说明一行 */
      domJs: `document.querySelectorAll('#screen .gl > .li[data-a="pedit"]').forEach(li => { if (li.querySelector(':scope > .plbox')) return;
          const b = document.createElement('div'); b.className = 'plbox'; li.insertBefore(b, li.firstChild); b.append(li.children[1]); b.append(li.children[1]); });
        ${FIT_LINES('.gl > .li[data-a="pedit"] > .plbox .t', 2, 14)} ${FIT('.gl > .li[data-a="pedit"] > .plbox .s', 11)}`,
      /* 英文：换成英文后重新按两行缩字号（参数表英文名很长） */
      langJs: `${FIT_LINES('.gl > .li[data-a="pedit"] > .plbox .t', 2, 13)} ${FIT('.gl > .li[data-a="pedit"] > .plbox .s', 10)}`,
      regions: [
        { name: 'title', sel: '.sb .ttl', states: [['p1', '一级参数'], ['p2', '二级参数'], ['p3', '三级参数'], ['g_yj', '压脚参数']].map(([h, t]) => ({ label: t, hash: h })) },
        { name: 'row', machine: true, sel: '.gl > .li[data-a="pedit"] > .plbox', states: [
          ...ROW_PARAMS.map(n => ({ label: 'K' + n, js: `P.PAR[${n}] = Object.assign(P.PAR[${n}] || {}, { no: ${n}, lv: 0, st: 1, v: 0, df: 0 }, window.__ROWDEF[${n}] || { n: '预留', mi: 0, ma: 0, u: '' });
              P.S.list = { key: 'p1', t: '一级参数', sub: '', items: [${n}] }; P.S.listPage = 0; P.render();` })),
          { label: '空', js: "P.S.list = { key: 'p1', t: '一级参数', sub: '', items: [1] }; P.S.listPage = 0; P.render();", post: "e.style.visibility = 'hidden';" }] }
      ],
      fields: [
        { name: 'val', sel: '.gl > .li[data-a="pedit"] .end .num', set: 'pl34', n: 5, align: 'r' },   /* 参数值最长 5 位（P27 最大 60000），多一格会压到左边的行图 */
        { name: 'page', sel: '.foot .num', set: 'pl28', n: 7, align: 'c' }
      ] },

    /* ---------------- 参数修改（四种背景：橘 / 蓝 × 普通 / 只读 K72） ---------------- */
    { key: 'pedit', title: '参数修改', theme: 'prev',
      variants: [['e_1', '橘'], ['e_1-ready', '蓝'], ['e_72', '橘只读'], ['e_72-ready', '蓝只读']].map(([h, n]) => ({ hash: h, name: n, js: "P.S.buf = '99999'; P.render();" })),
      regions: [
        { name: 'bad', sel: '.sb + .gl > div:last-child:not(.num)', states: TH.flatMap(([h, n]) => [
          { label: n + '无', hash: 'e_1' + h, js: "P.S.buf = '99999'; P.render();", post: "e.style.visibility = 'hidden';" },
          { label: n + '超范围', hash: 'e_1' + h, js: "P.S.buf = '99999'; P.render();" }]) }
      ],
      fields: [
        /* 标题 "K001"：橘色页用橘底字形、蓝色页用蓝底字形（背景顺序：橘、蓝、橘只读、蓝只读）。
         * OS 按页面颜色写 GS_HDRO / GS_HDRB，控件的取值范围要跟着背景走，否则蓝色页标题不显示（2026-10-01 发现） */
        { name: 'title', sel: '.sb .ttl', set: 'hdrO', setV: ['hdrO', 'hdrB', 'hdrO', 'hdrB'], n: 4, align: 'l' },
        { name: 'val', sel: '.num[style*="font-size:86px"]', set: 'pv86', n: 6, align: 'c' }
      ] },

    /* ---------------- 密码 ---------------- */
    { key: 'pwd', title: '密码', theme: 'follow',
      variants: TH.map(([h, n]) => ({ hash: 'pwd' + h, name: n })),
      css: '.sb .ttl{min-width:300px} div[style*="height:20px;font-size:17px"]{align-self:stretch;text-align:center}',
      regions: [
        { name: 'title', sel: '.sb .ttl', states: TH.flatMap(([h, n]) => [['p2', '二级参数'], ['p3', '三级参数']].map(([k, t]) => ({ label: n + t, hash: 'pwd' + h, js: `P.S.pwdFor = '${k}'; P.render();` }))) },
        { name: 'dots', sel: '[style*="gap:18px"]', states: TH.flatMap(([h, n]) => range(5).map(i => ({ label: n + i, hash: 'pwd' + h, js: `P.S.pswBuf = '${'1234'.slice(0, i)}'; P.render();` }))) },
        { name: 'err', sel: 'div[style*="height:20px;font-size:17px"]', states: TH.flatMap(([h, n]) => [0, 1].map(e => ({ label: n + (e ? '错误' : '无'), hash: 'pwd' + h, js: `P.S.pswErr = ${!!e}; P.render();` }))) }
      ] },

    /* ---------------- 加固缝 ---------------- */
    { key: 'tack', title: '加固缝', theme: 'follow',
      variants: TH.map(([h, n]) => ({ hash: 'tack' + h, name: n })),
      noKeys: ['tackoff'],
      /* 数值区加宽到正好 4 格（tk46 每格 29 → 116），按键缩小、去掉间距，整行宽度不变：
       * 原来字段只有 84 宽，-100 居中贴 4 格会压到 − / + 键（2026-10-06 V0 上屏发现，同步过来）。
       * 行图（cnt、row）连按键一起画，改了要完整重出，不能只重出背景 */
      css: '.li .stp{gap:0!important} .li .stp .v{min-width:116px!important} ' +
           '.li .stp .rnd{width:58px!important;height:58px!important} .li .stp .rnd .i{width:28px!important;height:28px!important}',
      regions: [
        { name: 'sw', sel: '.sw[data-a="tog"]', states: [{ label: '关', from: 1 }, { label: '开', from: 0 }] },
        /* 每块（前 / 后）第 1 行是开关，第 2 行是针数，第 3、4 行是 X / Y 间距。
         * 针数行的 "P111 · 最小 ~ 最大" 随机型变（2026-09-28 原程序东昂 K111/K112 改成 0~4，通用 / 纽王仍是 1~4），
         * 所以单独做成机型区域 cnt（放机型图标库）；间距行三个机型一样，留在界面库。
         * 不整块挪进机型库是因为放不下：6 行 × 2 色 × 开关共 24 张一种语言约 345KB，英文机型库会压到 22 号初始化文件；
         * 只挪针数 2 行（2026-10-04）；之后又加了 K251~K270 行名称，英文机型库变成 15~21、已顶到 22 号前（见 libs.mjs） */
        { name: 'cnt', machine: true, sel: '.gl > .li:nth-child(2)', states: TH.flatMap(([h, n]) => [0, 1].flatMap(on => range(2).map(r => ({ label: n + (on ? '开' : '关') + r,
          hash: 'tack' + h, js: `P.S.tackF = ${!!on}; P.S.tackB = ${!!on}; P.render();`, from: r, post: hideIn('.stp .v') })))) },
        { name: 'row', sel: '.gl > .li:nth-child(n+3)', states: TH.flatMap(([h, n]) => [0, 1].flatMap(on => range(4).map(r => ({ label: n + (on ? '开' : '关') + r,
          hash: 'tack' + h, js: `P.S.tackF = ${!!on}; P.S.tackB = ${!!on}; P.render();`, from: r, post: hideIn('.stp .v') })))) }
      ],
      /* 固缝关闭时 OS 换变淡字形 tk46d：控件范围要包含它，否则关闭那几行数字不显示（2026-10-01 发现） */
      fields: [{ name: 'val', sel: '.stp .v', set: 'tk46', alt: ['tk46d'], n: 4, align: 'c' }] },

    /* ---------------- 计件设置 ---------------- */
    { key: 'piece', title: '计件设置', theme: 'follow',
      variants: TH.map(([h, n]) => ({ hash: 'piece' + h, name: n, js: WRAP_TGT })),
      regions: [
        { name: 'plus', sel: '.btn[data-a="pc"][data-v="1"]', states: TH.flatMap(([h, n]) => [
          { label: n + '可用', hash: 'piece' + h, js: WRAP_TGT }, { label: n + '只能减', hash: 'piece' + h, js: 'P.PAR[19].v = 0; P.render();' + WRAP_TGT }]) },
        { name: 'seg', sel: '.seg', states: TH.flatMap(([h, n]) => range(3).map(m => ({ label: n + m, hash: 'piece' + h, js: `P.S.pieceMode = ${m}; P.render();` + WRAP_TGT }))) }
      ],
      fields: [
        { name: 'cnt', sel: '.num[style*="font-size:94px"]', set: 'pc94', n: 5, align: 'c' },
        { name: 'tgt', sel: '.tgtv', set: 'pcl', n: 5, align: 'l' },
        { name: 'set', sel: '.li[data-a="pedit"] .end .num', set: 'pr31', n: 5, align: 'r' },
        { name: 'val', sel: '.stp .v', set: 'ps40', n: 2, align: 'c' }
      ] },

    /* ---------------- 系统设置 ---------------- */
    { key: 'sys', title: '系统设置', theme: 'follow',
      variants: TH.map(([h, n]) => ({ hash: 'sys' + h, name: n })),
      /* 英文："Language" + "Chinese" 标签太宽，把右边的 + 键挤出去：两者都缩小一点 */
      langJs: `document.querySelectorAll('#screen .langv').forEach(e => { e.style.setProperty('font-size', '19px', 'important');
        e.style.setProperty('margin-left', '8px', 'important'); e.style.setProperty('padding', '0 5px', 'important'); e.parentElement.style.setProperty('font-size', '23px', 'important'); });`,
      regions: [
        { name: 'lang', sel: '.langv', states: [{ label: '中文', js: 'P.S.lang = 1; P.render();' }, { label: '英文', js: 'P.S.lang = 2; P.render();' }] },
        { name: 'sw', sel: '.sw', states: [{ label: '关', js: 'P.S.sx = false; P.render();' }, { label: '开', js: 'P.S.sx = true; P.render();' }] }
      ],
      fields: [{ name: 'val', sel: '.stp .v', set: 'sy40', n: 3, align: 'c' }] },

    /* ---------------- 监控 ---------------- */
    { key: 'mon', title: '监控', theme: 'follow',
      variants: TH.map(([h, n]) => ({ hash: 'mon' + h, name: n })),
      css: '.grid .gl .num + span{visibility:hidden}',
      regions: [
        { name: 'st', sel: '.grid:last-child > .gl', states: range(3).flatMap(i => [0, 1].map(on => ({ label: i + (on ? '亮' : '灭'), from: i,
          post: on ? "e.classList.add('on');" : "e.classList.remove('on');" }))) }
      ],
      fields: [
        { name: 'spd', sel: '.num[style*="font-size:65px"]', set: 'mo65', n: 4, align: 'c' },
        { name: 'val', sel: '.grid .gl .num', set: 'mo41', n: 6, align: 'l' }
      ] },

    /* ---------------- 版本信息 ---------------- */
    { key: 'ver', title: '版本信息', theme: 'follow',
      variants: TH.map(([h, n]) => ({ hash: 'ver' + h, name: n })),
      fields: [{ name: 'val', sel: '.li .end.num', set: 've30', n: 11, align: 'r' }] },

    /* ---------------- 系统调试 ---------------- */
    { key: 'dbg', title: '系统调试', theme: 'stop', variants: [{ hash: 'dbg' }] },

    /* ---------------- 踏板参数设定 ----------------
     * 原型里的"模拟"按钮是模拟踩踏板用的，屏上不做；电压条上的 4 个采样标记位置不固定，屏上只做电压条 */
    { key: 'pedal', title: '踏板参数', theme: 'stop',
      variants: [{ hash: 'pedal' }],
      hide: ['[data-a="plive"]'],
      /* 4 行行高固定 115 像素（原型约 115.5），理由同参数列表 */
      css: '.pg:has([data-a="psel"]) .li{flex:0 0 115px!important}',
      noKeys: ['plive', 'psel'],
      langJs: FIT('.btn[data-a="psample"]', 14),     /* 英文 "Sample" 比按键宽 */
      regions: [
        { name: 'bar', sel: 'div[style*="position:relative;height:40px"]', states: range(41).map(k => ({ label: k,
          post: `e.children[1].style.width = '${k * 2.5}%'; [...e.children].slice(2).forEach(x => x.style.visibility = 'hidden');` })) },
        { name: 'row', sel: '.li[data-a="psel"]', states: [0, 1].flatMap(on => range(4).map(i => ({ label: (on ? '选中' : '普通') + i,
          js: `P.S.pedalSel = ${on ? i : (i ? 0 : 1)}; P.render();`, from: i, post: hideIn('.end .num') }))) }
      ],
      fields: [
        { name: 'live', sel: '.num[style*="font-size:34px"]', set: 'pd34', n: 4, align: 'r' },
        /* 选中行 OS 换黄底字形 pd31y：控件范围要包含它，否则选中行的数字不显示（2026-10-01 发现） */
        { name: 'val', sel: '.li[data-a="psel"] .end .num', set: 'pd31w', alt: ['pd31y'], n: 4, align: 'r' }
      ] },

    /* ---------------- 电机角度测试 ----------------
     * 2026-10-01 用户要求去掉表盘（原来 72 张 5° 一档的指针图），只在中间显示角度数值 */
    { key: 'angle', title: '角度测试', theme: 'run',
      variants: [{ hash: 'angle' }],
      regions: [
        { name: 'st', sel: '.gl[style*="gap:10px"]', states: [{ label: '待机' }, { label: '测试中', js: 'P.S.angleRun = true; P.render();' }] }
      ],
      fields: [{ name: 'val', sel: '.num[style*="font-size:100px"]', set: 'an100', n: 4, align: 'c' }] },

    /* ---------------- 动作测试 ---------------- */
    { key: 'act', title: '动作测试', theme: 'run',
      variants: [{ hash: 'act_bx' }],
      regions: [
        { name: 'card', sel: '.pg > .gl', states: [0, 1].flatMap(i => [0, 1].map(on => ({ label: i + (on ? '当前' : ''), from: i,
          js: `P.S.act = '${on ? ['bx', 'jd'][i] : ''}'; P.render();` }))) }
      ] },

    /* ---------------- 原点设置 ---------------- */
    { key: 'origin', title: '原点设置', theme: 'stop',
      variants: [{ hash: 'origin' }],
      /* 数值区加宽到正好 4 格（or40 每格 25 → 100），按键缩小、去掉间距，整行宽度不变：
       * 原来字段只有 76 宽，1000 / 3400 / -800 居中贴 4 格会压到 − / + 键（2026-10-06 V0 上屏发现，同步过来） */
      css: '.li > div:not(.end){width:200px;flex:none} .li .stp{gap:0!important} .li .stp .v{min-width:100px!important} ' +
           '.li .stp .rnd{width:56px!important;height:56px!important} .li .stp .rnd .i{width:28px!important;height:28px!important}',
      regions: [
        /* 名称 + "Pxxx · 最小 ~ 最大"：P57 的范围三个机型不同，放进机型图标库 */
        { name: 'lab', machine: true, sel: '.li > div:not(.end)', states: range(4).map(i => ({ label: ['P133', 'P134', 'P57', 'P130'][i], from: i })) }
      ],
      fields: [{ name: 'val', sel: '.stp .v', set: 'or40', n: 4, align: 'c' }] },

    /* ---------------- 恢复出厂 ---------------- */
    { key: 'reset', title: '恢复出厂', theme: 'stop', variants: [{ hash: 'reset' }] },

    /* ---------------- 故障（普通 / 电源关闭 E-27 两种背景） ---------------- */
    { key: 'err', title: '故障', theme: 'stop',
      variants: [{ hash: 'err-40' }, { hash: 'err-27', name: '电源关闭' }],
      css: '[style*="font-size:31px"],[style*="font-size:17px"]{align-self:stretch}',
      langJs: FIT_IN('[style*="font-size:31px"]', 20),  /* 英文故障名称长的缩小字号，保持一行 */
      regions: [
        { name: 'msg', vi: 0, sel: '[style*="font-size:31px"]', states: [...ERR_CODES, 0].map(c => ({ label: c ? 'E' + c : '未定义', js: `P.S.err = ${c || 99}; P.render();` })) },
        { name: 'sub', vi: 0, sel: '[style*="font-size:17px"]', states: [{ label: '主控上报' }, { label: '通讯故障', js: 'P.S.err = 7; P.render();' }] }
      ],
      fields: [{ name: 'code', sel: '.num[style*="font-size:115px"]', set: 'er115', n: 4, align: 'c' }] },

    /* ---------------- 计件报警 ---------------- */
    { key: 'alarm', title: '计件报警', theme: 'run', variants: [{ hash: 'alarm' }] }
  ]
};
