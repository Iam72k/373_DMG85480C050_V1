#ifndef __VP_MAP_H__
#define __VP_MAP_H__

/*
 * ============================================================================
 * vp_map.h —— 变量空间（VP）地址、DGUS 页号、按键码分配表
 * ============================================================================
 * 全工程用到的 VP 地址都集中登记在这里，避免两个模块用到同一块地址。
 * 地址单位是"字"（2 字节），和 DGUS 软件里填的地址一致。
 * 新页面做到哪一页，就在这里补上它的页号、变量和键码。
 * ============================================================================
 */

/* ---------------- 系统变量 ---------------- */

/* 片内 Nor Flash 数据库读写命令，占 4 个字，见 store.c 的 flash_cmd */
#define VP_SYS_NOR_FLASH   0x0008

/* 页面切换 PIC_Set，占 2 个字：写 5A 01 <页号高> <页号低>，
 * GUI 核切完页把 0x5A 自动清 0，见 task.c 的 page_switch */
#define VP_SYS_PAGE_CTRL   0x0084

/* ---------------- DGUS 页号 ----------------
 * 页号 = DGUS 工程 image 文件夹里背景图文件名前面的数字。
 * 每组页面按 4 种语言（lang.h 的 LANG_SLOTS）分段预留：页号 = 组起点 + 语言 × 每种语言页数 + 组内序号。
 * 0 中文 1 英文，2、3 预留给以后的语言（没出图前 ui_lang() 不会返回它们）。
 */
#define PAGE_WELCOME       0       /* 0~3：欢迎页 4 帧，所有语言共用（2026-10-01 改，画面没有文字）；
                                    * 4~15 不用（原来是每种语言各 4 帧，编号保留，首页仍从 16 开始）。
                                    * 第 1 帧放在 0 号页：屏上电默认显示 0 号页，OS 还在读 Flash 时第一帧就已经亮了 */
#define WELCOME_FRAMES     4       /* 欢迎页帧数                           */

#define PAGE_HOME          16      /* 16~35：首页，每种语言 5 页（16~20 中文，21~25 英文，26~35 预留） */
#define PAGE_HOME_PER_LANG 5
#define PAGE_HOME_IDLE     0       /* 组内序号：准备前（橘，D1 禁止运行）   */
#define PAGE_HOME_READY    1       /*           准备后（蓝，D1 允许运行）   */
#define PAGE_HOME_SEL_XZ   2       /*           准备前选中 X 卡片，速度行调 X */
#define PAGE_HOME_SEL_YZ   3       /*           准备前选中 Y 卡片           */
#define PAGE_HOME_SEL_ST   4       /*           准备前选中针数卡片          */

#define PAGE_NEXT          36      /* 以后的页面从这里开始                  */

/* ---------------- 按键 0x1000 ----------------
 * 所有页面的按键都用 DGUS"按键值返回"控件，按下把键码写进 VP_KEY，
 * OS 读出来处理完写回 0。同一时刻只显示一页，所以全工程共用这一个变量。
 * 键码按页面分段，高字节 = 页面组，低字节 = 组内序号，不同页不会重码：
 *   0x00xx 欢迎页    0x01xx 首页
 */
#define VP_KEY             0x1000

#define KEY_NONE           0x0000
#define KEY_WELCOME_SKIP   0x0001  /* 欢迎页：点屏幕任意位置跳过 */

#define KEY_H_DK           0x0101  /* 首页：对孔                     */
#define KEY_H_PATSET       0x0102  /* 首页：花样设置                 */
#define KEY_H_PIECE        0x0103  /* 首页：计件区（进计件设置）     */
#define KEY_H_SEL_XZ       0x0104  /* 首页：X 卡片                   */
#define KEY_H_SEL_YZ       0x0105  /* 首页：Y 卡片                   */
#define KEY_H_SEL_ST       0x0106  /* 首页：针数卡片                 */
#define KEY_H_TG1          0x0107  /* 首页：开关 1~4，0x0107~0x010A  */
#define KEY_H_TG4          0x010A
#define KEY_H_DEC          0x010B  /* 首页：速度行 -                 */
#define KEY_H_INC          0x010C  /* 首页：速度行 +                 */
#define KEY_H_QS1          0x010D  /* 首页：快捷花样 1~3，0x010D~0x010F */
#define KEY_H_QS3          0x010F
#define KEY_H_READY        0x0110  /* 首页：准备（缝纫机机头）       */
#define KEY_H_MENU         0x0111  /* 首页：菜单                     */

/* ---------------- 首页显示变量 0x1010 ~ 0x102F ----------------
 * 图标类变量：值 = 首页图标库（image/首页图标）里的图标序号，
 *             ICON_NONE 表示不显示（超出控件的 V_Max，DGUS 不画）
 * 艺术字变量：值 = 数值（整数）
 */
#define VP_H_DISC          0x1010  /* 图标：大纽扣                         */
#define VP_H_PLAB          0x1011  /* 图标：P 号（控件排在大纽扣后面）     */
#define VP_H_TG1           0x1012  /* 图标：开关 1~4，0x1012~0x1015         */
#define VP_H_QS_FRAME1     0x1016  /* 图标：快捷花样底框 1~3，0x1016~0x1018 */
#define VP_H_QS_DISC1      0x1019  /* 图标：快捷花样纽扣 1~3，0x1019~0x101B（排在底框后面） */
#define VP_H_PIECE1        0x101C  /* 图标：计件 5 位数字，万位~个位，0x101C~0x1020 */
#define VP_H_TOAST         0x1021  /* 图标：提示条（控件排在最后，盖在最上面） */
/* X、Y 缩放固定"一位整数.一位小数"（0.1~8.0），每个用三个变量图标：整数位、小数点、小数位，
 * 值 = 卡片数字图标序号（白底 / 选中黄底 / 锁定底三套里按状态取） */
#define VP_H_XZ_I          0x1022  /* 图标：X 整数位；+1 小数点，+2 小数位 */
#define VP_H_YZ_I          0x1025  /* 图标：Y 整数位；+1 小数点，+2 小数位 */
#define VP_H_ST            0x1028  /* 艺术字：针数，2 位居中                */
#define VP_H_SPEED         0x1029  /* 艺术字：缝纫速度，4 位右对齐（8、9 号页） */
#define VP_H_ADJ_I         0x102A  /* 图标：速度行调整值整数位；+1 小数点，+2 小数位（10、11 号页） */
#define VP_H_ADJ_ST        0x102D  /* 艺术字：速度行调整针数，2 位居中（12 号页） */

#define ICON_NONE          0xFFFF

/* ---------------- 需要保存到 Flash 的数据块 ----------------
 * 参数 + 花样整块读写 Flash，布局见 store.h。
 * 0x3000 ~ 0x326F 全部预留给它，不要放别的东西。
 */
#define VP_STORE_BASE      0x3000

#endif
