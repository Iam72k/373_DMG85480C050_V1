#!/usr/bin/env bash
# 全部页面 DGUS 资源一键重建（Git Bash：bash tools/html_export/make_all.sh）
# 机型：随机型变化的图（机型图标库，库号见 libs.mjs）三个机型都会生成，放在 DGUS_PROJECT/机型图标/<型号>/；
#       MACHINE=373（默认）/ PK / NW 只决定哪一个拷进 DWIN_SET。换机型：OS 改 MACHINE_X，DGUS 换这个库文件
# 运行前先关闭 DGUS 软件（它开着工程会锁住图片和 TFT 文件）。
# gen_ui 会改 OS 头文件 ui_res.h（三个机型通用），跑完要编译 OS 工程（Keil 编译成功后会自动跑 hex2bin 更新 T5L51_*.bin）；
# 然后在 DGUS 里打开工程点"生成"，得到 13TouchFile.bin / 14ShowFile.bin / 22_Config.bin。
set -eo pipefail
cd "$(dirname "$0")"
# DGUS 工程目录：按本脚本的位置算（工程 2026-10 从 D:\DIWEN_WORKSPACE 挪到 D:\wx_workSpace，写死的旧路径失效过），
# make_dgus.exe 要 Windows 路径，用 cygpath -w 转
PRJ="$(cygpath -w "$(cd ../../DGUS_PROJECT/373_DMG85480C050_DGUS_V100 && pwd)")"
DGUS='E:\work_soft\dgus_v7651软件\dgus_v7651'

node gen_home.mjs | tail -1        # 1. 原型 → 首页背景 + 200 个图标（约 2 分钟）
node gen_ui.mjs | tail -1         # 2. 其余 20 页：背景 + 界面图标 + OS 的 ui_res.h / ui_tab.c（约 4 分钟）
node home_dgus.mjs                 # 3. 首页布局 + 合并其余页面布局 → work/layout.json
node check_overlap.mjs             # 4. 检查触控区、同区域图标有没有互相压（有就停下）
node verify_home.mjs               # 4. 按布局拼图，和原型逐像素比，结果图在 work/verify/
node pack_icl.cjs                  # 5. 官方 ICL 库打包 32-背景.icl 和各图标库（库号见 libs.mjs，都在 Flash 前 16MB）
/c/Windows/Microsoft.NET/Framework/v4.0.30319/csc.exe -nologo -platform:x86 -out:work/make_dgus.exe \
  -r:"$DGUS\\DwinTerminal.dll" -r:System.Web.Extensions.dll -r:System.Drawing.dll make_dgus.cs
./work/make_dgus.exe "$PRJ" 'work\layout.json' | iconv -f GBK -t UTF-8   # 6. 写 TFT 页面文件和 DWprj.hmi
node ../hex2bin.js                 # 7. OS 程序 hex → DWIN_SET/T5L51_A<机型>_V<版本>.bin（如 T5L51_A565_V100.bin）
