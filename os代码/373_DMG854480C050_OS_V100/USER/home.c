#include "home.h"
#include "vp.h"
#include "vp_map.h"
#include "param.h"
#include "store.h"
#include "proto.h"
#include "task.h"
#include "lang.h"
#include "ui.h"

/*
 * ============================================================================
 * home.c —— 首页（主界面）
 * ============================================================================
 * 按键行为照原 GD32 程序 Hmi.c 的 vSewModeSwitch 和原型的 A.hsel/hgo/hadj/slot/ready：
 *   速度      ±20，下限 K71 最小值，上限 K71 当前值（最高速度锁定）
 *   X/Y 缩放  ±10（0.01 单位），下限 K14/K15 最小值，上限 K14/K15 当前值
 *   针数      ±1，1~99
 *   改完立即存盘（store 停手 1 秒写 Flash）并发 A1
 *   快捷花样  切当前花样号（K255），发 A1
 *   准备      切换准备状态，发 D1（准备后允许运行）；取消准备时磨合（P25）开着就一起关掉（B2 P25=0、D0=0）
 *   结束重针  只有东昂（开关 3），按住 3 秒才进 K112（原程序 2026-09-23 改成 KEY_JSCZ_3S，点一下不响应）
 *
 * 磨合运行（P25）和主控运行中的规则（2026-10-06 / 10-07 用户定，原程序没有；V0 先做、V1 2026-10-07 同步，见开发记录第七节 22）：
 *   已准备且 P25 = 1（磨合中）
 *       提示条一直显示"磨合状态(主控未运行 / 主控运行中)，面板部分功能锁定；按准备键取消准备(当前运行结束生效)"；
 *       准备键：主控运行中先记下，这次运行结束再取消准备并关磨合；两次运行的间隙按马上取消（D1=0 → B2 P25=0 → D0=0）；
 *       菜单键：能进，菜单里只有版本信息、监控、系统设置能进，系统设置里只能改 P25、P26（pg_sys.c / pg_param.c）；
 *       速度加减：两次运行的间隙能调（运行中和原程序一样不调）；其他键（含东昂的结束重针）提示"磨合运行中，无效动作"
 *   已准备、P25 = 0、主控运行中
 *       提示条一直显示"主控运行中，面板部分功能锁定，按准备键取消准备(当前运行结束生效)"；
 *       准备键：先记下，这次运行结束再取消准备（unready_pend）；
 *       菜单键：能进，菜单里只有版本信息、监控能进；其他键不响应
 *   已准备、P25 = 0、没在运行：照原来的限制，被限制的键提示"已准备：当前状态此按键无效"
 *   "只接受一次"：运行中按多次只记一次；取消准备后 1 秒内不再接受准备键（ready_guard）；运行中没准备时准备键也不响应，
 *   这样连按两下不会又变回准备。出故障也取消准备并关磨合（ui.c check_err）。
 * ============================================================================
 */

/* 选中的卡片：速度行 ± 调哪一项 */
#define SEL_NONE    0
#define SEL_XZ      1
#define SEL_YZ      2
#define SEL_ST      3

/* 以下时长单位都是 50ms，和原型一致 */
#define TOAST_TICKS         26      /* 提示条 1.3 秒 */
#define SEL_TICKS           60      /* 卡片选中 3 秒没操作自动取消 */
#define READY_GUARD_TICKS   20      /* 按准备键取消准备后 1 秒内不再接受准备键（"只接受一次"） */
#define HOME_FAIL_TICKS     60      /* "机器未在初始位置，请重新上电"显示 3 秒（上电主动弹、按准备键弹都是；比普通提示长，免得看漏） */

#define SPEED_STEP          20
#define ZOOM_STEP           10
#define STITCH_MIN          1
#define STITCH_MAX          99
#define ZOOM_UI_MAX         800     /* 缩放显示上限 8.0（0.01 单位），和原型一致 */

/* 花型上限：通用/纽王 0~12，东昂 0~8 */
#if MACHINE_PK
#define SHAPE_MAX           8
#else
#define SHAPE_MAX           12
#endif
#define SHAPE_COUNT         13      /* 图标库里每种底色都有 13 个花型 */

#if MACHINE_PK
/* 东昂"结束重针"要按住多久才进 K112（ms）：原程序 Key.h PRESS_TIME_3S = 300 次 × 10ms 扫描 = 3 秒 */
#define JSCZ_HOLD_MS        3000
#endif

#define QS_COUNT            3       /* 快捷花样 P1~P3 */

/* 参数编号 */
#define K_XZOOM_MAX         14
#define K_YZOOM_MAX         15
#define K_LED               23
#define K_AGING             25      /* 自动磨合运行 0 关 1 开 */
#define K_PIECE_MODE        28
#define K_SX                55
#define K_SPEED_MAX         71
#define K_TACK_FRONT        244
#define K_TACK_BACK         245

static u8  active = 0;          /* 1 = 当前显示首页                  */
static u8  ready = 0;           /* 1 = 已准备（允许运行）            */
static u8  sel = SEL_NONE;
static u8  sel_left = 0;        /* 选中还剩多少个 50ms               */
static u8  toast_id = 0;
static u8  toast_left = 0;      /* 提示条还剩多少个 50ms，0 = 不显示 */
static u16 cur_page = 0xFFFF;   /* 最后一次切到的页，0xFFFF = 未切   */
static u8  unready_pend = 0;    /* 1 = 主控运行中按了准备键，运行结束后取消准备 */
static u8  ready_guard = 0;     /* 取消准备后还要忽略准备键多少个 50ms */
static u8  fail_told = 0;       /* 1 = "机器未在初始位置"已经主动提示过一次（上电只提示一次） */


/* 当前花样号用 ui.c 的 ui_patt_no()（越界按 1 号），限幅用 ui_clamp()。
 * 原来这里各有一份一模一样的 patt_no / clamp，2026-10-14 代码审查后去掉，规则只留 ui.c 一处 */

/* 参数表里的最小值，用作调整下限 */
static s32 param_min(u16 no)
{
	const PARAM_UNIT code *p = param_by_no(no);
	return p ? (s32)p->v_min : 0;
}

static void toast(u8 id)
{
	toast_id = id;
	toast_left = TOAST_TICKS;
}

/* 主控正在缝纫时不响应按键（原程序：按键只在主控未运行时响应） */
static u8 main_running(void)
{
	return (proto_ready() && (main_state.sew_status & SEW_RUNNING)) ? 1 : 0;
}

/* 磨合中：已准备且 P25 = 1（主控运行中、两次运行之间都算） */
static u8 aging_on(void)
{
	return (ready && param_get(K_AGING)) ? 1 : 0;
}

/* 给其他页面用：功能菜单、系统设置按"磨合中 / 主控运行中"限制能进的页、能改的项 */
u8 home_aging(void)
{
	return aging_on();
}

u8 home_running(void)
{
	return main_running();
}

/* 准备键取消准备：马上取消（磨合开着一起关），之后 1 秒内不再接受准备键 */
static void cancel_by_key(void)
{
	home_cancel_ready();
	ready_guard = READY_GUARD_TICKS;
	toast(TOAST_READY_OFF);
}


/*
 * ---------------- 跳到其他页面（页面逻辑在 pg_*.c，跳转规则照原型 A.hgo / tgo / go） ----------------
 *   对孔      进对孔页（进页发 D0=2）
 *   花样设置  进花样选择页（进页发 D0=2）
 *   计件区    进计件设置页
 *   开关 1、2 加固缝设置页；开关 3、4 通用 / 纽王进系统设置页（机头灯 P23、扫线 P55 都在那里），
 *             东昂的开关 3 是结束重针（P112 参数修改，按住 3 秒才进，见 on_key），开关 4 是压脚参数组
 *   菜单      功能菜单页
 */
static void goto_dk(void)            { ui_open(UI_DK, 0); }
static void goto_choice(void)        { ui_open(UI_CHOICE, 0); }
static void goto_piece(void)         { ui_open(UI_PIECE, 0); }
static void goto_menu(void)          { ui_open(UI_MENU, 0); }

static void goto_switch(u8 idx)
{
#if MACHINE_PK
	if (idx == 2)
	{
		ui_open(UI_PEDIT, 112);
		return;
	}
	if (idx == 3)
	{
		ui_open(UI_PLIST, LV_YJ);
		return;
	}
#endif
	ui_open(idx < 2 ? UI_TACK : UI_SYS, 0);
}


/* 速度行的 ±：没选卡片调速度，选了就调那一项。改完存盘并发 A1 */
static void adjust(s8 dir)
{
	u8  no = ui_patt_no();
	u8  word;
	s32 v, lo, hi, step;

	switch (sel)
	{
	case SEL_XZ:
		word = PW_XZOOM;
		step = ZOOM_STEP;
		lo = param_min(K_XZOOM_MAX);
		hi = ui_clamp(param_get(K_XZOOM_MAX), lo, ZOOM_UI_MAX);
		break;
	case SEL_YZ:
		word = PW_YZOOM;
		step = ZOOM_STEP;
		lo = param_min(K_YZOOM_MAX);
		hi = ui_clamp(param_get(K_YZOOM_MAX), lo, ZOOM_UI_MAX);
		break;
	case SEL_ST:
		word = PW_STITCH;
		step = 1;
		lo = STITCH_MIN;
		hi = STITCH_MAX;
		break;
	default:
		word = PW_SPEED;
		step = SPEED_STEP;
		lo = param_min(K_SPEED_MAX);
		hi = param_get(K_SPEED_MAX);
		break;
	}

	/* 长按连发时步距乘倍数（ui_step_mul），再按上下限截断，最后一下不会越界 */
	v = (s32)store_patt_get(no, word) + (dir > 0 ? step : -step) * ui_step_mul();
	v = ui_clamp(v, lo, hi);
	if (v == (s32)store_patt_get(no, word))
		return;                              /* 值没变（在上下限还继续按）就不发，用户 2026-10-01 要求 */
	store_patt_set(no, word, (u16)v);
	ui_send_pattern();                      /* 按住加减键期间不发 A1，松手发一次最终值 */
}

/* 快捷花样：切到 1~3 号花样位，取消卡片选择，发 A1。准备前后都能切 */
static void select_slot(u8 slot)
{
	vp_write(PARAM_VP(PATT_INDEX_ADDR), slot);
	store_mark_dirty();
	sel = SEL_NONE;
	proto_send_pattern();
}

static void on_key(u16 key)
{
	/* 磨合中只有准备键、速度加减和菜单键有效（用户 2026-10-06 定）；卡片选不了，加减只调速度；
	 * 菜单里也只放行版本信息、监控、系统设置（pg_sys.c menu_go） */
	if (aging_on() && key != KEY_H_READY && key != KEY_H_DEC && key != KEY_H_INC && key != KEY_H_MENU)
	{
		toast(TOAST_AGING);
		return;
	}
	switch (key)
	{
	case KEY_H_READY:
		if (ready)
			cancel_by_key();           /* 取消准备：D1=0，磨合开着一起关 */
		else
		{
			ready = 1;
			sel = SEL_NONE;
			proto_set_run(1);          /* 准备后 D1 允许运行 */
			toast(TOAST_READY_ON);
		}
		break;

	case KEY_H_DK:
		if (!ready) { toast(TOAST_DK_NEED_READY); break; }
		goto_dk();
		break;

	case KEY_H_PATSET:
		if (ready) { toast(TOAST_LOCKED); break; }
		goto_choice();
		break;

	case KEY_H_PIECE:
		if (!ready) { toast(TOAST_PIECE_NEED_READY); break; }
		goto_piece();
		break;

	case KEY_H_SEL_XZ:
	case KEY_H_SEL_YZ:
	case KEY_H_SEL_ST:
		if (ready) { toast(TOAST_LOCKED); break; }
		{
			u8 s = (u8)(key - KEY_H_SEL_XZ + SEL_XZ);
			sel = (sel == s) ? SEL_NONE : s;     /* 再按一次同一张取消 */
			sel_left = SEL_TICKS;
		}
		break;

	case KEY_H_DEC:
	case KEY_H_INC:
		ui_repeat_arm(key);                      /* 长按连发 */
		adjust(key == KEY_H_INC ? 1 : -1);
		sel_left = SEL_TICKS;                    /* 调整期间选中不超时 */
		break;

	case KEY_H_MENU:
		goto_menu();
		break;

	default:
		if (key >= KEY_H_TG1 && key <= KEY_H_TG4)
		{
#if MACHINE_PK
			/* 东昂开关 3 = 结束重针：按下只开始计时，按住 3 秒后 ui_hold 返回 1 才进 K112；
			 * 不到 3 秒松手什么都不做（原程序 KEY_JSCZ 短按空操作，KEY_JSCZ_3S 才进参数页，防止误碰） */
			if (key == KEY_H_TG1 + 2 && !ui_hold(key, JSCZ_HOLD_MS))
				break;
#endif
			goto_switch((u8)(key - KEY_H_TG1));
		}
		else if (key >= KEY_H_QS1 && key <= KEY_H_QS3)
			select_slot((u8)(key - KEY_H_QS1 + 1));
		break;
	}
}


/* ---------------- 显示 ---------------- */

static u8 shape_of(u8 no)
{
	u16 s = store_patt_get(no, PW_NO);
	return (u8)((s > SHAPE_MAX) ? 0 : s);
}

/* 缩放（0.01 单位）-> 显示值（0.1 单位，1~80，即 0.1~8.0）。DGUS 上只排了一位整数，封顶 8.0 */
static u16 zoom_ui(u16 v)
{
	return (u16)ui_clamp((s32)(v / 10), 1, ZOOM_UI_MAX / 10);
}

/* 卡片数字用哪一套：准备后锁定底，选中的那张黄底，其余白底 */
static u16 card_set(u8 which)
{
	if (ready)
		return HI_ART_CARD_LK;
	return (sel == which) ? HI_ART_CARD_SEL : HI_ART_CARD;
}

/* "一位整数.一位小数"：v 为 0.1 单位（24 = 2.4），写整数位、小数点、小数位三个图标变量 */
static void show_decimal(u16 vp, u16 set, u16 v)
{
	vp_set(vp,     (u16)(set + (v / 10) % 10));
	vp_set(vp + 1, (u16)(set + HI_DIGIT_DOT));
	vp_set(vp + 2, (u16)(set + v % 10));
}

static u16 page_now(void)
{
	u16 page;

	if (ready)
		page = PAGE_HOME_READY;
	else if (sel == SEL_XZ)
		page = PAGE_HOME_SEL_XZ;
	else if (sel == SEL_YZ)
		page = PAGE_HOME_SEL_YZ;
	else if (sel == SEL_ST)
		page = PAGE_HOME_SEL_ST;
	else
		page = PAGE_HOME_IDLE;
	return (u16)(PAGE_HOME + ui_lang() * PAGE_HOME_PER_LANG + page);
}

static void refresh(void)
{
	u8  no = ui_patt_no();
	u8  th = ready ? 1 : 0;          /* 图标底色：0 橘 1 蓝 */
	u8  i, s;
	u16 v, page = page_now();
	u16 xz, yz, st;

	if (page != cur_page)
	{
		page_switch(page);
		cur_page = page;
	}

	/* 大纽扣 + P 号 */
	vp_set(VP_H_DISC, (u16)(HI_DISC + th * SHAPE_COUNT + shape_of(no)));
	vp_set(VP_H_PLAB, (u16)(HI_PLAB + th * PATT_COUNT + no - 1));

	/* 四个开关：只显示状态，改要进各自页面 */
	vp_set(VP_H_TG1 + 0, (u16)(HI_TG + 0 * 3 + (param_get(K_TACK_FRONT) ? 2 : th)));
	vp_set(VP_H_TG1 + 1, (u16)(HI_TG + 1 * 3 + (param_get(K_TACK_BACK) ? 2 : th)));
#if MACHINE_PK
	vp_set(VP_H_TG1 + 2, (u16)(HI_TG_PK + 0 + th));   /* 结束重针 */
	vp_set(VP_H_TG1 + 3, (u16)(HI_TG_PK + 2 + th));   /* 压脚     */
#else
	vp_set(VP_H_TG1 + 2, (u16)(HI_TG + 2 * 3 + (param_get(K_LED) ? 2 : th)));
	vp_set(VP_H_TG1 + 3, (u16)(HI_TG + 3 * 3 + (param_get(K_SX) ? 2 : th)));
#endif

	/* 快捷花样 P1~P3：当前花样那一格黄色 */
	for (i = 0; i < QS_COUNT; i++)
	{
		s = (no == i + 1) ? 2 : th;
		vp_set(VP_H_QS_FRAME1 + i, (u16)(HI_QS_FRAME + i * 3 + s));
		vp_set(VP_H_QS_DISC1 + i, (u16)(HI_QS_DISC + s * SHAPE_COUNT + shape_of((u8)(i + 1))));
	}

	/* 计件：数值由主控维护，从 C2 应答取；计件关闭（K28=0）时显示 00000，照原程序 */
	v = param_get(K_PIECE_MODE) ? main_state.piece_cnt : 0;
	for (i = 0; i < 5; i++)
	{
		vp_set(VP_H_PIECE1 + 4 - i, (u16)(HI_PIECE + v % 10));
		v /= 10;
	}

	/* X、Y 缩放：卡片数字按状态取白底 / 选中黄底 / 锁定底那一套 */
	xz = zoom_ui(store_patt_get(no, PW_XZOOM));
	yz = zoom_ui(store_patt_get(no, PW_YZOOM));
	st = (u16)ui_clamp(store_patt_get(no, PW_STITCH), STITCH_MIN, STITCH_MAX);
	show_decimal(VP_H_XZ_I, card_set(SEL_XZ), xz);
	show_decimal(VP_H_YZ_I, card_set(SEL_YZ), yz);
	vp_set(VP_H_ST, st);
	vp_set(VP_H_SPEED, store_patt_get(no, PW_SPEED));
	/* 速度行调整值：10、11 号页是 X/Y（小数，图标），12 号页是针数（艺术字）。
	 * 两套变量不在同一页上，都写上没关系 */
	show_decimal(VP_H_ADJ_I, HI_ART_SPEED, sel == SEL_YZ ? yz : xz);
	vp_set(VP_H_ADJ_ST, st);

	/* 提示条：上电寻找初始位置期间一直显示"机器寻找初始位置中"（最优先）；
	 * 其次是按键刚出的提示（1.3 秒，没找到初始位置的提示 3 秒）；没有就按状态一直显示：
	 * 磨合中"磨合状态(主控未运行 / 主控运行中)……"两句按 C2 运行状态分，
	 * 没磨合、主控运行中"主控运行中，面板部分功能锁定，按准备键取消准备(当前运行结束生效)"。每种语言一套 */
	v = (u16)(HI_TOAST + ui_lang() * TOAST_PER_LANG);
	if (proto_home_pos() == HP_SEEK)
		vp_set(VP_H_TOAST, (u16)(v + TOAST_HOME_SEEK));     /* 寻找初始位置期间一直显示，优先于其他提示 */
	else if (toast_left)
		vp_set(VP_H_TOAST, (u16)(v + toast_id));
	else if (aging_on())
		vp_set(VP_H_TOAST, (u16)(v + (main_running() ? TOAST_AGING_RUN : TOAST_AGING_IDLE)));
	else if (main_running())
		vp_set(VP_H_TOAST, (u16)(v + TOAST_RUNNING));
	else
		vp_set(VP_H_TOAST, ICON_NONE);
}


/* 上电初始化（main 里 proto_init 之后调用）：准备前、没选卡片、没有提示。不切页，也不马上发 D1（见函数内说明） */
void home_init(void)
{
	active = 0;
	ready = 0;
	sel = SEL_NONE;
	toast_left = 0;
	unready_pend = 0;
	ready_guard = 0;
	/* 上电不马上发 D1（2026-10-14 改，原来这里 proto_set_run(0) 握手后紧跟一条 D1=1）：
	 * 照原程序，上电时 D1 状态当作"允许"，不发。主控收到握手 5 条后自己回初始位置，这期间收到 D1 就不回了
	 * （C2 状态字一直是 00，电机角度测试启动不了；见 DOC/开发记录.md 11.7）。
	 * 欢迎页放完后 ui_tick_50ms 按首页颜色（准备前 = 禁止）发第一条 D1=1，
	 * 而且 proto_set_run 会挡到寻找初始位置有了结果（C2 报在初始位置，或收到 D0 应答 2 秒后新的 C2 还报不在、或寻找期间报了故障）才真正发出（proto.c home_pos_check） */
	fail_told = 0;
}

/*
 * 取消准备：D1 禁止运行；磨合（P25）开着就一起关掉，发法和系统设置页关磨合一样：B2 P25=0、D0=0，跟在 D1=0 后面。
 * 首页准备键、运行中按过准备键等运行结束、出故障（ui.c check_err）都走这里。
 * 原程序准备键不动 P25，主控在磨合模式（D0=1）下不看 D1、会一直循环，所以要一起关（用户 2026-10-06 要求）。
 * 已经是准备前、磨合也关着时什么都不发。
 */
void home_cancel_ready(void)
{
	unready_pend = 0;
	sel = SEL_NONE;
	if (ready)
	{
		ready = 0;
		proto_set_run(0);
	}
	if (param_get(K_AGING))
	{
		param_set(K_AGING, 0);
		ui_param_send(K_AGING);
		proto_send_mode(D0_MODE_MAIN);
	}
}

/* 进入首页（欢迎页放完、从别的页面返回时）：发 A1（照原程序进主界面发 A1，见函数内说明），开始读键和刷新，清掉残留键码，
 * cur_page 设成"未切"强制重新切一次页（别的页面切走过，屏上现在不是首页），然后马上画一遍 */
void home_enter(void)
{
	/* 每次进首页都发一次 A1（当前花样），照原程序 Hmi.c vFreeSewEnter → vEnterSewModeInit 进缝纫主界面发 A1
	 * （抓到的原 GD 屏上电数据也是握手 …D0=0 之后再来一条 A1，然后才是 D1）。
	 * 欢迎页放完、从其他页返回、回首页（ui_home）都会走这里，和原程序每次进主界面都发一样。
	 * 2026-10-14 查电机角度测试上电第一次不动作时，曾以为是这条 A1 让主控回初始位置；用户用真主控确认
	 * 真正原因是第一条 D1 发得太早挡住了主控回初始位置，和 A1 无关（见 proto.c home_pos_check、DOC/开发记录.md 11.7）。
	 * 已判通讯故障时 q_push 不收，不会发出去 */
	proto_send_pattern();
	active = 1;
	vp_write(VP_KEY, KEY_NONE);
	cur_page = 0xFFFF;
	refresh();
}

u8 home_active(void)
{
	return active;
}

/* 离开首页去别的页面时调用（ui.c）：停止读键和刷新，准备状态保留 */
void home_leave(void)
{
	active = 0;
	sel = SEL_NONE;
}

/* 当前是否已准备（ui.c 决定"跟随准备状态"的页面用橘色还是蓝色、菜单判断能不能进） */
u8 home_ready(void)
{
	return ready;
}

/*
 * 10ms 周期：读首页按键（ui.c 的 ui_tick_10ms 在当前页是首页时调用）
 * 读 VP_KEY → 清掉 → 寻找初始位置期间什么键都不认 → 没找到初始位置时准备键只提示 → 准备键防连按
 * → 主控运行中只认准备键和菜单键 → 否则交给 on_key 正常处理 → 刷新。
 */
void home_tick_10ms(void)
{
	u16 key;
	u8  hp;                                  /* 寻找初始位置的结果，读一次下面两处共用 */

	if (!active)
		return;
	key = vp_read(VP_KEY);
	if (key == KEY_NONE)
		return;
	vp_write(VP_KEY, KEY_NONE);
	hp = proto_home_pos();
	/* 上电寻找初始位置期间首页所有键都不响应（一直显示"机器寻找初始位置中"，用户 2026-10-14 定） */
	if (hp == HP_SEEK)
		return;
	/* 没找到初始位置：准备键不让用，提示要重新上电（其他键照常）。
	 * 提示和上电主动弹的那次一样显示 3 秒（原来按键弹的只有普通的 1.3 秒，和注释、原型不符，2026-10-15 代码审查改） */
	if (key == KEY_H_READY && hp == HP_FAIL)
	{
		toast(TOAST_HOME_FAIL);
		toast_left = HOME_FAIL_TICKS;
		refresh();
		return;
	}
	if (key == KEY_H_READY && ready_guard)
		return;                              /* 刚取消准备，1 秒内的准备键不接受（只接受一次） */
	if (main_running())
	{
		/* 主控运行中只有准备键、菜单键有效（用户 2026-10-07 定；原程序运行中所有键都不响应）：
		 *   准备键  磨合不磨合都一样：先记下，这次运行结束在 home_tick_bg 里取消准备（磨合开着一起关）。
		 *           期间按多次只算一次；没准备时不响应，所以运行中连按也不会又变回准备
		 *   菜单键  能进，菜单里能进哪些页由 pg_sys.c menu_go 判断 */
		if (key == KEY_H_READY && ready)
			unready_pend = 1;
		else if (key == KEY_H_MENU)
			goto_menu();
		if (active)
			refresh();
		return;
	}
	on_key(key);
	/* 按键后立即刷新，不等 50ms。按的是跳页键时已经离开首页（active = 0），不能再刷，
	 * 否则 refresh 会把页面切回首页 */
	if (active)
		refresh();
}

/*
 * 不管在哪一页都每 50ms 调一次（ui.c ui_tick_50ms）：
 *   运行中按过准备键（没磨合），这次运行结束就取消准备——运行中能进功能菜单，结束时不一定在首页；
 *   准备键防连按的计时
 */
void home_tick_bg(void)
{
	if (unready_pend && !main_running())
	{
		home_cancel_ready();
		ready_guard = READY_GUARD_TICKS;
		if (active)
			toast(TOAST_READY_OFF);
	}
	if (ready_guard)
		ready_guard--;
}

void home_tick_50ms(void)
{
	if (!active)
		return;
	if (toast_left)
		toast_left--;
	/* 上电没找到初始位置：第一次在首页看到这个结果时主动提示 3 秒（只提示一次，之后按准备键再提示） */
	if (!fail_told && proto_home_pos() == HP_FAIL)
	{
		fail_told = 1;
		toast(TOAST_HOME_FAIL);
		toast_left = HOME_FAIL_TICKS;          /* 比普通提示长，显示 3 秒 */
	}
	if (sel != SEL_NONE && sel_left && --sel_left == 0)
		sel = SEL_NONE;
	refresh();
}
