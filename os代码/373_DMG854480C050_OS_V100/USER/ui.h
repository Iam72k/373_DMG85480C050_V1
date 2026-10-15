#ifndef __UI_H__
#define __UI_H__
#include "sys.h"
#include "ui_res.h"

/*
 * ============================================================================
 * ui.h —— 页面管理（首页以外的页面）
 * ============================================================================
 * 页面跳转、返回、颜色（D1）规则照 UI素材/界面跳转原型.html 的 open / back / theme：
 *   橘色页 = 禁止运行（D1=1），蓝色页 = 允许运行（D1=0）
 *   "跟随"的页面（菜单、加固缝、系统设置、计件、监控、版本、密码）和首页一样看准备状态
 *   参数修改页跟随它的上一页
 * 页面资源编号（页号、VP、键码、图标序号）在自动生成的 ui_res.h，
 * 每页的逻辑在 pg_patt.c（花样）、pg_param.c（参数类）、pg_sys.c（菜单、维护、调试、故障）。
 * ============================================================================
 */

/* 页面编号（页面栈里存它） */
#define UI_HOME     0
#define UI_CHOICE   1
#define UI_EDIT     2
#define UI_DK       3
#define UI_MENU     4
#define UI_PLIST    5
#define UI_PEDIT    6
#define UI_PWD      7
#define UI_TACK     8
#define UI_PIECE    9
#define UI_SYS      10
#define UI_MON      11
#define UI_VER      12
#define UI_DBG      13
#define UI_PEDAL    14
#define UI_ANGLE    15
#define UI_ACT      16
#define UI_ORIGIN   17
#define UI_RESET    18
#define UI_ERR      19
#define UI_ALARM    20
#define UI_COUNT    21

/* 打开页面时带的参数（ui_arg）：参数列表的级别、参数修改的参数号、密码的目标、动作测试的项目 */
#define LV_P1       0
#define LV_P2       1
#define LV_P3       2
#define LV_YJ       3       /* 压脚参数组（东昂首页开关 4） */
extern u16 ui_arg;

/* 字段：FD_xxx（ui_res.h）展开成 "VP, 字符数, 对齐, 字形" 四个参数；
 * idx = 同名字段的第几个（页面上有多个时），set = SET_DEF 用默认字形，否则用给定字形（例如选中时的黄底字） */
#define SET_DEF     0xFFFF
#define DEG         '^'     /* 在字符串里代表 "°" */
void fd_str(u16 vp, u8 n, u8 al, u16 set, u8 idx, u16 set2, const char *s);
void fd_int(u16 vp, u8 n, u8 al, u16 set, u8 idx, u16 set2, s32 v);
/* 把整数写成字符串（带负号），返回写入的字符数。buf 至少 12 字节 */
u8   str_int(char *buf, s32 v);

void ui_init(void);                 /* 上电初始化（home_init 之后） */
void ui_open(u8 id, u16 arg);       /* 打开新页面，压栈 */
void ui_replace(u8 id, u16 arg);    /* 替换当前页（密码正确后换成参数列表） */
void ui_back(void);                 /* 返回上一页 */
void ui_home(void);                 /* 回首页，清空页面栈 */
u8   ui_cur(void);
u8   ui_prev(void);                 /* 栈里上一页（参数修改页取颜色用） */
u8   ui_run_theme(void);            /* 当前页是否蓝色（允许运行） */
void ui_toast(u8 ts);               /* 全局提示条，TS_xxx */
void ui_redraw(void);               /* 立即刷新当前页（按键后调用） */

void ui_tick_10ms(void);
void ui_tick_50ms(void);

/* 二级 / 三级参数入口：本次上电已经输对过密码就直接进参数列表，否则先进密码页（pg_param.c） */
void pwd_goto(u8 lv);

/* 故障页按过"清除故障"：1 = 本页改为允许运行（D1=0），由主控决定能不能清除（pg_sys.c） */
extern u8 err_allow;

/* 下面是各页面模块提供的函数，由 ui.c 分派 */
void choice_enter(void);  void choice_key(u16 k);  void choice_show(void);  void choice_leave(void);
void edit_enter(void);    void edit_key(u16 k);    void edit_show(void);    void edit_leave(void);
void dk_enter(void);      void dk_key(u16 k);      void dk_show(void);      void dk_leave(void);
void menu_key(u16 k);     void menu_show(void);
void plist_enter(void);   void plist_key(u16 k);   void plist_show(void);
void pedit_enter(void);   void pedit_key(u16 k);   void pedit_show(void);
void pwd_enter(void);     void pwd_key(u16 k);     void pwd_show(void);
void tack_key(u16 k);     void tack_show(void);
void piece_key(u16 k);    void piece_show(void);
void sys_key(u16 k);      void sys_show(void);
void mon_show(void);
void ver_show(void);
void dbg_key(u16 k);      void dbg_leave(void);
void pedal_leave(void);
void pedal_enter(void);   void pedal_key(u16 k);   void pedal_show(void);
void angle_enter(void);   void angle_key(u16 k);   void angle_show(void);   void angle_leave(void);
void act_enter(void);     void act_key(u16 k);     void act_show(void);     void act_leave(void);
void origin_enter(void);  void origin_key(u16 k);  void origin_show(void);  void origin_leave(void);
void reset_key(u16 k);
void err_key(u16 k);      void err_show(void);
void alarm_key(u16 k);

/* 页面号：页组起点 + 语言 × 本组页数 + 变体（语言取 ui_lang()，中文 / 英文都已出图） */
u16  ui_page_no(u16 base, u8 n, u8 variant);
/* 跟随准备状态的页面用：蓝 1 橘 0 */
u8   ui_theme_idx(void);

/* 常用小工具 */
u8   ui_patt_no(void);              /* 当前花样号 1~23（参数 K255） */
s32  ui_clamp(s32 v, s32 lo, s32 hi);
void ui_param_send(u16 no);         /* 下发参数（B2；111/112 按开关门控；133/134/57/130 另加 B4） */
void apply_backlight(void);         /* 按 P24 设置屏幕背光亮度，马上生效（pg_param.c） */

/*
 * 数值加减键长按连发（用户 2026-09-30 要求，原型和原程序都没有）
 *   各页处理加减键时先调 ui_repeat_arm(键码)，再用 ui_step_mul() 乘步距，最后照常限幅。
 *   手指按住不放：0.5 秒后每 0.1 秒自动再按一次；按住越久步幅越大（1 秒 ×2、2 秒 ×5、3 秒起 ×10 封顶）。
 *   抬手或手指滑出按键就停。连发是把键码写回 VP_KEY，走和真按键一样的处理流程。
 */
void ui_repeat_arm(u16 key);        /* 登记加减键：真按下时从头计时，连发触发的不重置 */
s8   ui_step_mul(void);             /* 当前步幅倍数 1 / 2 / 5 / 10 */
/* 加减键改值后的下发：按住加减键期间先记下，松手（或滑出按键）时只发一次最终值；没按着时立即发 */
void ui_send_param(u16 no);         /* 代替 ui_param_send */
void ui_send_pattern(void);         /* 代替 proto_send_pattern（A1） */

/*
 * 按住一段时间才生效的键（东昂首页"结束重针"按住 3 秒，原程序 KEY_JSCZ_3S；用户 2026-10-04 定）
 *   页面处理这个键时调 ui_hold(键码, 毫秒)：刚按下返回 0（只开始计时，这次不执行）；
 *   手指一直按着、没滑出按键，到时间 OS 把同一个键码写回 VP_KEY，页面再处理到它时返回 1（执行）。
 *   中途抬手或滑出就作废，什么都不做（和原程序短按不响应一样）。
 */
u8   ui_hold(u16 key, u16 ms);      /* 返回 1 = 已按住够时间，执行；0 = 刚按下，先别执行 */


#endif
