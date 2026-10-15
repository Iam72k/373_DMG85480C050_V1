// 用 DGUS 安装目录里的官方 ICL 生成库打包：node pack_icl.js   （先 node home_dgus.mjs 生成 work/layout.json）
//   DWIN_SET/32-背景.icl      ← 全部页面背景（ID = 页号），背景 JPG 同时复制进 DWIN_SET（DGUS 工程按 [IMG] 段从这里找）
//   DWIN_SET/<库号>_首页图标.icl        ← image/首页图标/NNN_*.jpg（ID = 文件名前 3 位）
//   DWIN_SET/<库号>_界面图标[_EN].icl   ← image/界面图标/NNNN_*.jpg，按语言分库（中文库含数字字形）
//   机型图标/<型号>/<库号>_机型图标[_EN].icl ← image/机型图标/<型号>/NNNN_*.jpg（三个机型各一套），当前机型的拷进 DWIN_SET
// 库号、文件名在 libs.mjs 里定义，经 work/layout.json 的 libs / libFiles / reserved 传过来。
// 打包完检查 Flash 占用：库之间、和 13/14/22 等固定位置不能重叠，不能用 0 号，不能超出第一片（63）。
// 原理：ICLGenerator.exe（.NET 5）启动时通过 DOTNET_STARTUP_HOOKS 加载 icl_hook.dll，
// 钩子直接调用它内部的 DGUSCommon.Tools.IclFileBuilder 生成 ICL，然后退出，不弹界面。
// 取自旧工程 373_DMG85480C050_03WTRZ07A_PROJECT/tools/dgus_home/pack_icl.js。
const fs = require('fs');
const path = require('path');
const { execFileSync } = require('child_process');

const PRJ = path.resolve(__dirname, '../../DGUS_PROJECT/373_DMG85480C050_DGUS_V100');
const OUT = path.join(__dirname, 'work');
const GEN = 'E:\\work_soft\\dgus_v7651软件\\dgus_v7651\\TOOL\\multiLanguage\\ICL\\ICLGenerator.exe';
const CSC = 'C:\\Windows\\Microsoft.NET\\Framework\\v4.0.30319\\csc.exe';
const HOOK_SRC = path.join(__dirname, 'icl_hook.cs');
const HOOK = path.join(OUT, 'icl_hook.dll');
const L = JSON.parse(fs.readFileSync(path.join(OUT, 'layout.json'), 'utf8'));

if (!fs.existsSync(HOOK) || fs.statSync(HOOK).mtimeMs < fs.statSync(HOOK_SRC).mtimeMs)
  execFileSync(CSC, ['-nologo', '-target:library', '-out:' + HOOK, HOOK_SRC], { stdio: 'inherit' });

function pack(outFile, items) {
  const job = path.join(OUT, path.basename(outFile) + '.job.txt');
  fs.writeFileSync(job, ['out=' + outFile, ...items.map(([id, f]) => id + '\t' + f)].join('\r\n'), 'utf8');
  try { fs.unlinkSync(job + '.log'); } catch {}
  try {
    execFileSync(GEN, [], { env: { ...process.env, DOTNET_STARTUP_HOOKS: HOOK, ICL_JOB: job }, stdio: 'ignore', timeout: 600000 });
  } catch (e) { /* 退出码非 0 时看日志 */ }
  const log = fs.existsSync(job + '.log') ? fs.readFileSync(job + '.log', 'utf8').trim() : '(没有日志)';
  console.log(path.basename(outFile), '→', log, fs.existsSync(outFile) ? (fs.statSync(outFile).size / 1024).toFixed(0) + ' KB' : '未生成');
  if (!/Save ret 0/.test(log)) process.exit(1);
}

const SET = path.join(PRJ, 'DWIN_SET');
const LIBS = L.libs, FILES = L.libFiles;
if (!LIBS || !FILES) { console.log('layout.json 里没有 libs / libFiles，先跑 node home_dgus.mjs'); process.exit(1); }
const MACHINE_LIBS = new Set(LIBS.machine);

/* 删掉 DWIN_SET 里库号改过以前的旧图标库：不删的话下载时旧文件还会写进屏，
 * 可能正好压在别的库或 13/14/22 这些固定文件上 */
const want = new Set(Object.values(FILES));
const ICL_RE = /^\d+_(首页|界面|机型)图标(_EN|_L3|_L4)?\.icl$/;
for (const f of fs.readdirSync(SET))
  if (ICL_RE.test(f) && !want.has(f)) { fs.unlinkSync(path.join(SET, f)); console.log('删除旧图标库', f); }

/* 背景 */
for (const p of L.pages) fs.copyFileSync(p.src, path.join(SET, p.file + '.jpg'));
pack(path.join(SET, '32-背景.icl'), L.pages.map(p => [p.id, path.join(SET, p.file + '.jpg')]));

/* 首页库、界面库（按库号分组，每组一个 ICL）；机型库在下面按机型打 */
const byLib = new Map();
for (const i of L.icons) if (!MACHINE_LIBS.has(i.lib)) (byLib.get(i.lib) || byLib.set(i.lib, []).get(i.lib)).push(i);
for (const [lib, list] of byLib) {
  if (!FILES[lib]) { console.log('库号 ' + lib + ' 在 libs.mjs 里没有文件名'); process.exit(1); }
  pack(path.join(SET, FILES[lib]), list.map(i => [i.id, i.file]));
}

/* 机型图标库：三个机型各打一套同名库放在 DGUS_PROJECT/机型图标/<型号>/（每种语言一个库），
 * 当前机型（环境变量 MACHINE，默认通用）的再拷一份进 DWIN_SET。换机型时把对应型号文件夹里的库拷进 DWIN_SET */
const MODEL = { '373': 'A565', PK: 'A608', NW: 'A622' }[process.env.MACHINE || '373'];
for (const [model, list] of Object.entries(L.machineIcons || {})) {
  if (!list.length) continue;
  const dir = path.join(PRJ, '机型图标', model);
  fs.mkdirSync(dir, { recursive: true });
  for (const f of fs.readdirSync(dir)) if (ICL_RE.test(f) && !want.has(f)) fs.unlinkSync(path.join(dir, f));
  for (const lib of LIBS.machine) {
    const part = list.filter(i => i.lib === lib);
    if (!part.length) continue;
    pack(path.join(dir, FILES[lib]), part.map(i => [i.id, i.file]));
    if (model === MODEL) fs.copyFileSync(path.join(dir, FILES[lib]), path.join(SET, FILES[lib]));
  }
}

/* ---- 检查 Flash 占用：每个文件占 ceil(大小 / 256KB) 个 ID ----
 * 2026-09-30 的两次教训：
 *   图标库放在 12~27 时压掉了 13 号触控、14 号变量、22 号初始化文件 → 触摸失效、图标全不显示；
 *   机型库放在 64 号 → 屏上不显示（这块屏只有一片 16MB Flash，64 号以后不存在）。所以图标库只能在 1~63，且不能重叠 */
const ID_SIZE = 256 * 1024;
const used = (L.reserved || []).map(([a, b, n]) => ({ a, b, n }));
const add = (file, n, icon) => { const id = parseInt(path.basename(file), 10), k = Math.ceil(fs.statSync(file).size / ID_SIZE); used.push({ a: id, b: id + k - 1, n, icon }); };
add(path.join(SET, '32-背景.icl'), '背景 32-背景.icl');
for (const f of want) if (fs.existsSync(path.join(SET, f))) add(path.join(SET, f), f, true);
for (const m of Object.keys(L.machineIcons || {})) for (const lib of LIBS.machine) {
  const f = path.join(PRJ, '机型图标', m, FILES[lib]);
  if (fs.existsSync(f)) add(f, m + ' ' + FILES[lib], true);
}
let bad = 0;
for (let i = 0; i < used.length; i++) for (let j = i + 1; j < used.length; j++) {
  const x = used[i], y = used[j];
  if (x.n.split(' ').pop() === y.n.split(' ').pop()) continue;      /* 各机型的同名库本来就放同一位置 */
  if (x.a <= y.b && y.a <= x.b) { console.log('Flash 重叠：' + x.n + ' ' + x.a + '~' + x.b + ' × ' + y.n + ' ' + y.a + '~' + y.b); bad++; }
}
for (const x of used) {
  if (x.icon && x.a === 0) { console.log('图标库不能用 0 号（0 在 DGUS 里表示用背景库）：' + x.n); bad++; }
  if (x.b > 63) { console.log('超出 16MB Flash（这块屏只有 16MB，只能用 0~63）：' + x.n + ' ' + x.a + '~' + x.b); bad++; }
}
const seen = new Set();
console.log('Flash 占用：' + used.filter(x => !seen.has(x.a + '_' + x.b) && seen.add(x.a + '_' + x.b)).sort((p, q) => p.a - q.a).map(x => x.a + '~' + x.b + ' ' + x.n).join('，'));
if (bad) process.exit(1);
