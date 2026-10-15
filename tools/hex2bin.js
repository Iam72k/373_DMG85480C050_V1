// Keil 生成的 Intel HEX → 迪文屏 OS 程序 T5L51_A<机型>_V<版本>.bin（从地址 0 开始的平铺镜像，空隙填 0）
// 用法：node tools/hex2bin.js [--gbk] [hex 路径] [bin 路径]
//   不带路径时默认把 OS 工程的 hex 转到 DGUS 工程 DWIN_SET/T5L51_A565_V100.bin（文件名见下面 binName 的说明；
//   东昂 / 纽王是 T5L51_A608_V100.bin / T5L51_A622_V100.bin）。2026-10-12 照 V0 改（V0 版本号是 V000，V1 仍是 V100）。
//   --gbk：结果那一行按 GBK 编码输出（给 Keil 用，见下面 say() 的说明）；不带时按 UTF-8 输出（命令行用）。
// Keil 工程设了编译后自动执行本脚本（uvproj 的 After Build 用户命令 node ..\..\..\tools\hex2bin.js --gbk，
// 当前目录是 USER/），所以平时编译完不用手动跑；路径都按本脚本位置算，从哪个目录运行都一样。
const fs = require('fs');
const path = require('path');
const ROOT = path.resolve(__dirname, '..');
const args = process.argv.slice(2);
const GBK = args.includes('--gbk');                 /* 输出按 GBK 编码 */
const pos = args.filter(a => !a.startsWith('--'));  /* 去掉开关，剩下的是两个可选路径 */
const OS_DIR = path.join(ROOT, 'os代码/373_DMG854480C050_OS_V100');
const SET_DIR = path.join(ROOT, 'DGUS_PROJECT/373_DMG85480C050_DGUS_V100/DWIN_SET');
const src = pos[0] || path.join(OS_DIR, 'OBJ/373_DMG85480C050_OS_V100.hex');

/*
 * bin 的文件名带机型和面板版本（2026-10-12 用户要求，照 V0），例如 T5L51_A565_V100.bin：
 * 机型号、版本号从 OS 源码 USER/machine.h 读，版本号补足 3 位（和版本信息页显示的 "A565 - V100" 一致）。
 * V1 是三机型：machine.h 里 MACHINE_MODEL_NO 按当前机型分三支定义（#if MACHINE_PK 608 / #elif MACHINE_NW 622 /
 * #elif MACHINE_373_ONLY 565），所以先读 MACHINE_X 是哪个机型，再取对应那一支的机型号——
 * 换机型只改 MACHINE_X，文件名自动跟着变（A565 / A608 / A622），不会出现程序和文件名机型对不上。
 * 迪文《T5L_DGUS2 应用指南》规定 8051 OS 程序文件名是 T5L51*.BIN，后面加什么屏都认；
 * 而 SD 卡下载的文件夹必须叫 DWIN_SET，所以文件夹名不改，只改文件名。
 * 读不到这些宏就报错停下，不生成名字不对的文件。
 */
function binName() {
  const h = fs.readFileSync(path.join(OS_DIR, 'USER/machine.h'), 'utf8');
  const get = k => { const m = h.match(new RegExp('#define\\s+' + k + '\\s+(\\w+)')); if (!m) throw new Error('machine.h 里找不到 ' + k); return m[1]; };
  /* 机型码 → machine.h 里机型号那一支的判断宏 */
  const BRANCH = { ID_373: 'MACHINE_373_ONLY', ID_373_PK: 'MACHINE_PK', ID_373_NW: 'MACHINE_NW' };
  const br = BRANCH[get('MACHINE_X')];
  if (!br) throw new Error('machine.h 的 MACHINE_X 只能是 ' + Object.keys(BRANCH).join(' / '));
  /* 找 "#if / #elif <判断宏>" 后面紧跟的 #define MACHINE_MODEL_NO <数字> */
  const m = h.match(new RegExp('#(?:el)?if\\s+' + br + '\\b[^\\n]*\\n\\s*#define\\s+MACHINE_MODEL_NO\\s+(\\d+)'));
  if (!m) throw new Error('machine.h 里找不到 ' + br + ' 那一支的 MACHINE_MODEL_NO');
  const ver = get('HMI_VERSION');
  if (!/^\d+$/.test(ver)) throw new Error('machine.h 的 HMI_VERSION 不是数字');
  return `T5L51_A${m[1]}_V${String(parseInt(ver, 10)).padStart(3, '0')}.bin`;
}
const dst = pos[1] || path.join(SET_DIR, binName());

/*
 * 输出一行文字。
 * Keil 的 Build Output 窗口按 Windows 中文系统的默认编码 GBK 显示，Node 默认输出 UTF-8，
 * 中文会变成乱码（2026-10-12 用户发现）。所以 Keil 调用时加 --gbk，把这一行转成 GBK 字节再写出去。
 * Node 自带的 TextDecoder 只能把 GBK 解码成文字，不能反过来编码，
 * 这里把 GBK 的双字节码（首字节 0x81~0xFE，次字节 0x40~0xFE）全部解码一遍，
 * 建一张"字 → GBK 两字节"的反查表（约 2 万项，几毫秒）。ASCII 原样输出；
 * GBK 里没有的字（一般不会出现）输出成 '?'。
 */
function say(text) {
  if (!GBK) { console.log(text); return; }
  const dec = new TextDecoder('gbk'), map = new Map();
  for (let hi = 0x81; hi <= 0xfe; hi++)
    for (let lo = 0x40; lo <= 0xfe; lo++) {
      if (lo === 0x7f) continue;                    /* 0x7F 不是 GBK 的次字节 */
      const ch = dec.decode(Buffer.from([hi, lo]));
      if (ch.length === 1 && !map.has(ch)) map.set(ch, [hi, lo]);
    }
  const bytes = [];
  for (const ch of text + '\r\n') {
    const c = ch.codePointAt(0);
    if (c < 0x80) bytes.push(c);
    else bytes.push(...(map.get(ch) || [0x3f]));
  }
  process.stdout.write(Buffer.from(bytes));
}

const mem = new Map();
let base = 0, max = 0;
for (const line of fs.readFileSync(src, 'ascii').split(/\r?\n/)) {
  if (!line.startsWith(':')) continue;
  const b = Buffer.from(line.slice(1), 'hex');
  const sum = b.reduce((s, x) => (s + x) & 0xff, 0);
  if (sum !== 0) throw new Error('校验和错误: ' + line);
  const n = b[0], addr = b.readUInt16BE(1), type = b[3];
  if (type === 0) for (let i = 0; i < n; i++) { const a = base + addr + i; mem.set(a, b[4 + i]); if (a + 1 > max) max = a + 1; }
  else if (type === 2) base = b.readUInt16BE(4) << 4;
  else if (type === 4) base = b.readUInt16BE(4) << 16;
  else if (type === 1) break;
}
const out = Buffer.alloc(max, 0);
for (const [a, v] of mem) out[a] = v;

/* 写 bin：先删掉旧文件再新建，并把"创建时间"设成现在（用户 2026-10-12 要求，
 * 方便在文件属性里看创建时间就知道程序有没有更新）。
 * 只删再建不够：Windows 有"文件名隧道"机制，同名文件删掉后 15 秒内重建，
 * 会沿用旧文件的创建时间（实测确实不变）。Node 不能改创建时间，
 * 所以写完再调 Windows 自带的 PowerShell 设一次。路径通过环境变量传过去，
 * 避免中文路径在命令行里转码出错。设创建时间失败只提示，不影响 bin 本身 */
/* 同一个文件夹里只能留一个 OS 程序：先删掉所有旧的 T5L51*.bin（包括以前的 T5L51.bin
 * 和换机型 / 换版本号之前的 T5L51_A608_V100.bin 这类），否则 SD 卡里有两个 T5L51*.BIN，不知道屏会用哪个 */
for (const f of fs.readdirSync(path.dirname(dst)))
  if (/^T5L51.*\.bin$/i.test(f)) fs.unlinkSync(path.join(path.dirname(dst), f));
fs.writeFileSync(dst, out);
let made = '';
if (process.platform === 'win32') {
  const r = require('child_process').spawnSync('powershell.exe',
    ['-NoProfile', '-NonInteractive', '-Command',
     '$t = Get-Date; [IO.File]::SetCreationTime($env:HEX2BIN_DST, $t); $t.ToString("yyyy-MM-dd HH:mm:ss")'],
    { env: { ...process.env, HEX2BIN_DST: dst }, encoding: 'utf8' });
  made = r.status === 0 ? '，创建时间 ' + r.stdout.trim() : '（创建时间没设上，bin 已经写好）';
}
say(`${path.basename(src)} → ${dst} ${out.length} 字节${made}`);
