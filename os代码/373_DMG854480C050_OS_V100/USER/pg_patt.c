#include "ui.h"
#include "vp.h"
#include "vp_map.h"
#include "task.h"
#include "param.h"
#include "store.h"
#include "proto.h"

/*
 * ============================================================================
 * pg_patt.c —— 花样相关页面：花样选择、花样编辑、对孔
 * ============================================================================
 * 行为照 UI素材/界面跳转原型.html（A.choose / use / useedit / pspd / pst / shape / esave /
 * dksel / dkadj / d0dk / dkreset 和 back() 里的处理），参考原 GD32 程序 Hmi.c 的
 * vPattrenChoice、vPatternEdit（DOC/原GD代码功能分析.md 6.2、6.3）。
 *
 * 花样数据：23 个花样位，每个 15 个字（store.h 的 PW_xxx），改完立即写变量空间并发 A1，
 * store 停手 1 秒写 Flash。当前花样号存在 K255。
 * ============================================================================
 */

/* 花型上限：通用 / 纽王 0~12，东昂 0~8（原程序 PattNo 上限） */
#if MACHINE_PK
#define SHAPE_MAX       8
#else
#define SHAPE_MAX       12
#endif
#define SHAPE_COUNT     13          /* 图标里每种底色都做了 13 个花型 */

#define K_SPEED_MAX     71          /* 最高速度锁定：速度上限取它的当前值 */


/* ---------------- 共用 ---------------- */

/* 当前花样的某个字段，按有符号读（原点、补偿可能是负数） */
static s16 pw_get(u8 word)
{
	return (s16)store_patt_get(ui_patt_no(), word);
}

/* 改当前花样的一项并下发 A1（原程序：对孔 / 花样编辑里任何值修改都发 A1）
 *   值没变（在上下限还继续按、重选同一个花型）就不发（用户 2026-10-01 要求）
 *   按住加减键期间（速度、针数、对孔调整）不发，松手发一次最终值；其他键 ui_send_pattern 立即发 */
static void pw_set(u8 word, s16 v)
{
	if (pw_get(word) == v)
		return;
	store_patt_set(ui_patt_no(), word, (u16)v);
	ui_send_pattern();
}

/* 花样号 no 的花型，越界按 0 */
static u8 shape_of(u8 no)
{
	u16 s = store_patt_get(no, PW_NO);
	return (u8)(s > SHAPE_MAX ? 0 : s);
}

/* 切当前花样号（K255）并下发 A1 */
static void set_patt_no(u8 no)
{
	vp_write(PARAM_VP(PATT_INDEX_ADDR), no);
	store_mark_dirty();
	proto_send_pattern();
}

/* 速度下限：K71 的最小值（原程序 u16GetAdvParamVmin(P71_NO)），上限：K71 当前值 */
static s32 speed_min(void)
{
	const PARAM_UNIT code *p = param_by_no(K_SPEED_MAX);
	return p ? p->v_min : 160;
}


/* ============================================================================
 * 花样选择（原型 choice）
 * 每页 4 个花样位，共 6 页；点一行选中（黄色），"使用"切到该花样回首页，
 * "编辑此花样"进花样编辑（编辑期间临时切到该花样，返回时切回原来的花样）。
 * 进页发 D0=2（对孔模式），按返回键离开发 D0=3（复位），照原型 open / back。
 * ============================================================================
 */
#define CP_PER      4
#define CP_PAGES    6               /* 23 个花样位 / 每页 4 个，向上取整 */

static u8 cp_choose = 1;            /* 选中的花样号 1~23 */
static u8 cp_page = 0;              /* 当前页 0~5 */
static u8 cp_no_reset = 0;          /* 1 = 这次离开不发 D0=3（"使用"回首页时） */
static u8 edit_from = 0;            /* 编辑前的花样号，0 = 不是从"编辑此花样"进的 */

void choice_enter(void)
{
	cp_choose = ui_patt_no();
	cp_page = (u8)((cp_choose - 1) / CP_PER);
	cp_no_reset = 0;
	proto_send_mode(D0_MODE_DK);
}

void choice_leave(void)
{
	if (!cp_no_reset)
		proto_send_mode(D0_MODE_RESET);
	cp_no_reset = 0;
}

/* 花样编辑保存后回到花样选择时，让选中项停在刚编辑的花样上（原型 esave：S.choose = ed） */
static void choice_set(u8 no)
{
	cp_choose = no;
	cp_page = (u8)((no - 1) / CP_PER);
}

void choice_key(u16 k)
{
	u8 no;

	switch (k)
	{
	case KY_CHOICE_CHOOSE_1: case KY_CHOICE_CHOOSE_2: case KY_CHOICE_CHOOSE_3: case KY_CHOICE_CHOOSE_4:
		no = (u8)(cp_page * CP_PER + (k - KY_CHOICE_CHOOSE_1) + 1);
		if (no <= PATT_COUNT)
			cp_choose = no;
		break;
	case KY_CHOICE_CPAGE_M1:
		if (cp_page)
			cp_page--;
		break;
	case KY_CHOICE_CPAGE_1:
		if (cp_page < CP_PAGES - 1)
			cp_page++;
		break;
	case KY_CHOICE_USE:
		/* 使用：切到选中的花样（A1），回首页，并发 D0=0 退出对孔模式回正常缝纫
		 * （进花样选择时发了 D0=2；原型原来只发 A1，用户 2026-10-01 定为发 D0=0，原型已同步） */
		set_patt_no(cp_choose);
		cp_no_reset = 1;
		proto_send_mode(D0_MODE_MAIN);
		ui_home();
		break;
	case KY_CHOICE_USEEDIT:
		/* 编辑此花样：记下原来的花样号，临时切到选中的花样进编辑，返回时切回（原型 useedit / back） */
		edit_from = ui_patt_no();
		if (cp_choose != edit_from)
			set_patt_no(cp_choose);
		ui_open(UI_EDIT, 0);
		break;
	default:
		break;
	}
}

void choice_show(void)
{
	u8 r, no, sel, sh;

	page_switch(ui_page_no(PG_CHOICE, 1, 0));
	for (r = 0; r < CP_PER; r++)
	{
		no = (u8)(cp_page * CP_PER + r + 1);
		if (no > PATT_COUNT)
		{
			/* 最后一页只有 3 个花样位：第 4 行显示空底，纽扣和文字不显示 */
			vp_set((u16)(VP_CHOICE_ROW + r), IC_CHOICE_ROW + 2);
			vp_set((u16)(VP_CHOICE_DISC + r), ICON_NONE);
			vp_set((u16)(VP_CHOICE_NO + r), ICON_NONE);
			vp_set((u16)(VP_CHOICE_NAME + r), ICON_NONE);
			continue;
		}
		sel = (no == cp_choose) ? 1 : 0;
		sh = shape_of(no);
		vp_set((u16)(VP_CHOICE_ROW + r), (u16)(IC_CHOICE_ROW + sel));
		vp_set((u16)(VP_CHOICE_DISC + r), (u16)(IC_CHOICE_DISC + sel * SHAPE_COUNT + sh));
		vp_set((u16)(VP_CHOICE_NO + r), (u16)(IC_CHOICE_NO + sel * PATT_COUNT + no - 1));
		vp_set((u16)(VP_CHOICE_NAME + r), (u16)(IC_CHOICE_NAME + sel * SHAPE_COUNT + sh));
	}
	vp_set(VP_CHOICE_PAGE, (u16)(IC_CHOICE_PAGE + cp_page));
}


/* ============================================================================
 * 花样编辑（原型 edit）
 * 调当前花样的速度（±20）、针数（±1）和钉扣花型（每页 4 个，共 4 页）。
 * 每次修改立即写入并发 A1；按"保存"保留修改，按返回键不保存：恢复进页时的数据再发 A1。
 * 离开都发 D0=3；如果是从"编辑此花样"进来的，离开时切回原来的花样号。
 * ============================================================================
 */
#define EP_PER      4
#define EP_PAGES    4               /* 13 个花型 / 每页 4 个，向上取整 */

static u8 ep_page = 0;
static u8 ep_saved = 0;             /* 1 = 按过保存 */
static xdata u16 ep_bak[PATT_WORDS];  /* 进页时的花样数据，不保存返回时恢复 */

void edit_enter(void)
{
	u8 i, no = ui_patt_no();

	ep_page = (u8)(shape_of(no) / EP_PER);
	ep_saved = 0;
	for (i = 0; i < PATT_WORDS; i++)
		ep_bak[i] = store_patt_get(no, i);
}

void edit_leave(void)
{
	u8 i, no = ui_patt_no(), ed = no;   /* ed：刚编辑的花样号（切回原花样前先记下） */
	u8 chg = 0;                         /* 1 = 有字段和进页时不一样（真的改过） */

	if (!ep_saved)
	{
		/* 只把改过的字段写回去；一个都没改就不写、不存盘、不发 A1。
		 * 原来不管改没改都 15 个字全写回（每次都触发一次整块 Flash 写）再发 A1，
		 * 进来看一眼就返回也要写 Flash（2026-10-14 代码审查后改） */
		for (i = 0; i < PATT_WORDS; i++)
		{
			if (store_patt_get(no, i) != ep_bak[i])
			{
				store_patt_set(no, i, ep_bak[i]);
				chg = 1;
			}
		}
		if (chg)
			proto_send_pattern();
	}
	proto_send_mode(D0_MODE_RESET);
	/* 从"编辑此花样"进来、编辑的不是原来的花样时，切回原花样（set_patt_no 会发 A1）。
	 * 编辑的就是当前花样时（edit_from == 现在的花样号）不用切、不发：原来不管一样不一样都调 set_patt_no，
	 * 没改直接返回也会发一条 A1（2026-10-14 用户上屏发现） */
	if (edit_from)
	{
		if (edit_from != no)
			set_patt_no(edit_from);
		edit_from = 0;
	}
	choice_set(ed);
	ep_saved = 0;
}

void edit_key(u16 k)
{
	s32 v;
	u8  sh;

	switch (k)
	{
	case KY_EDIT_PSPD_M1:
	case KY_EDIT_PSPD_1:
		/* 速度 ±20，下限 K71 最小值，上限 K71 当前值（和首页一样）；长按步距乘倍数，再截断 */
		ui_repeat_arm(k);
		v = pw_get(PW_SPEED) + (k == KY_EDIT_PSPD_1 ? 20 : -20) * ui_step_mul();
		pw_set(PW_SPEED, (s16)ui_clamp(v, speed_min(), param_get(K_SPEED_MAX)));
		break;
	case KY_EDIT_PST_M1:
	case KY_EDIT_PST_1:
		/* 针数 ±1，1~99（原型 pst；原程序花型 0、4 以外 +2，原型统一 +1）；长按步距乘倍数，再截断 */
		ui_repeat_arm(k);
		v = pw_get(PW_STITCH) + (k == KY_EDIT_PST_1 ? 1 : -1) * ui_step_mul();
		pw_set(PW_STITCH, (s16)ui_clamp(v, 1, 99));
		break;
	case KY_EDIT_SHAPE_0: case KY_EDIT_SHAPE_1: case KY_EDIT_SHAPE_2: case KY_EDIT_SHAPE_3:
		sh = (u8)(ep_page * EP_PER + (k - KY_EDIT_SHAPE_0));
		if (sh <= SHAPE_MAX)            /* 东昂只有 0~8，后面几个是灰的，按了不响应 */
			pw_set(PW_NO, sh);
		break;
	case KY_EDIT_EPAGE_M1:
		if (ep_page)
			ep_page--;
		break;
	case KY_EDIT_EPAGE_1:
		if (ep_page < EP_PAGES - 1)
			ep_page++;
		break;
	case KY_EDIT_ESAVE:
		/* 保存：数据已经在变量空间里（改的时候就写了），标记已保存再返回 */
		ep_saved = 1;
		store_mark_dirty();
		ui_toast(TS_PATT_SAVED);
		ui_back();
		break;
	default:
		break;
	}
}

void edit_show(void)
{
	u8 r, sh, st, cur = shape_of(ui_patt_no());

	page_switch(ui_page_no(PG_EDIT, 1, 0));
	vp_set(VP_EDIT_BADGE, (u16)(IC_EDIT_BADGE + ui_patt_no() - 1));
	for (r = 0; r < EP_PER; r++)
	{
		sh = (u8)(ep_page * EP_PER + r);
		if (sh >= SHAPE_COUNT)
		{
			vp_set((u16)(VP_EDIT_ROW + r), IC_EDIT_ROW + 3);      /* 空行 */
			vp_set((u16)(VP_EDIT_DISC + r), ICON_NONE);
			vp_set((u16)(VP_EDIT_NAME + r), ICON_NONE);
			continue;
		}
		/* 状态：0 普通、1 选中、2 本机型不可用（东昂 9~12） */
		st = (sh > SHAPE_MAX) ? 2 : (sh == cur) ? 1 : 0;
		vp_set((u16)(VP_EDIT_ROW + r), (u16)(IC_EDIT_ROW + st));
		vp_set((u16)(VP_EDIT_DISC + r), (u16)(IC_EDIT_DISC + st * SHAPE_COUNT + sh));
		vp_set((u16)(VP_EDIT_NAME + r), (u16)(IC_EDIT_NAME + st * SHAPE_COUNT + sh));
	}
	vp_set(VP_EDIT_PAGE, (u16)(IC_EDIT_PAGE + ep_page));
	fd_int(FD_EDIT_SPD, 0, SET_DEF, pw_get(PW_SPEED));
	fd_int(FD_EDIT_ST, 0, SET_DEF, pw_get(PW_STITCH));
}


/* ============================================================================
 * 对孔（原型 dk）
 * 8 个数值卡片（东昂 4 个）：X/Y 原点、X/Y 缩放、X/Y 补偿 1、X/Y 补偿 2。
 * 点卡片选中，下面的 ± 调选中的那一项，每次修改立即发 A1。
 * "压脚 / 对孔"重发 D0=2；"复位并返回首页"发 D0=3 回首页；返回键离开也发 D0=3。
 * ============================================================================
 */
#if MACHINE_PK
#define DK_ITEMS    4
#define DK_ORG_STEP 2               /* 原点步距：通用 1、东昂 2、纽王 4（原程序） */
#elif MACHINE_NW
#define DK_ITEMS    8
#define DK_ORG_STEP 4
#else
#define DK_ITEMS    8
#define DK_ORG_STEP 1
#endif

/* 8 项对应的花样字段，顺序和页面上卡片一致 */
static const u8 code DK_WORD[8] = { PW_XNUM, PW_YNUM, PW_XZOOM, PW_YZOOM, PW_XCOMP1, PW_YCOMP1, PW_XCOMP2, PW_YCOMP2 };

static u8 dk_sel = 0;
static u8 dk_no_reset = 0;          /* 1 = 已经发过 D0=3（复位回首页），离开时不再发 */

void dk_enter(void)
{
	dk_sel = 0;
	dk_no_reset = 0;
	proto_send_mode(D0_MODE_DK);
}

void dk_leave(void)
{
	if (!dk_no_reset)
		proto_send_mode(D0_MODE_RESET);
	dk_no_reset = 0;
}

/* 第 i 项的步距和范围（原型 dkadj）：原点 ±600、缩放 0.1~8.0（0.01 单位 10~800）、补偿 ±150 */
static void dk_limits(u8 i, s16 *step, s16 *lo, s16 *hi)
{
	if (i < 2)      { *step = DK_ORG_STEP; *lo = -600; *hi = 600; }
	else if (i < 4) { *step = 10;          *lo = 10;   *hi = 800; }
	else            { *step = 1;           *lo = -150; *hi = 150; }
}

/* 第 i 项显示成字符串：缩放显示一位小数（240 → "2.4"），其余是整数 */
static void dk_text(u8 i, char *b)
{
	s16 v = pw_get(DK_WORD[i]);

	if (i == 2 || i == 3)
	{
		v = (s16)(v / 10);
		b[0] = (char)('0' + (v / 10) % 10);
		b[1] = '.';
		b[2] = (char)('0' + v % 10);
		b[3] = 0;
	}
	else
		str_int(b, v);
}

void dk_key(u16 k)
{
	s16 step, lo, hi;

	if (k >= KY_DK_DKSEL_0 && k < KY_DK_DKSEL_0 + DK_ITEMS)
	{
		dk_sel = (u8)(k - KY_DK_DKSEL_0);
		return;
	}
	switch (k)
	{
	case KY_DK_DKADJ_M1:
	case KY_DK_DKADJ_1:
		/* 长按连发：步距乘倍数，再按上下限截断 */
		ui_repeat_arm(k);
		dk_limits(dk_sel, &step, &lo, &hi);
		pw_set(DK_WORD[dk_sel], (s16)ui_clamp((s32)pw_get(DK_WORD[dk_sel]) + (s32)(k == KY_DK_DKADJ_1 ? step : -step) * ui_step_mul(), lo, hi));
		break;
	case KY_DK_D0DK:
		proto_send_mode(D0_MODE_DK);
		ui_toast(TS_DK);
		break;
	case KY_DK_DKRESET:
		proto_send_mode(D0_MODE_RESET);
		dk_no_reset = 1;
		ui_home();
		break;
	default:
		break;
	}
}

void dk_show(void)
{
	u8 i;
	char b[12];

	page_switch(ui_page_no(PG_DK, PG_DK_N, MACHINE_PK ? 1 : 0));
	vp_set(VP_DK_BADGE, (u16)(IC_DK_BADGE + ui_patt_no() - 1));
	for (i = 0; i < DK_ITEMS; i++)
	{
		/* 卡片外框 + 名称：普通 / 选中；东昂 4 张大卡片是另一组图 */
#if MACHINE_PK
		vp_set((u16)(VP_DK_CARDPK + i), (u16)(IC_DK_CARDPK + (i == dk_sel ? 4 : 0) + i));
#else
		vp_set((u16)(VP_DK_CARD + i), (u16)(IC_DK_CARD + (i == dk_sel ? 8 : 0) + i));
#endif
		dk_text(i, b);
		fd_str(FD_DK_VAL, i, (i == dk_sel) ? GS_DK46Y : SET_DEF, b);
	}
	/* 调整行名称：X/Y 原点的名称带步距，东昂、纽王另有图（通用 0~7，东昂 X/Y 8、9，纽王 X/Y 10、11） */
#if MACHINE_PK
	vp_set(VP_DK_ADJLAB, (u16)(IC_DK_ADJLAB + (dk_sel < 2 ? 8 + dk_sel : dk_sel)));
#elif MACHINE_NW
	vp_set(VP_DK_ADJLAB, (u16)(IC_DK_ADJLAB + (dk_sel < 2 ? 10 + dk_sel : dk_sel)));
#else
	vp_set(VP_DK_ADJLAB, (u16)(IC_DK_ADJLAB + dk_sel));
#endif
	dk_text(dk_sel, b);
	fd_str(FD_DK_ADJ, 0, SET_DEF, b);
}
