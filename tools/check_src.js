/*
 * check_src.js —— 检查 OS 源码的编码和换行：node tools/check_src.js [--fix]
 *
 * OS 工程（os代码/373_DMG854480C050_OS_V100/USER）的 .c / .h / .A51 规定一律 UTF-8（不带 BOM）+ CRLF 换行
 * （2026-10-04 用户要求从 GBK 改成 UTF-8；Keil 要在 Edit → Configuration → Editor → Encoding 选 "Encode in UTF-8 without signature"）。
 * 在 Git Bash 里用 sed 改文件时，sed 会把每行末尾的 \r 吃掉（2026-09-30 machine.h、2026-10-01 三个 pg_*.c
 * 都出过这个问题，git diff 显示整个文件都变了），所以每次改完源码写回后都要跑一遍本脚本。
 *
 * 检查项（每个文件）：
 *   1. 换行：不能有单独的 \n（必须是 \r\n），也不能有单独的 \r
 *   2. 编码：必须能按 UTF-8 严格解码（解码失败多半是有人用 GBK 存了），且不能带 BOM（C51 编译器可能不认）
 *   3. 结尾：文件不能是空的
 * 参数：
 *   --fix  把换行统一改成 \r\n 后写回（只修换行；编码问题要人工处理，脚本只报告）
 * 返回值：全部通过退出码 0，有问题退出码 1（--fix 修好换行后重新检查）。
 */
const fs = require('fs');
const path = require('path');

/* OS 源码目录（相对本脚本） */
const DIR = path.join(__dirname, '..', 'os代码', '373_DMG854480C050_OS_V100', 'USER');
/* 要检查的扩展名（Keil 工程里的源码；ui_res.h 由生成器写，同样要求 UTF-8 + CRLF） */
const EXT = /\.(c|h|a51)$/i;

const fix = process.argv.includes('--fix');
const utf8 = new TextDecoder('utf-8', { fatal: true, ignoreBOM: true });
let bad = 0;

for (const name of fs.readdirSync(DIR).filter(n => EXT.test(n)).sort()) {
  const file = path.join(DIR, name);
  let buf = fs.readFileSync(file);
  const problems = [];

  /* 换行：数出单独的 \n 和单独的 \r */
  const lfOnly = (s => (s.match(/(^|[^\r])\n/g) || []).length)(buf.toString('latin1'));
  const crOnly = (buf.toString('latin1').match(/\r(?!\n)/g) || []).length;
  if (lfOnly || crOnly) {
    if (fix) {
      /* latin1 读写不改变任何字节，只替换换行 */
      const s = buf.toString('latin1').replace(/\r\n|\r|\n/g, '\r\n');
      fs.writeFileSync(file, s, 'latin1');
      buf = fs.readFileSync(file);
      console.log(`已修换行：${name}（单独 \\n ${lfOnly} 处、单独 \\r ${crOnly} 处）`);
    } else {
      problems.push(`换行不是 CRLF（单独 \\n ${lfOnly} 处、单独 \\r ${crOnly} 处），用 --fix 修`);
    }
  }

  /* 编码：严格按 UTF-8 解码，不能带 BOM */
  try { utf8.decode(buf); } catch (e) { problems.push('不能按 UTF-8 解码（可能是用 GBK 存的，用 iconv -f GBK -t UTF-8 转）'); }
  if (buf[0] === 0xEF && buf[1] === 0xBB && buf[2] === 0xBF) problems.push('带 UTF-8 BOM，要存成不带 BOM 的 UTF-8');

  if (!buf.length) problems.push('文件是空的');

  if (problems.length) { bad++; console.log(`✗ ${name}：${problems.join('；')}`); }
}

console.log(bad ? `有 ${bad} 个文件不合格` : 'OS 源码全部是 UTF-8（无 BOM）+ CRLF');
process.exit(bad ? 1 : 0);
