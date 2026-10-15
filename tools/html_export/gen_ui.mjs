/*
 * gen_ui.mjs —— 生成首页以外所有页面：node gen_ui.mjs [--skip-shots] [--skip-geo]
 *   背景图 → DGUS image/，图标 → image/界面图标/，布局 → work/ui/ui_layout.json，
 *   资源编号 → OS 工程 USER/ui_res.h（UTF-8 不带 BOM + CRLF，和 OS 源码一致）
 *   机型图标（参数行等）三个机型各出一套 → image/机型图标/A565、A608、A622/，序号相同内容不同
 * 环境变量 MACHINE（373 / PK / NW，默认 373）只决定 DWIN_SET 里放哪个机型的机型图标库；
 * 其他图三个机型通用。OS 工程换机型只改 machine.h 的 MACHINE_X，ui_res.h 不变。
 */
import { writeFileSync } from 'node:fs';
import { build } from './ui_engine.mjs';
import { SPEC } from './ui_spec.mjs';

const a = process.argv.slice(2);
/* --only=字_,xxx：只重出文件名里带这些字样的图（例如 字_ 只重出字形） */
const only = (a.find(x => x.startsWith('--only=')) || '').slice(7);
const r = build(SPEC, { skipShots: a.includes('--skip-shots'), skipGeo: a.includes('--skip-geo'), only: only ? only.split(',') : null });

/* OS 源码是 UTF-8（不带 BOM）+ CRLF（2026-10-07 从 GBK 改过来，照 V0）；⌫ 换成"退格"两个字，键码宏的注释好读 */
writeFileSync(r.osHeader, r.header.replace(/⌫/g, '退格').replace(/\r?\n/g, '\r\n'));

console.log('页面', r.pages.map(p => p.id).join(' '), '图标', r.icons.length);
