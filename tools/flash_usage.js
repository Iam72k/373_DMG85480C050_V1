/*
 * flash_usage.js —— 统计 DWIN_SET 下载文件占用屏上 Flash 的情况：node tools/flash_usage.js
 *
 * 这块屏只焊了一片 16MB NOR Flash（用户 2026-09-30 告知），按 ID 0~63 编号，每个 ID 256KB。
 * DWIN_SET 里文件名前面的数字就是它在 Flash 里的起始 ID，文件按 ceil(大小 / 256KB) 个 ID 连续占位。
 * 本脚本列出每个文件占哪几个 ID、合计占用、剩余空位，并检查重叠、超出 63；
 * 另外列出三个机型的机型图标库大小（换机型时拷进 DWIN_SET 的那两个库），以及 OS 程序 T5L51*.bin（文件名带机型和版本，如 T5L51_A565_V100.bin）的大小。
 *
 * 不算进 Flash 的文件：
 *   T5L51*.bin 8051 OS 程序（如 T5L51_A565_V100.bin），下载到程序区（64KB），单独统计
 *   *.jpg      DGUS 工程用的背景源图，打包进 32-背景.icl 才下载
 *   *.lib      片内 NOR Flash 数据库（另一块存储），T5LCFG*.CFG 硬件配置
 * 返回值：有重叠或超出 63 退出码 1，否则 0。
 */
const fs = require('fs');
const path = require('path');

const PRJ = path.join(__dirname, '..', 'DGUS_PROJECT', '373_DMG85480C050_DGUS_V100');
const SET = path.join(PRJ, 'DWIN_SET');
const ID_SIZE = 256 * 1024;      /* 每个 ID 的大小（字节） */
const ID_COUNT = 64;             /* 只有 16MB：ID 0~63 */
const MB = n => (n / 1048576).toFixed(2);

/* 下载到 Flash 的文件：文件名以数字开头，排除 jpg / lib / cfg / T5L51*.bin */
const rows = fs.readdirSync(SET)
  .filter(f => /^\d+/.test(f) && !/\.(jpg|lib|cfg)$/i.test(f))
  .map(f => { const id = parseInt(f, 10), size = fs.statSync(path.join(SET, f)).size; return { f, id, size, n: Math.max(1, Math.ceil(size / ID_SIZE)) }; })
  .sort((a, b) => a.id - b.id);

const owner = new Array(ID_COUNT).fill(null);
let bad = 0, bytes = 0, ids = 0;
console.log('ID 范围   大小(MB)  占 ID  文件');
for (const r of rows) {
  const end = r.id + r.n - 1;
  console.log(`${String(r.id).padStart(2)}~${String(end).padEnd(2)}    ${MB(r.size).padStart(6)}   ${String(r.n).padStart(3)}   ${r.f}`);
  if (end >= ID_COUNT) { console.log(`  ✗ ${r.f} 超出 ${ID_COUNT - 1} 号（只有 16MB）`); bad++; }
  for (let i = r.id; i <= end && i < ID_COUNT; i++) {
    if (owner[i]) { console.log(`  ✗ ID ${i} 重叠：${owner[i]} × ${r.f}`); bad++; }
    owner[i] = r.f;
  }
  bytes += r.size; ids += r.n;
}
const free = owner.map((o, i) => (o ? null : i)).filter(i => i !== null);
/* 把空位压缩成区间显示，例如 1~11、21、30~31 */
const ranges = []; for (const i of free) { const last = ranges[ranges.length - 1]; if (last && last[1] === i - 1) last[1] = i; else ranges.push([i, i]); }
console.log(`\n合计：文件 ${MB(bytes)} MB，占 ${ids} / ${ID_COUNT} 个 ID（${MB(ids * ID_SIZE)} MB）`);
console.log(`空位：${free.length} 个 ID（${MB(free.length * ID_SIZE)} MB）：${ranges.map(([a, b]) => (a === b ? a : a + '~' + b)).join('、')}`);
console.log('  注意：0 号不能放图标库（库号 0 = 用背景库），12 号是输入法固定位置，一直避开');

/* 三个机型的机型图标库 */
const MDIR = path.join(PRJ, '机型图标');
if (fs.existsSync(MDIR)) {
  console.log('\n机型图标库（换机型时拷进 DWIN_SET）：');
  for (const m of fs.readdirSync(MDIR)) for (const f of fs.readdirSync(path.join(MDIR, m))) {
    const size = fs.statSync(path.join(MDIR, m, f)).size;
    console.log(`  ${m}  ${f}  ${MB(size)} MB，${Math.ceil(size / ID_SIZE)} 个 ID`);
  }
}

/* OS 程序：文件名带机型和版本（hex2bin.js 生成，如 T5L51_A565_V100.bin），按 T5L51*.bin 找；正常只有一个 */
const osFiles = fs.readdirSync(SET).filter(f => /^T5L51.*\.bin$/i.test(f));
for (const f of osFiles) { const s = fs.statSync(path.join(SET, f)).size; console.log(`\nOS 程序 ${f}：${s} 字节 / 65536（${(s / 655.36).toFixed(1)}%）`); }
if (osFiles.length > 1) { console.log('  ✗ DWIN_SET 里有多个 T5L51*.bin，屏不知道用哪个，只留最新的'); bad = 1; }

process.exit(bad ? 1 : 0);
