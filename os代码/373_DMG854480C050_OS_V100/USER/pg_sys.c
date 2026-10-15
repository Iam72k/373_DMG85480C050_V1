#include "ui.h"
#include "vp.h"
#include "vp_map.h"
#include "task.h"
#include "param.h"
#include "store.h"
#include "proto.h"
#include "home.h"

/*
 * ============================================================================
 * pg_sys.c —— 功能菜单、监控、版本信息、系统调试（踏板 / 角度 / 动作 / 原点）、
 *             恢复出厂、故障、计件报警
 * ============================================================================
 * 行为照 UI素材/界面跳转原型.html 对应页面和 A.go / trig / astart / astop / psample / psave2 /
 * doreset / errclr / alarmok，参考原 GD32 程序 SysTest.c、SysPop.c
 * （DOC/原GD代码功能分析.md 6.6~6.10）。
 * ============================================================================
 */



/* ============================================================================
 * 功能菜单（原型 menu + MENU_FN / MENU_CFG / A.mslot）
 * 【按机型配置跳转格】（用户 2026-10-01 要求）参数 / 快捷设置 / 维护三组各 6 格（3 列 × 2 行），共 18 格。
 * 每格放哪个功能由下面的 MENU_CFG 决定，三个机型各一张表；空格（MF_NONE）只显示底色，按了不响应。
 * 以后加新功能页：MF_xxx 加在 MF_COUNT 前面（顺序要和原型 MENU_FN、ui_spec.mjs 的 MENU_FN 一致），
 * 原型 MENU_FN / MENU_CFG 和 ui_spec 补上后重新出图，再在 menu_go() 里加跳转，最后把它填进本机型的表。
 * 进入限制和原型 A.go 一样：
 *   - 准备后不能进参数设置（提示"请先取消准备再进入参数设置"）
 *   - 计件设置要先准备（提示"请先准备再进入计件设置"）
 *   - 系统调试、恢复出厂准备后不能进（提示"请先取消准备再进入系统调试 / 再恢复出厂"）：
 *     原程序进这两页都发 D1 禁止运行（vModeChoiceEnter / vSetDftEnter），页面一直是橙色；
 *     2026-10-01 测试反馈"准备后进去要蓝色"，用户定为准备后不让进
 * ============================================================================
 */

/* 跳转格的功能编号 = 格子图在每种底色里的状态序号（0 = 空格） */
#define MF_NONE     0       /* 空格：只显示底色 */
#define MF_P1       1       /* 一级参数 */
#define MF_P2       2       /* 二级参数（要密码） */
#define MF_P3       3       /* 三级参数（要密码） */
#define MF_PIECE    4       /* 计件设置 */
#define MF_TACK     5       /* 加固缝 */
#define MF_SYS      6       /* 系统设置 */
#define MF_JSCZ     7       /* 结束重针（P112 参数修改） */
#define MF_VER      8       /* 版本信息 */
#define MF_DBG      9       /* 系统调试 */
#define MF_RESET    10      /* 恢复出厂 */
#define MF_MON      11      /* 监控 */
#define MF_COUNT    12      /* 每种底色的状态数（含空格） */

#define MENU_SLOTS  18      /* 3 组 × 6 格 */

/* 键码 mslot:0~17 由生成器按出现顺序连续编号，menu_key 用"键码 - 第 0 格键码"算格子号，这里检查确实连续 */
#if (KY_MENU_MSLOT_17 - KY_MENU_MSLOT_0) != (MENU_SLOTS - 1)
#error "功能菜单跳转格键码不连续，检查 ui_res.h"
#endif

/* 各机型的菜单配置：每行一组 6 格，从左到右、从上到下（和原型 MENU_CFG 保持一致） */
static const u8 code MENU_CFG[MENU_SLOTS] = {
#if MACHINE_PK
	/* 东昂 A608 */
	MF_P1,    MF_P2,   MF_P3,   MF_NONE, MF_NONE, MF_NONE,      /* 参数 */
	MF_PIECE, MF_TACK, MF_SYS,  MF_JSCZ, MF_NONE, MF_NONE,      /* 快捷设置 */
	MF_VER,   MF_DBG,  MF_RESET, MF_MON, MF_NONE, MF_NONE       /* 维护 */
#elif MACHINE_NW
	/* 纽王 A622 */
	MF_P1,    MF_P2,   MF_P3,   MF_NONE, MF_NONE, MF_NONE,      /* 参数 */
	MF_PIECE, MF_TACK, MF_SYS,  MF_NONE, MF_NONE, MF_NONE,      /* 快捷设置 */
	MF_VER,   MF_DBG,  MF_RESET, MF_MON, MF_NONE, MF_NONE       /* 维护 */
#else
	/* 通用 A565 */
	MF_P1,    MF_P2,   MF_P3,   MF_NONE, MF_NONE, MF_NONE,      /* 参数 */
	MF_PIECE, MF_TACK, MF_SYS,  MF_NONE, MF_NONE, MF_NONE,      /* 快捷设置 */
	MF_VER,   MF_DBG,  MF_RESET, MF_MON, MF_NONE, MF_NONE       /* 维护 */
#endif
};

/*
 * 打开一个功能（原型 A.go）
 *   fn：MF_xxx；MF_NONE 或未知编号不做任何事
 */
static void menu_go(u8 fn)
{
	u8 rd = home_ready();

	/* 用户 2026-10-06 / 10-07 定：
	 *   磨合中（已准备且 P25 = 1）：只有版本信息、监控、系统设置能进（系统设置里只能改 P25、P26），
	 *                              其他提示"磨合运行中，无效动作"
	 *   主控运行中（没磨合）：只有版本信息、监控能进，其他提示"主控运行中，面板部分功能锁定"
	 * 运行结束 / 关了磨合以后照原来的规则 */
	if (fn != MF_NONE && fn != MF_VER && fn != MF_MON)
	{
		if (home_aging())
		{
			if (fn != MF_SYS)
			{
				ui_toast(TS_AGING_BUSY);
				return;
			}
		}
		else if (home_running())
		{
			ui_toast(TS_RUN_BUSY);
			return;
		}
	}

	switch (fn)
	{
	case MF_P1:
	case MF_P2:
	case MF_P3:
		if (rd)
		{
			ui_toast(TS_PARAM_UNREADY);
			break;
		}
		if (fn == MF_P1)
			ui_open(UI_PLIST, LV_P1);
		else
			pwd_goto(fn == MF_P2 ? LV_P2 : LV_P3);
		break;
	case MF_PIECE:
		if (!rd)
			ui_toast(TS_PIECE_READY);
		else
			ui_open(UI_PIECE, 0);
		break;
	case MF_TACK:  ui_open(UI_TACK, 0);     break;
	case MF_SYS:   ui_open(UI_SYS, 0);      break;
	case MF_JSCZ:  ui_open(UI_PEDIT, 112);  break;   /* 只有配置里放了它的机型（东昂）才按得到 */
	case MF_VER:   ui_open(UI_VER, 0);      break;
	case MF_DBG:
		/* 上电没找到初始位置不让进系统调试（电机角度测试等都要机器在初始位置），提示重新上电（用户 2026-10-14 定） */
		if (proto_home_pos() == HP_FAIL)
			ui_toast(TS_HOME_FAIL);
		else if (rd)
			ui_toast(TS_DBG_UNREADY);
		else
			ui_open(UI_DBG, 0);
		break;
	case MF_RESET:
		if (rd)
			ui_toast(TS_RESET_UNREADY);
		else
			ui_open(UI_RESET, 0);
		break;
	case MF_MON:   ui_open(UI_MON, 0);      break;
	default: break;                                  /* MF_NONE：空格不响应 */
	}
}

/*
 * 功能菜单按键：返回键由 ui.c 统一处理；跳转格按本机型配置表找功能
 *   k：键码（KY_MENU_xxx）
 */
void menu_key(u16 k)
{
	if (k >= KY_MENU_MSLOT_0 && k <= KY_MENU_MSLOT_17)
		menu_go(MENU_CFG[k - KY_MENU_MSLOT_0]);
}

/*
 * 功能菜单显示：切页（语言 × 底色）、右上角花样号、18 个跳转格按配置表写图标状态
 */
void menu_show(void)
{
	u8 th = ui_theme_idx();             /* 橘 0 / 蓝 1，看准备状态 */
	u8 i;

	page_switch(ui_page_no(PG_MENU, PG_MENU_N, th));
	vp_set(VP_MENU_BADGE, (u16)(IC_MENU_BADGE + th * PATT_COUNT + ui_patt_no() - 1));
	for (i = 0; i < MENU_SLOTS; i++)
		vp_set((u16)(VP_MENU_TILE + i), (u16)(IC_MENU_TILE + th * MF_COUNT + MENU_CFG[i]));
}


/* ============================================================================
 * 监控（原型 mon，原程序 vSys_Suv）
 * 主轴速度、母线电压、踏板电压、上停针角度、主轴型号，都取主控 C2 应答；
 * 主控状态字三格：运行中（bit1）、初始位置（bit2）、一次缝纫完成（bit0），亮 = 黄色。
 * ============================================================================
 */
void mon_show(void)
{
	u8 th = ui_theme_idx(), n;
	char b[12];

	page_switch(ui_page_no(PG_MON, PG_MON_N, th));
	fd_int(FD_MON_SPD, 0, SET_DEF, main_state.speed);
	n = str_int(b, main_state.bus_volt);
	b[n++] = 'V';
	b[n] = 0;
	fd_str(FD_MON_VAL, 0, SET_DEF, b);
	fd_int(FD_MON_VAL, 1, SET_DEF, main_state.pedal_volt);
	n = str_int(b, (s16)main_state.stop_angle);
	b[n++] = DEG;
	b[n] = 0;
	fd_str(FD_MON_VAL, 2, SET_DEF, b);
	fd_int(FD_MON_VAL, 3, SET_DEF, main_state.main_model);
	/* 状态格：第 i 格图 = IC + i×2 + 亮 */
	vp_set(VP_MON_ST + 0, (u16)(IC_MON_ST + 0 + ((main_state.sew_status & SEW_RUNNING) ? 1 : 0)));
	vp_set(VP_MON_ST + 1, (u16)(IC_MON_ST + 2 + ((main_state.sew_status & SEW_AT_HOME) ? 1 : 0)));
	vp_set(VP_MON_ST + 2, (u16)(IC_MON_ST + 4 + ((main_state.sew_status & SEW_ONCE_DONE) ? 1 : 0)));
}


/* ============================================================================
 * 版本信息（原型 ver，原程序监控页 1）
 *   操作面板   A{机型 565/608/622} - V{面板版本}
 *   主控程序   S{主轴番号，为 0 显示 399} - V{主轴版本}
 *   步进程序   S{步进番号，为 0 显示 400，东昂 476} - V{步进版本}
 *   步进扩展板 S{番号} - V{版本}，番号为 0 表示没有扩展板，不显示
 * ============================================================================
 */
#if MACHINE_PK
#define STEP_DSP_DEF    476
#else
#define STEP_DSP_DEF    400
#endif

/* 拼 "<前缀><编号> - V<版本>"，例：ver_text(b, 'A', 565, 100) → "A565 - V100"。
 * 版本号不足 3 位前面补 0（2026-10-12 照 V0 改：V0 面板版本改成 0，显示 "A565 - V000"）：
 * 版本 5 → "V005"、0 → "V000"。V1 面板版本仍是 100，显示不变；主控 / 步进 / 扩展板的版本
 * 也走这里，它们不足 3 位时同样补 0（和 hex2bin.js 生成的 bin 文件名 T5L51_A565_V100.bin 写法一致） */
static void ver_text(char *b, char pre, u16 no, u16 ver)
{
	u8 n = 0;

	b[n++] = pre;
	n += str_int(b + n, no);
	b[n++] = ' ';
	b[n++] = '-';
	b[n++] = ' ';
	b[n++] = 'V';
	if (ver < 100)
		b[n++] = '0';
	if (ver < 10)
		b[n++] = '0';
	str_int(b + n, ver);
}

void ver_show(void)
{
	char b[16];

	page_switch(ui_page_no(PG_VER, PG_VER_N, ui_theme_idx()));
	ver_text(b, 'A', MACHINE_MODEL_NO, HMI_VERSION);
	fd_str(FD_VER_VAL, 0, SET_DEF, b);
	ver_text(b, 'S', main_state.main_dsp ? main_state.main_dsp : 399, main_state.main_ver);
	fd_str(FD_VER_VAL, 1, SET_DEF, b);
	ver_text(b, 'S', main_state.step_dsp ? main_state.step_dsp : STEP_DSP_DEF, main_state.step_ver);
	fd_str(FD_VER_VAL, 2, SET_DEF, b);
	if (main_state.ext_dsp)
		ver_text(b, 'S', main_state.ext_dsp, main_state.ext_ver);
	else
		b[0] = 0;
	fd_str(FD_VER_VAL, 3, SET_DEF, b);
}


/* ============================================================================
 * 系统调试（原型 dbg，原程序 vSys_Test）
 * 踏板参数设定、电机角度测试、拨线动作测试、剪刀动作测试、原点设置。
 * 离开调试列表发 D0=0 回正常缝纫；角度 / 拨线 / 剪刀测试页返回调试列表时发 D0=0，
 * 踏板参数、原点设置返回时发 D0=3 复位（原程序这两页借用花样编辑页，按 P 返回发 D0cmd_Reset，
 * Hmi.c PAR_ENTER_FLAG_TB / YD；2026-10-06 按用户的测试记录核对后改，V0 先改、V1 同步）。
 * ============================================================================
 */
void dbg_key(u16 k)
{
	switch (k)
	{
	case KY_DBG_GO_PEDAL:  ui_open(UI_PEDAL, 0);  break;
	case KY_DBG_GO_ANGLE:  ui_open(UI_ANGLE, 0);  break;
	case KY_DBG_GO_ACT_BX: ui_open(UI_ACT, 0);    break;     /* 0 = 拨线 */
	case KY_DBG_GO_ACT_JD: ui_open(UI_ACT, 1);    break;     /* 1 = 剪刀 */
	case KY_DBG_GO_ORIGIN: ui_open(UI_ORIGIN, 0); break;
	default: break;
	}
}

void dbg_leave(void)
{
	proto_send_mode(D0_MODE_MAIN);
}


/* ============================================================================
 * 踏板参数设定（原型 pedal，原程序对孔页 3）
 * 实时踏板电压取 C2；踩到位后按某一行的"采样"记下当前电压（同时选中这一行），
 * "保存并返回"写入 P123~P126 并逐个发 B2，再发 A1（原型 psave2）。
 * 进页不发命令（原程序也不发）；离开（保存并返回、返回键）发 D0=3 复位，见 pedal_leave。
 * 电压条按 0~3300 分 40 档显示。原型里的"模拟"按钮和电压条上的采样标记屏上不做。
 * ============================================================================
 */
#define PEDAL_FULL      3300        /* 电压条满格对应的电压值（原型 max） */
#define PEDAL_STEPS     40          /* 电压条档数（图标 0~40） */

static u8 pd_sel = 0;
static xdata u16 pd_val[4];

void pedal_enter(void)
{
	u8 i;

	pd_sel = 0;
	for (i = 0; i < 4; i++)
		pd_val[i] = (u16)param_get(123 + i);
}

/*
 * 离开踏板页：发 D0=3 复位（原程序 Hmi.c 踏板页按 P 返回系统调试时 D0CmdSend(D0cmd_Reset)）。
 * "保存并返回"也是经 ui_back 离开，所以 B2 ×4 + A1 之后同样跟一条 D0=3。
 */
void pedal_leave(void)
{
	proto_send_mode(D0_MODE_RESET);
}

void pedal_key(u16 k)
{
	u8 i;

	if (k >= KY_PEDAL_PSAMPLE_0 && k <= KY_PEDAL_PSAMPLE_3)
	{
		pd_sel = (u8)(k - KY_PEDAL_PSAMPLE_0);
		pd_val[pd_sel] = main_state.pedal_volt;
		return;
	}
	if (k == KY_PEDAL_PSAVE2)
	{
		for (i = 0; i < 4; i++)
		{
			/* P123~P126 在参数表里范围是 0~0（原程序直接写值不限幅），这里也直接写 */
			vp_write(PARAM_VP(param_by_no(123 + i)->paddr), pd_val[i]);
			ui_param_send(123 + i);
		}
		store_mark_dirty();
		proto_send_pattern();
		ui_toast(TS_SAVED);
		ui_back();
	}
}

void pedal_show(void)
{
	u8 i;
	u16 live = main_state.pedal_volt;

	page_switch(ui_page_no(PG_PEDAL, 1, 0));
	vp_set(VP_PEDAL_BAR, (u16)(IC_PEDAL_BAR + (u16)ui_clamp((s32)live * PEDAL_STEPS / PEDAL_FULL, 0, PEDAL_STEPS)));
	fd_int(FD_PEDAL_LIVE, 0, SET_DEF, live);
	for (i = 0; i < 4; i++)
	{
		vp_set((u16)(VP_PEDAL_ROW + i), (u16)(IC_PEDAL_ROW + (i == pd_sel ? 4 : 0) + i));
		fd_int(FD_PEDAL_VAL, i, (i == pd_sel) ? GS_PD31Y : SET_DEF, pd_val[i]);
	}
}


/* ============================================================================
 * 电机角度测试（原型 angle，原程序 SysTest.c 3-DJ）
 * 进页发 D0=4，改用 C4 轮询；"启动"先发 D2=1、紧接着再发 D2=0（原程序只有一个 S 键：vAngelTestDisp 里
 * 按键时发 CMD_ANGLE_TEST = 1，同一轮循环又清 0 再发一次），主控测完（C4 完成标志）后显示角度并写入 P33。
 * 原来另有一个"停止"键单独发 D2=0，2026-10-06 按测试记录改成和原程序一样后用不上了，用户定去掉。
 * 测试中（按了启动、主控还没报完成或故障）再按启动不响应，测完返回角度后才能再按（用户 2026-10-14 定）。
 * 离开发 D0=0 并恢复 C2 轮询。P33 不下发给主控（原程序也不发）。
 * 页面只在中间显示角度数值（2026-10-01 用户要求去掉表盘）。
 * ============================================================================
 */
static u8 an_run = 0;

void angle_enter(void)
{
	an_run = 0;
	proto_send_mode(D0_MODE_ANGLE);
	proto_poll_c4(1);
}

void angle_leave(void)
{
	proto_poll_c4(0);
	proto_send_mode(D0_MODE_MAIN);
}

void angle_key(u16 k)
{
	if (k == KY_ANGLE_ASTART)
	{
		/* 正在测试（已按启动、主控还没报完成 / 故障）时再按启动不响应，不重复发 D2，
		 * 等这次测完返回角度才能再按（用户 2026-10-14 要求；原程序每按一次 S 都发）。
		 * 离开页面再进来 angle_enter 会把 an_run 清 0，所以主控一直不报完成时退出重进就能再测 */
		if (an_run)
			return;
		/* 先把上一次测试的完成 / 故障标志清掉再开始：不清的话，同一页里第二次按启动，
		 * 按键处理完马上重画时 angle_show 看到的还是上一次留下的 done = 1，
		 * 会立刻把旧角度写进 P33、结束"测试中"，这次主控真正测出的结果反而被忽略（2026-10-14 代码审查发现） */
		c4_state.done = 0;
		c4_state.fault = 0;
		an_run = 1;
		proto_send(CMD_D2, 0, 1);       /* 启动 */
		proto_send(CMD_D2, 0, 0);       /* 紧跟一条 0（原程序同样连发两条；队列对 D2 不合并，两条按顺序发出） */
	}
}

void angle_show(void)
{
	u16 a;
	u8 n;
	char b[8];

	/* 测试完成：结果写入 P33 并存盘（停手 1 秒写 Flash），不下发。
	 * 原程序 SysTest.c 用 vE_Write_Verify 写参数缓冲，任意按键后 1 秒整块存 Flash（Key.c SaveStartFlag），
	 * 所以原程序里测出的角度是掉电保存的。这里以前只写变量空间、没标记存盘，测完直接断电会丢（2026-10-01 检查代码时发现） */
	if (an_run && c4_state.done)
	{
		an_run = 0;
		vp_set(PARAM_VP(param_by_no(33)->paddr), c4_state.angle);
		store_mark_dirty();
	}
	/* 主控报测试故障（C4 标志 bit1）也算这次测试结束：放开启动键，P33 不改。
	 * 不然启动键被"测试中"锁住（见 angle_key），只能退出页面才能再测 */
	if (an_run && c4_state.fault)
		an_run = 0;
	a = (u16)param_get(33) % 360;
	page_switch(ui_page_no(PG_ANGLE, 1, 0));
	vp_set(VP_ANGLE_ST, (u16)(IC_ANGLE_ST + an_run));
	n = str_int(b, a);
	b[n++] = DEG;
	b[n] = 0;
	fd_str(FD_ANGLE_VAL, 0, SET_DEF, b);
}


/* ============================================================================
 * 动作测试（原型 act，原程序 4-BX / 5-JD）
 * 进页按项目发 D0=6（拨线）或 D0=5（剪刀）；每按一次"触发"重发一次；离开发 D0=0。
 * 当前项目的卡片加白框。
 * ============================================================================
 */
static u8 ac_which = 0;             /* 0 拨线 1 剪刀 */

void act_enter(void)
{
	ac_which = (u8)ui_arg;
	proto_send_mode(ac_which ? D0_MODE_TRIM : D0_MODE_BX);
}

void act_leave(void)
{
	proto_send_mode(D0_MODE_MAIN);
}

void act_key(u16 k)
{
	if (k == KY_ACT_TRIG_BX || k == KY_ACT_TRIG_JD)
	{
		ac_which = (k == KY_ACT_TRIG_JD) ? 1 : 0;
		/* 每按一次重发一条 D0（原程序：每按一次 S 再发 D0=5/6）。
		 * 协议层只在"队列最后一条就是同模式、还没发出去"时不重复排，已经发出去的不受影响，
		 * 所以正常按键间隔下每按一次主控都会收到一条 */
		proto_send_mode(ac_which ? D0_MODE_TRIM : D0_MODE_BX);
		ui_toast(TS_TRIGGERED);
	}
}

void act_show(void)
{
	page_switch(ui_page_no(PG_ACT, 1, 0));
	vp_set(VP_ACT_CARD + 0, (u16)(IC_ACT_CARD + 0 + (ac_which == 0 ? 1 : 0)));
	vp_set(VP_ACT_CARD + 1, (u16)(IC_ACT_CARD + 2 + (ac_which == 1 ? 1 : 0)));
}


/* ============================================================================
 * 原点设置（原型 origin，原程序 6-YD）
 * 进页发 D0=7；全局 X/Y 原点偏移 P133/P134、压脚动作行程 P57、放压脚落点 P130，
 * ± 每按一次立即保存，发 B2 + B4（即时生效），再发 A1（原程序原点页借用花样编辑页，改任何值都发 A1；
 * 2026-10-06 用户定照原程序加上）。离开发 D0=3 复位（原程序按 P 返回发 D0cmd_Reset）。
 * ============================================================================
 */
static const u8 code OR_NO[4] = { 133, 134, 57, 130 };

void origin_enter(void)
{
	proto_send_mode(D0_MODE_YD);
}

void origin_leave(void)
{
	proto_send_mode(D0_MODE_RESET);
}

void origin_key(u16 k)
{
	u8 i;
	s8 dir;
	s32 old;

	switch (k)
	{
	case KY_ORIGIN_PAR_133_M1: i = 0; dir = -1; break;
	case KY_ORIGIN_PAR_133_1:  i = 0; dir = 1;  break;
	case KY_ORIGIN_PAR_134_M1: i = 1; dir = -1; break;
	case KY_ORIGIN_PAR_134_1:  i = 1; dir = 1;  break;
	case KY_ORIGIN_PAR_57_M1:  i = 2; dir = -1; break;
	case KY_ORIGIN_PAR_57_1:   i = 2; dir = 1;  break;
	case KY_ORIGIN_PAR_130_M1: i = 3; dir = -1; break;
	case KY_ORIGIN_PAR_130_1:  i = 3; dir = 1;  break;
	default: return;
	}
	/* 长按连发：步距乘倍数（param_step 里按上下限截断） */
	ui_repeat_arm(k);
	old = param_get(OR_NO[i]);
	param_step(OR_NO[i], (s8)(dir * ui_step_mul()));
	if (param_get(OR_NO[i]) != old)         /* 值没变（在上下限还继续按）就不发 */
	{
		ui_send_param(OR_NO[i]);            /* 按住期间不发，松手发一次最终值（含 B4） */
		ui_send_pattern();                  /* 再发 A1（松手时排在 B2 / B4 后面） */
	}
}

void origin_show(void)
{
	u8 i;

	page_switch(ui_page_no(PG_ORIGIN, 1, 0));
	for (i = 0; i < 4; i++)
	{
		/* 名称 + 范围在机型图标库（P57 的范围三个机型不同），第 i 行固定用第 i 张 */
		vp_set((u16)(VP_ORIGIN_LAB + i), (u16)(IC_ORIGIN_LAB + i));
		fd_int(FD_ORIGIN_VAL, i, SET_DEF, param_get(OR_NO[i]));
	}
}


/* ============================================================================
 * 恢复出厂（原型 reset，原程序 vSetDefault）
 * 参数 P1~P250 恢复默认值（251 以后的内部数据，例如当前花样号，不动），花样数据不恢复；
 * 发送顺序照原程序 vSetDefault 按确定键：A1 -> B1 -> B2 P111/P112；
 * 再发 B2 P27 让主控把计件计数重置（原程序 vSetAdvParamDefault 在面板内部做 u16gPieceCnt = 0，
 * 本面板计件数由主控 C2 上报，所以让主控清零；原型 doreset：S.piece = 0），回首页。
 * 背光亮度 P24 也恢复了默认，要马上应用到屏上（2026-10-01 用户发现恢复后亮度没变）。
 * 【当前花样的速度不动】和原程序一样（原程序有 vSetDefaultSpdScale 但恢复出厂没调用它），
 * 所以参数页 K001（显示的是当前花样速度）恢复出厂后保持原值。用户 2026-10-01 定：和原程序一样。
 * ============================================================================
 */
void reset_key(u16 k)
{
	u16 i, n = param_total();
	const PARAM_UNIT code *p;

	if (k != KY_RESET_DORESET)
		return;
	for (i = 0; i < n; i++)
	{
		p = param_at(i);
		if (p->no <= 250)
			vp_write(PARAM_VP(p->paddr), (u16)p->v_df);
	}
	store_mark_dirty();
	apply_backlight();
	proto_send_pattern();                   /* 原程序顺序：先 A1 */
	proto_send(CMD_B1, 0, 0);               /* 再 B1 */
	ui_param_send(111);
	ui_param_send(112);
	ui_param_send(27);                      /* 计件计数清零：和计件页"清零"一样发 P27（计件设定值）当前值 */
	ui_home();
}


/* ============================================================================
 * 故障（原型 err，原程序 vSys_Error）
 * 显示 E-xx 和故障名称（E-27 电源关闭只显示文字，是另一张背景）。
 * "清除故障"发 D1=0（允许运行，由主控决定能不能清除），故障码归零后 ui.c 自动回首页；
 * E-07 通讯故障不能清除，提示"通讯故障需重新上电"。
 * 也可以从这里进监控（E-27 除外）、一级参数、二级参数。
 * ============================================================================
 */
/* 有名称图的故障码，顺序和图标一致（tools/html_export/ui_spec.mjs 的 ERR_CODES），最后一张是"未定义故障" */
static const u8 code ERR_CODES[] = { 1, 2, 4, 5, 7, 12, 27, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47,
                                     48, 49, 50, 51, 52, 53, 54, 55, 56, 57 };

u8 err_allow = 0;                   /* 1 = 按过清除故障，本页改为允许运行（ui.c 取颜色时用） */

void err_key(u16 k)
{
	u8 e = proto_err();

	switch (k)
	{
	case KY_ERR_ERRCLR:
		if (e == PROTO_ERR_COMM)
			ui_toast(TS_COMM_FAIL);
		else
			err_allow = 1;
		break;
	case KY_ERR_GO_MON:
		if (e != 27)
			ui_open(UI_MON, 0);
		break;
	case KY_ERR_GO_P1:
		ui_open(UI_PLIST, LV_P1);
		break;
	case KY_ERR_GO_P2:
		pwd_goto(LV_P2);
		break;
	default: break;
	}
}

void err_show(void)
{
	u8 e = proto_err(), i;
	char b[6];

	page_switch(ui_page_no(PG_ERR, PG_ERR_N, e == 27 ? 1 : 0));
	if (e == 27)
		return;
	for (i = 0; i < sizeof(ERR_CODES); i++)
		if (ERR_CODES[i] == e)
			break;
	vp_set(VP_ERR_MSG, (u16)(IC_ERR_MSG + i));        /* 找不到时 i = 表长，正好是"未定义故障" */
	vp_set(VP_ERR_SUB, (u16)(IC_ERR_SUB + (e == PROTO_ERR_COMM ? 1 : 0)));
	b[0] = 'E';
	b[1] = '-';
	b[2] = (char)('0' + e / 10 % 10);
	b[3] = (char)('0' + e % 10);
	b[4] = 0;
	fd_str(FD_ERR_CODE, 0, SET_DEF, b);
}


/* ============================================================================
 * 计件报警（原型 alarm，原程序 vPieceWarning）
 * "确认重置"发 B2 P27 当前值（重置计件）并回首页。
 * ============================================================================
 */
void alarm_key(u16 k)
{
	if (k == KY_ALARM_ALARMOK)
	{
		ui_param_send(27);
		ui_home();
	}
}
