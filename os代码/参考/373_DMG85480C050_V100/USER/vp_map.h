#ifndef __VP_MAP_H__
#define __VP_MAP_H__

/*
 * ============================================================================
 * vp_map.h —— 变量空间（VP）地址分配表
 * ============================================================================
 * 全工程用到的 VP 地址都集中登记在这里，避免两个模块用到同一块地址。
 * 地址单位是"字"（2 字节），和 DGUS 软件里填的地址一致。
 * ============================================================================
 */

/* ---------------- 系统变量 ---------------- */

/* 片内 Nor Flash 数据库读写命令，占 4 个字，见 store.c 的 flash_cmd */
#define VP_SYS_NOR_FLASH   0x0008

/* 页面切换 PIC_Set，占 2 个字：写 5A 01 <页号高> <页号低>，
 * GUI 核切完页会把 0x5A 自动清 0。见 task.c 的 page_switch */
#define VP_SYS_PAGE_CTRL   0x0084

/* ---------------- DGUS 页面号 ----------------
 * 页号 = DWIN_SET 里背景图文件名前面的数字（DWprj.hmi 的 [IMG] 段）
 */
#define PAGE_HOME_IDLE     1       /* 01_首页_准备前_橘                        */
#define PAGE_HOME_READY    2       /* 02_首页_准备后_蓝                        */
#define PAGE_HOME_SEL_XZ   3       /* 03_首页_调X缩放_橘：准备前选中 X 缩放卡片 */
#define PAGE_HOME_SEL_YZ   4       /* 04_首页_调Y缩放_橘                       */
#define PAGE_HOME_SEL_ST   5       /* 05_首页_调针数_橘                        */
#define PAGE_WELCOME_ZH    6       /* 06~09_欢迎页_01~04：中文欢迎页 4 帧      */
#define PAGE_WELCOME_EN    10      /* 10~13_欢迎页_EN_01~04：英文欢迎页 4 帧   */
#define WELCOME_FRAMES     4

/* ---------------- 首页界面变量 0x1000 ~ 0x10FF ----------------
 * DGUS 工程由 tools/dgus_home 生成，定义源头是 tools/dgus_home/spec.js，
 * 两边必须一致。取值含义详见 docs/首页DGUS接口说明.md
 */
#define VP_KEY             0x1000  /* 按键返回：DGUS 按下写键码（KEY_xxx），OS 处理完清 0 */
#define VP_LANG            0x1001  /* 语言：0 中文 1 英文（所有纯文字图标），由 K20 决定   */
#define VP_TOAST           0x1002  /* 提示条：0 不显示，TOAST_xxx + TOAST_LANG_OFS×语言    */
#define VP_PAT_SHAPE       0x1010  /* 当前花样的钉扣花型 0~12                             */
#define VP_PAT_LABEL       0x1011  /* 当前花样编号图标：0~4 = "1"~"5"，5~24 = "P1"~"P20"   */
#define VP_XZOOM           0x1012  /* X 缩放，单位 0.1：1~80                              */
#define VP_YZOOM           0x1013  /* Y 缩放，同上                                        */
#define VP_STITCH          0x1014  /* 针数 1~99                                           */
#define VP_SPEED           0x1015  /* 缝纫速度 rpm（艺术字）                              */
#define VP_PIECE           0x1016  /* 计件值（艺术字，无符号）                            */
#define VP_PIECE_SET       0x1017  /* 计件设定值 P27（艺术字，无符号）                    */
#define VP_PIECE_MODE      0x1018  /* 计件模式文字：模式（0 关闭 1 循环加 2 循环减）      */
                                   /*   + PIECE_MODE_LANG_OFS×语言                         */
#define VP_PIECE_KEYS      0x1019  /* 计件加减键：0 加减都能用 1 加键变淡（K19=0）     */
#define VP_TG1             0x101A  /* 开关 1 前加固：0 关 1 开                            */
#define VP_TG2             0x101B  /* 开关 2 后加固：0 关 1 开                            */
#define VP_TG3             0x101C  /* 开关 3：0/1 机头灯关/开，2 结束重针（东昂）         */
#define VP_TG4             0x101D  /* 开关 4：0/1 扫线关/开，2 压脚（东昂）               */
#define VP_QS1             0x101E  /* 快捷花样 1~5（连续 5 个字）：                       */
                                   /*   花型 + 13×选中；东昂的 4、5 号再 +26              */

/* VP_KEY 的键码 */
#define KEY_DK             0x01    /* 对孔                   */
#define KEY_CHOICE         0x02    /* 花样选择               */
#define KEY_EDIT           0x03    /* 花样编辑               */
#define KEY_DISC           0x04    /* 大纽扣（同花样选择）   */
#define KEY_SEL_XZ         0x05    /* X 缩放卡片             */
#define KEY_SEL_YZ         0x06    /* Y 缩放卡片             */
#define KEY_SEL_ST         0x07    /* 针数卡片               */
#define KEY_ADJ_DEC        0x08    /* 速度行 -               */
#define KEY_ADJ_INC        0x09    /* 速度行 +               */
#define KEY_PC_DEC         0x0A    /* 计件 -                 */
#define KEY_PC_INC         0x0B    /* 计件 +                 */
#define KEY_PC_CLR         0x0C    /* 计件清零               */
#define KEY_TG1            0x0D    /* 开关 1~4：0x0D~0x10    */
#define KEY_TG4            0x10
#define KEY_QS1            0x11    /* 快捷花样 1~5：0x11~0x15 */
#define KEY_QS5            0x15
#define KEY_READY          0x16    /* 准备（缝纫机机头）     */
#define KEY_MENU           0x17    /* 菜单                   */
#define KEY_WELCOME_SKIP   0x18    /* 欢迎页：点屏幕跳过     */

/* 语言：VP_LANG 的取值；带语言的变量 = 基础值 + 偏移 × 语言 */
#define LANG_ZH            0
#define LANG_EN            1
#define TOAST_LANG_OFS     6       /* 提示条：中文 1~6，英文 7~12 */
#define PIECE_MODE_LANG_OFS 3      /* 计件模式文字：中文 0~2，英文 3~5 */

/* VP_TOAST 的提示编号 */
#define TOAST_NONE         0
#define TOAST_DK_NEED_READY 1      /* 对孔需要先准备                               */
#define TOAST_LOCKED       2       /* 已准备：只能调速度……请先取消准备             */
#define TOAST_PC_NEED_READY 3      /* 计件加减需要先准备                           */
#define TOAST_READY_ON     4       /* 已准备，允许运行                             */
#define TOAST_READY_OFF    5       /* 已取消准备                                   */
#define TOAST_PC_DEC_ONLY  6       /* 当前设置只能减计件（K19=0 时按计件加）        */

/* ---------------- 需要保存到 Flash 的数据块 ----------------
 * 参数 + 花样整块读写 Flash，布局见 store.h。
 * 0x3000 ~ 0x326F 全部预留给它，不要放别的东西。
 */
#define VP_STORE_BASE      0x3000

#endif
