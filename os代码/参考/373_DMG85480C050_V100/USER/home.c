#include "home.h"
#include "vp.h"
#include "vp_map.h"
#include "param.h"
#include "store.h"
#include "proto.h"
#include "task.h"

/*
 * ============================================================================
 * home.c —— 首页（主界面）
 * ============================================================================
 * 按键行为照原 GD32 程序主界面（docs/原GD代码功能分析.md 6.1）和确认过的原型：
 *   速度      ±20，下限 K71 最小值，上限 K71 当前值（最高速度锁定）
 *   X/Y 缩放  ±10（0.01 单位），下限 K14/K15 最小值，上限 K14/K15 当前值
 *   针数      ±1，1~99
 *   改完立即存盘（store 停手 1 秒写 Flash）并发 A1
 *   计件      -：发 B2(K27,0xFFFF)；+：K19=1（可加减）时发 B2(K27,0xFFFE)，
 *             K19=0（只能减）时加键变淡、按了提示"当前设置只能减计件"；
 *             清零：发 B2(K27, K27 当前值)
 * ============================================================================
 */

/* 选中的卡片：速度行 ± 调哪一项 */
#define SEL_NONE    0
#define SEL_XZ      1
#define SEL_YZ      2
#define SEL_ST      3

/* 提示条显示时长：1.3 秒（50ms 为单位），和原型一致 */
#define TOAST_TICKS         26

#define SPEED_STEP          20
#define ZOOM_STEP           10
#define STITCH_MIN          1
#define STITCH_MAX          99

/* DGUS 里缩放数值图标只做了 0.1~8.0（VP 值 1~80），缩放上限再大也按 8.0 封顶 */
#define ZOOM_UI_MAX         800

/* 编号显示：前 LABEL_DIGITS 个花样显示数字，之后显示 P1、P2……
 * 花型上限：通用/纽王 0~12，东昂 0~8。见功能分析 5.1、5.2 */
#if MACHINE_PK
#define LABEL_DIGITS        5
#define SHAPE_MAX           8
#else
#define LABEL_DIGITS        3
#define SHAPE_MAX           12
#endif

/* 显示变量取值里的常量，和 tools/dgus_home/spec.js 对应 */
#define LABEL_P1_INDEX      5       /* VP_PAT_LABEL：0~4 = "1"~"5"，5 起 = "P1" 起 */
#define QS_SELECTED_OFS     13      /* 快捷花样：选中时 +13                        */
#define QS_PK_LABEL_OFS     26      /* 快捷花样 4、5 号：东昂显示 4/5，再 +26      */
#define TG_PK_ICON          2       /* 开关 3、4：东昂的结束重针 / 压脚图标        */

/* 参数编号 */
#define K_XZOOM_MAX         14
#define K_YZOOM_MAX         15
#define K_PIECE_UPDOWN      19      /* 计数加减方式：1 = 主界面可加减 */
#define K_LANG              20      /* 中英文切换：1 中文 2 英文 */
#define K_LED               23
#define K_PIECE_SET         27
#define K_PIECE_MODE        28
#define K_SX                55
#define K_SPEED_MAX         71
#define K_TACK_FRONT        244
#define K_TACK_BACK         245

static u8  ready = 0;           /* 1 = 已准备（允许运行）          */
static u8  sel = SEL_NONE;
static u8  toast_left = 0;      /* 提示条还剩多少个 50ms           */
static u16 cur_page = 0xFFFF;   /* 最后一次切到的页，0xFFFF = 未切 */


/* 当前花样号 1~PATT_COUNT，存在参数区 PATT_INDEX_ADDR；越界按 1 号 */
static u8 patt_no(void)
{
	u16 no = vp_read(PARAM_VP(PATT_INDEX_ADDR));

	if (no < 1 || no > PATT_COUNT)
		no = 1;
	return (u8)no;
}

static s32 clamp(s32 v, s32 lo, s32 hi)
{
	if (v < lo)
		v = lo;
	if (v > hi)
		v = hi;
	return v;
}

/* 参数表里的最小值，用作调整下限 */
static s32 param_min(u16 no)
{
	const PARAM_UNIT code *p = param_by_no(no);
	return p ? (s32)p->v_min : 0;
}

/* 界面语言：K20 = 2 英文，其余按中文 */
u8 ui_lang(void)
{
	return (param_get(K_LANG) == 2) ? LANG_EN : LANG_ZH;
}

/* 提示条：中英文各一套图，值 = 编号 + TOAST_LANG_OFS × 语言 */
static void toast(u8 id)
{
	vp_write(VP_TOAST, (u16)(id + TOAST_LANG_OFS * ui_lang()));
	toast_left = TOAST_TICKS;
}


/*
 * ---------------- 还没做的页面 ----------------
 * 下面这些键要进的页面 DGUS 里还没有，先留空，做好页面后在这里接：
 *   对孔      进对孔页，发 D0=2（proto_send_mode(D0_MODE_DK)）
 *   花样选择  进花样选择页，发 D0=2
 *   花样编辑  进花样编辑页
 *   开关 1、2 前 / 后加固缝设置页（改 K244/K245，发 B2 K111/K112）
 *   开关 3    通用/纽王：机头灯设置（K23）；东昂：结束重针（K112）
 *   开关 4    通用/纽王：扫线设置（K55 与 K46~K51）；东昂：压脚参数组
 *   菜单      功能菜单页
 * 进这些页之前要不要改 D1，等页面做好时按原型的页面颜色决定。
 */
static void goto_dk(void)            { }
static void goto_choice(void)        { }
static void goto_edit(void)          { }
static void goto_switch(u8 idx)      { idx = idx; }
static void goto_menu(void)          { }


/* 速度行的 ±：没选卡片调速度，选了就调那一项。改完存盘并发 A1 */
static void adjust(s8 dir)
{
	u8  no = patt_no();
	u8  word;
	s32 v, lo, hi, step;

	switch (sel)
	{
	case SEL_XZ:
		word = PW_XZOOM;
		step = ZOOM_STEP;
		lo = param_min(K_XZOOM_MAX);
		hi = clamp(param_get(K_XZOOM_MAX), lo, ZOOM_UI_MAX);
		break;
	case SEL_YZ:
		word = PW_YZOOM;
		step = ZOOM_STEP;
		lo = param_min(K_YZOOM_MAX);
		hi = clamp(param_get(K_YZOOM_MAX), lo, ZOOM_UI_MAX);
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

	v = (s32)store_patt_get(no, word) + (dir > 0 ? step : -step);
	store_patt_set(no, word, (u16)clamp(v, lo, hi));
	proto_send_pattern();
}

/* 快捷花样：切到 1~5 号花样位，取消卡片选择，发 A1。准备前后都能切 */
static void select_slot(u8 slot)
{
	vp_write(PARAM_VP(PATT_INDEX_ADDR), slot);
	store_mark_dirty();
	sel = SEL_NONE;
	proto_send_pattern();
}

/* 卡片：准备前才能选；再按一次同一张取消 */
static void select_card(u8 s)
{
	sel = (sel == s) ? SEL_NONE : s;
}

/* 主控正在缝纫时不响应按键（原程序：按键只在主控未运行时响应） */
static u8 main_running(void)
{
	return (proto_ready() && (main_state.sew_status & SEW_RUNNING)) ? 1 : 0;
}

static void on_key(u8 key)
{
	switch (key)
	{
	case KEY_READY:
		ready = !ready;
		sel = SEL_NONE;
		proto_set_run(ready);          /* 准备后 D1 允许运行，准备前禁止 */
		toast(ready ? TOAST_READY_ON : TOAST_READY_OFF);
		break;

	case KEY_DK:
		if (!ready) { toast(TOAST_DK_NEED_READY); break; }
		goto_dk();
		break;

	case KEY_CHOICE:
	case KEY_DISC:
		if (ready) { toast(TOAST_LOCKED); break; }
		goto_choice();
		break;

	case KEY_EDIT:
		if (ready) { toast(TOAST_LOCKED); break; }
		goto_edit();
		break;

	case KEY_SEL_XZ:
	case KEY_SEL_YZ:
	case KEY_SEL_ST:
		if (ready) { toast(TOAST_LOCKED); break; }
		select_card((u8)(key - KEY_SEL_XZ + SEL_XZ));
		break;

	case KEY_ADJ_DEC:
		adjust(-1);
		break;
	case KEY_ADJ_INC:
		adjust(1);
		break;

	case KEY_PC_DEC:
		if (!ready) { toast(TOAST_PC_NEED_READY); break; }
		proto_piece_step(-1);
		break;
	case KEY_PC_INC:
		if (!ready) { toast(TOAST_PC_NEED_READY); break; }
		if (!param_get(K_PIECE_UPDOWN)) { toast(TOAST_PC_DEC_ONLY); break; }
		proto_piece_step(1);
		break;
	case KEY_PC_CLR:
		proto_send_param(param_by_no(K_PIECE_SET)->paddr);   /* B2 发 K27 当前值 = 清零 */
		break;

	case KEY_MENU:
		goto_menu();
		break;

	default:
		if (key >= KEY_TG1 && key <= KEY_TG4)
			goto_switch((u8)(key - KEY_TG1));
		else if (key >= KEY_QS1 && key <= KEY_QS5)
			select_slot((u8)(key - KEY_QS1 + 1));
		break;
	}
}


/* ---------------- 显示 ---------------- */

/* 花样号 -> 编号图标：前 LABEL_DIGITS 个是数字，之后是 P1 起 */
static u16 label_index(u8 no)
{
	if (no <= LABEL_DIGITS)
		return (u16)(no - 1);
	return (u16)(LABEL_P1_INDEX + (no - LABEL_DIGITS - 1));
}

static u16 shape_of(u8 no)
{
	u16 s = store_patt_get(no, PW_NO);
	return (s > SHAPE_MAX) ? 0 : s;
}

/* 缩放（0.01 单位）-> 显示变量（0.1 单位，1~80） */
static u16 zoom_ui(u16 v)
{
	return (u16)clamp((s32)(v / 10), 1, ZOOM_UI_MAX / 10);
}

static u16 page_now(void)
{
	if (ready)
		return PAGE_HOME_READY;
	switch (sel)
	{
	case SEL_XZ: return PAGE_HOME_SEL_XZ;
	case SEL_YZ: return PAGE_HOME_SEL_YZ;
	case SEL_ST: return PAGE_HOME_SEL_ST;
	default:     return PAGE_HOME_IDLE;
	}
}

static void refresh(void)
{
	u8  no = patt_no();
	u8  i;
	u8  lang = ui_lang();
	u16 v, page = page_now();

	if (page != cur_page)
	{
		page_switch(page);
		cur_page = page;
	}

	vp_write(VP_LANG, lang);                    /* 所有纯文字图标跟着它切中英文 */
	vp_write(VP_PAT_SHAPE, shape_of(no));
	vp_write(VP_PAT_LABEL, label_index(no));
	vp_write(VP_XZOOM, zoom_ui(store_patt_get(no, PW_XZOOM)));
	vp_write(VP_YZOOM, zoom_ui(store_patt_get(no, PW_YZOOM)));
	vp_write(VP_STITCH, (u16)clamp(store_patt_get(no, PW_STITCH), STITCH_MIN, STITCH_MAX));
	vp_write(VP_SPEED, store_patt_get(no, PW_SPEED));

	/* 计件：数值由主控维护，从 C2 应答取；计件关闭（K28=0）时显示 00000，照原程序 */
	v = (u16)param_get(K_PIECE_MODE);
	vp_write(VP_PIECE_MODE, (u16)(v + PIECE_MODE_LANG_OFS * lang));
	vp_write(VP_PIECE, v ? main_state.piece_cnt : 0);
	vp_write(VP_PIECE_SET, (u16)param_get(K_PIECE_SET));
	/* 加减键始终显示；K19=0（只能减）时加键变淡 */
	vp_write(VP_PIECE_KEYS, param_get(K_PIECE_UPDOWN) ? 0 : 1);

	/* 四个开关：只显示状态，改要进各自页面 */
	vp_write(VP_TG1, param_get(K_TACK_FRONT) ? 1 : 0);
	vp_write(VP_TG2, param_get(K_TACK_BACK) ? 1 : 0);
#if MACHINE_PK
	vp_write(VP_TG3, TG_PK_ICON);
	vp_write(VP_TG4, TG_PK_ICON);
#else
	vp_write(VP_TG3, param_get(K_LED) ? 1 : 0);
	vp_write(VP_TG4, param_get(K_SX) ? 1 : 0);
#endif

	/* 快捷花样 1~5 */
	for (i = 1; i <= 5; i++)
	{
		v = shape_of(i);
		if (i == no)
			v += QS_SELECTED_OFS;
#if MACHINE_PK
		if (i >= 4)
			v += QS_PK_LABEL_OFS;
#endif
		vp_write((u16)(VP_QS1 + i - 1), v);
	}
}


void home_init(void)
{
	ready = 0;
	sel = SEL_NONE;
	toast_left = 0;
	vp_write(VP_KEY, 0);
	vp_write(VP_TOAST, TOAST_NONE);
	proto_set_run(0);                           /* 上电是准备前：D1 禁止运行 */
}

void home_enter(void)
{
	cur_page = 0xFFFF;
	refresh();
}

void home_tick_10ms(void)
{
	u16 key = vp_read(VP_KEY);

	if (key == 0)
		return;
	vp_write(VP_KEY, 0);
	if (main_running())
		return;
	on_key((u8)key);
	refresh();                                  /* 按键后立即刷新，不等 50ms */
}

void home_tick_50ms(void)
{
	if (toast_left && --toast_left == 0)
		vp_write(VP_TOAST, TOAST_NONE);
	refresh();
}
