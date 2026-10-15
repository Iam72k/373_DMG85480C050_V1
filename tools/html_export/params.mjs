/*
 * params.mjs —— 读参数表（os代码/参考/373_DMG85480C050_V100/readme.txt，用户整理的三机型参数表，UTF-8）
 *
 * 按机型取分支：环境变量 MACHINE = 373（通用，默认）/ PK（东昂）/ NW（纽王），要和 OS 工程 machine.h 的 MACHINE_X 一致。
 * 返回 { no, valid, level, min, max, step, df, name, desc, nameEn, descEn }，按表里顺序。
 * 参数列表页的每一行（名称 + 范围）按它出图，所以换机型出货时 DGUS 素材也要重新生成。
 */
import { readFileSync } from 'node:fs';
import { dirname, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';

const HERE = dirname(fileURLToPath(import.meta.url));
const SRC = resolve(HERE, '../../os代码/参考/373_DMG85480C050_V100/readme.txt');
export const MACHINE = process.env.MACHINE || '373';

export function loadParams(machine = MACHINE) {
  const lines = readFileSync(SRC, 'utf8').split(/\r?\n/);
  const out = [];
  /* #if 分支：栈里记"当前这层是否取用、这层是否已经有分支取用过" */
  const st = [];
  /* 条件是否成立：机型宏按 machine 判断；纯数字（#if 1 / #if 0）按数值判断。
   * 2026-10-04 修：原来不认 #if 1，把 K146~K160（原程序和 OS 都是 #if 1 那支：RESERVED、0~0，三级参数）
   * 当成了 #else 那支（VALID、-9999~9999），行图范围印错，三级参数个数也算少了 15 个 */
  const want = c => {
    const e = c.replace(/^#\s*(el)?if\s*/, '').replace(/\/\/.*$|\/\*.*?\*\//g, '').trim();
    if (/^\d+$/.test(e)) return Number(e) !== 0;
    return (e.includes('MACHINE_PK') && machine === 'PK') || (e.includes('MACHINE_NW') && machine === 'NW');
  };
  const active = () => st.every(s => s.on);
  for (const ln of lines) {
    const t = ln.trim();
    if (t.startsWith('#if')) { const on = want(t); st.push({ on, done: on }); continue; }
    if (t.startsWith('#elif')) { const s = st[st.length - 1]; s.on = !s.done && want(t); s.done ||= s.on; continue; }
    if (t.startsWith('#else')) { const s = st[st.length - 1]; s.on = !s.done; s.done = true; continue; }
    if (t.startsWith('#endif')) { st.pop(); continue; }
    if (!active()) continue;
    /* 默认值一列也可能是宏名（K253 / K254 的 VERIFY_CODE1 / 2），2026-10-04 前这两行匹配不上被整行跳过 */
    const m = t.match(/^\{\s*(\d+|0x[0-9A-Fa-f]+),\s*(VALID|RESERVED),\s*PAR_LEVEL_(\d),\s*([A-Z_0-9]+),\s*(-?\d+),\s*(-?\d+|0x[0-9A-Fa-f]+),\s*(\d+),\s*(-?\d+|0x[0-9A-Fa-f]+|[A-Z_][A-Z_0-9]*),\s*"([^"]*)",\s*"([^"]*)",\s*"([^"]*)",\s*"([^"]*)"/);
    if (!m) continue;
    const no = Number(m[1]);
    if (no === 0x10F) continue;
    const df = Number(m[8]);
    out.push({ no, valid: m[2] === 'VALID', level: +m[3], min: +m[5], max: Number(m[6]), step: +m[7], df: Number.isNaN(df) ? null : df,
      name: m[9], desc: m[10], nameEn: m[11], descEn: m[12] });
  }
  return out;
}

/* 参数列表页各级显示哪些参数（和 OS 的 param.c 规则一致）：
 *   一级 / 二级：有效 且 等级 = 0 / 1
 *   三级：一级、二级都不显示的全部参数（K1~K270），给调试人员用（用户 2026-10-04 定）。
 *     原来限 P1~P250（原程序参数页只翻到 K250），K251~K270 是面板内部数据，改了只存面板、不发主控 */
export function levelLists(P) {
  const shown = p => p.valid && (p.level === 0 || p.level === 1);
  return {
    p1: P.filter(p => p.valid && p.level === 0).map(p => p.no),
    p2: P.filter(p => p.valid && p.level === 1).map(p => p.no),
    p3: P.filter(p => !shown(p)).map(p => p.no)
  };
}

/* 参数表里有中文名、没有英文名的参数（readme.txt 英文列空着），英文名在这里补 */
const EN_NAME = {
  6: 'Max X origin setting', 7: 'Max Y origin setting',
  14: 'Max X scale setting', 15: 'Max Y scale setting',
  16: 'Max X compensation setting', 17: 'Max Y compensation setting',
  18: 'Max presser height setting',
  140: 'Align: auto return to needle up'          /* 东昂 */
};

/* 参数名：lang 0 中文、1 英文；名称空着的是预留参数 */
export function paramName(p, lang = 0) {
  if (!lang) return p.name || '预留';
  return p.nameEn || EN_NAME[p.no] || (p.name ? '' : 'Reserved') || (() => { throw new Error(`参数 P${p.no}「${p.name}」没有英文名，在 params.mjs 的 EN_NAME 里补`); })();
}

/* 行里第二行的说明：范围 + 单位 / 选项说明（和原型 "min ~ max · 单位" 一样的格式）
 * lang 0 用中文说明列（"范围:160~2500RPM"、"0:禁用 1:启用"），1 用英文列（"Range:160~2500RPM"、"0:Disable 1:Enabled"） */
export function rangeText(p, lang = 0) {
  let unit = '';
  const d = (lang ? p.descEn : p.desc).trim();
  if (d && !/^(范围|Range)/i.test(d)) unit = d.replace(/:/g, ' ').replace(/\s+(\d+ )/g, ' / $1');
  else if (d) { const u = d.replace(/^(范围|Range):?\s*-?\d+\s*~\s*-?\d+/i, '').trim(); if (u) unit = u; }
  return `${p.min} ~ ${p.max}${unit ? ' · ' + unit : ''}`;
}
