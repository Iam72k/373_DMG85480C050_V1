#include "ui.h"
#include "vp.h"
#include "vp_map.h"
#include "task.h"
#include "home.h"
#include "param.h"
#include "store.h"
#include "proto.h"
#include "lang.h"

/*
 * ============================================================================
 * ui.c —— 页面栈、按键分派、颜色（D1）、提示条、故障 / 计件报警检测、数字字段
 * ============================================================================
 */

#define STACK_MAX       8
#define TOAST_TICKS     26          /* 提示条 1.3 秒（50ms 为单位），和原型一致 */

/* 页面颜色：橘（禁止运行）、蓝（允许运行）、跟随准备状态、跟随上一页 */
#define TH_STOP     0
#define TH_RUN      1
#define TH_FOLLOW   2
#define TH_PREV     3

static const u8 code THEME[UI_COUNT] =
{
	TH_FOLLOW,  /* 首页       */
	TH_STOP,    /* 花样选择   */
	TH_STOP,    /* 花样编辑   */
	TH_RUN,     /* 对孔       */
	TH_FOLLOW,  /* 功能菜单   */
	TH_STOP,    /* 参数列表   */
	TH_PREV,    /* 参数修改   */
	TH_FOLLOW,  /* 密码       */
	TH_FOLLOW,  /* 加固缝     */
	TH_FOLLOW,  /* 计件设置   */
	TH_FOLLOW,  /* 系统设置   */
	TH_FOLLOW,  /* 监控       */
	TH_FOLLOW,  /* 版本信息   */
	TH_STOP,    /* 系统调试   */
	TH_STOP,    /* 踏板参数   */
	TH_RUN,     /* 角度测试   */
	TH_RUN,     /* 动作测试   */
	TH_STOP,    /* 原点设置   */
	TH_STOP,    /* 恢复出厂   */
	TH_STOP,    /* 故障       */
	TH_RUN      /* 计件报警   */
};

/* 各页的返回键（故障、计件报警页没有返回键） */
static const u16 code BACK_KEY[UI_COUNT] =
{
	0, KY_CHOICE_BACK, KY_EDIT_BACK, KY_DK_BACK, KY_MENU_BACK, KY_PLIST_BACK, KY_PEDIT_BACK, KY_PWD_BACK,
	KY_TACK_BACK, KY_PIECE_BACK, KY_SYS_BACK, KY_MON_BACK, KY_VER_BACK, KY_DBG_BACK, KY_PEDAL_BACK,
	KY_ANGLE_BACK, KY_ACT_BACK, KY_ORIGIN_BACK, KY_RESET_BACK, 0, 0
};

u16 ui_arg = 0;

static xdata u8  stk[STACK_MAX];
static xdata u16 stk_arg[STACK_MAX];
static u8  sp = 0;                  /* 栈里页数，stk[sp-1] 是当前页 */
static u8  toast_id = 0;
static u8  toast_left = 0;
static u8  err_last = 0;


/* ---------------- 小工具 ---------------- */

s32 ui_clamp(s32 v, s32 lo, s32 hi)
{
	if (v < lo)
		v = lo;
	if (v > hi)
		v = hi;
	return v;
}

u8 ui_patt_no(void)
{
	u16 no = vp_read(PARAM_VP(PATT_INDEX_ADDR));
	if (no < 1 || no > PATT_COUNT)
		no = 1;
	return (u8)no;
}

void ui_param_send(u16 no)
{
	const PARAM_UNIT code *p = param_by_no(no);

	/* K251~K270 主控不收（见 param.h PARAM_SEND_MAX），只存面板不发；所有页面的下发都经过这里，一处拦住 */
	if (!p || no > PARAM_SEND_MAX)
		return;
	proto_send_param(p->paddr);
	/* 原点、压脚相关参数改完要即时生效：B2 之后再发一条 B4（原程序 vSaveAlterdPar） */
	if (no == 133 || no == 134 || no == 57 || no == 130)
		proto_send(CMD_B4, p->paddr, vp_read(PARAM_VP(p->paddr)));
}

/*
 * 取某页在当前语言下的 DGUS 页号
 *   base     页组起点（ui_res.h 的 PG_xxx，= 中文第一种背景的页号）
 *   n        本组每种语言的背景数（PG_xxx_N，只有一种背景时传 1）
 *   variant  背景变体序号 0 ~ n-1（橘 / 蓝、只读、东昂布局等）
 * 返回：base + 语言 × n + variant。每组按 LANG_SLOTS 种语言预留了页号（gen_ui.mjs 分配），
 * 语言来自 ui_lang()（K20 - 1，超出已出图的语言时按中文）。
 * 各语言页面上图标区域的 VP 取值相同（英文页控件把同一个值映射到英文图），所以只有页号要按语言算。
 */
u16 ui_page_no(u16 base, u8 n, u8 variant)
{
	return (u16)(base + (u16)ui_lang() * n + variant);
}


/* ---------------- 字段（每个字符一个变量图标） ---------------- */

/* 字符在字形套里的序号，顺序和 ui_res.h 的 UI_GLYPHS 一致；不认识的按空格 */
static u8 glyph(char c)
{
	if (c >= '0' && c <= '9')
		return (u8)(c - '0');
	switch (c)
	{
	case '-': return 10;
	case '.': return 11;
	case '/': return 12;
	case 'K': return 14;
	case 'S': return 15;
	case 'A': return 16;
	case 'V': return 17;
	case 'E': return 18;
	case DEG: return 19;
	default:  return 13;
	}
}

/*
 * 把字符串 s 显示到字段里：每个格子一个变量图标，按对齐方式决定字符落在哪几格，其余格子不显示
 *   vp/n/al/set   字段的 VP、最多字符数、对齐（0 左 1 右 2 居中）、默认字形起始序号（ui_res.h 的 FD_xxx 展开）
 *   idx           同名字段的第几个；set2 = SET_DEF 用默认字形，否则用它
 * 居中对齐的字段有 2n-1 格（每格错开半个字宽），第 k 个字符放在第 (n - len + 2k) 格。
 *
 * 【内容没变就不写】页面每 50ms 刷新一次都会调到这里。先算出每一格该显示什么，和 VP 里现在的值逐格比较，
 * 全都一样就直接返回，不写任何 VP。
 *   - 以前每次都"先把所有格子写成 ICON_NONE、再写字符"：屏正好在清空之后、写字符之前刷新画面时数字会消失一下，
 *     参数列表页的页码、数值看得出低频闪烁（2026-09-30 用户反馈）。
 *   - 试过"每格直接写最终值、不先清空"：上屏后页码、数值显示错乱（2026-09-30 实测），
 *     所以内容变了的时候仍然按原来验证过的顺序：先全部清空，再写字符。
 */
static u16 fd_slot(u8 k, u8 al, u8 first, u8 len, u16 set, const char *s)
{
	u8 off;

	if (k < first)
		return ICON_NONE;
	off = (u8)(k - first);
	if (al == 2)
	{
		/* 居中：字符隔一格放一个 */
		if ((off & 1) == 0 && (off >> 1) < len)
			return (u16)(set + glyph(s[off >> 1]));
		return ICON_NONE;
	}
	return (off < len) ? (u16)(set + glyph(s[off])) : ICON_NONE;
}

void fd_str(u16 vp, u8 n, u8 al, u16 set, u8 idx, u16 set2, const char *s)
{
	u8 slots = (al == 2) ? (u8)(n * 2 - 1) : n;
	u8 len = 0, k, first;
	u16 base = (u16)(vp + (u16)idx * slots);

	if (set2 != SET_DEF)
		set = set2;
	while (s[len] && len < n)
		len++;
	/* 第一个字符所在的格子：左对齐 0，右对齐和居中 n - len */
	first = (al == 0) ? 0 : (u8)(n - len);

	/* 和屏上现在的值逐格比较，全一样就不写 */
	for (k = 0; k < slots; k++)
		if (vp_read((u16)(base + k)) != fd_slot(k, al, first, len, set, s))
			break;
	if (k == slots)
		return;

	/* 有变化：先全部清空，再写字符（原来验证过显示正确的顺序） */
	for (k = 0; k < slots; k++)
		vp_write((u16)(base + k), ICON_NONE);
	for (k = 0; k < slots; k++)
		if (fd_slot(k, al, first, len, set, s) != ICON_NONE)
			vp_write((u16)(base + k), fd_slot(k, al, first, len, set, s));
}

u8 str_int(char *buf, s32 v)
{
	char t[11];
	u8 n = 0, i = 0;
	u32 u;

	if (v < 0)
	{
		buf[i++] = '-';
		u = (u32)(-v);
	}
	else
		u = (u32)v;
	do
	{
		t[n++] = (char)('0' + u % 10);
		u /= 10;
	} while (u && n < 10);
	while (n)
		buf[i++] = t[--n];
	buf[i] = 0;
	return i;
}

void fd_int(u16 vp, u8 n, u8 al, u16 set, u8 idx, u16 set2, s32 v)
{
	char b[12];
	str_int(b, v);
	fd_str(vp, n, al, set, idx, set2, b);
}


/* ---------------- 颜色 ---------------- */

/*
 * 栈里第 depth 层页面的颜色。参数修改页（TH_PREV）取它下面一层的颜色，
 * 可能连着好几层，用循环往下找（C51 函数默认不可重入，不能递归）
 */
static u8 theme_of(u8 depth)
{
	u8 t;

	for (;;)
	{
		t = THEME[stk[depth]];
		if (t != TH_PREV)
			break;
		if (depth == 0)
			return TH_STOP;
		depth--;
	}
	if (t == TH_FOLLOW)
		return home_ready() ? TH_RUN : TH_STOP;
	return t;
}

u8 ui_run_theme(void)
{
	/* 故障页本来是橘色（禁止运行）；按过"清除故障"后要保持 D1=0，让主控去清除故障
	 * （原程序 vSys_Error：S 键发 D1 允许运行）。不然 50ms 后又会被改回禁止 */
	if (ui_cur() == UI_ERR && err_allow)
		return 1;
	return (theme_of((u8)(sp - 1)) == TH_RUN) ? 1 : 0;
}

u8 ui_theme_idx(void)
{
	return ui_run_theme();
}


/* ---------------- 页面栈 ---------------- */

u8 ui_cur(void)
{
	return stk[sp - 1];
}

u8 ui_prev(void)
{
	return (sp > 1) ? stk[sp - 2] : UI_HOME;
}

static void enter(u8 id)
{
	switch (id)
	{
	case UI_HOME:   home_enter();   break;
	case UI_CHOICE: choice_enter(); break;
	case UI_EDIT:   edit_enter();   break;
	case UI_DK:     dk_enter();     break;
	case UI_PLIST:  plist_enter();  break;
	case UI_PEDIT:  pedit_enter();  break;
	case UI_PWD:    pwd_enter();    break;
	case UI_PEDAL:  pedal_enter();  break;
	case UI_ANGLE:  angle_enter();  break;
	case UI_ACT:    act_enter();    break;
	case UI_ORIGIN: origin_enter(); break;
	default: break;
	}
}

static void leave(u8 id)
{
	switch (id)
	{
	case UI_HOME:   home_leave();   break;
	case UI_CHOICE: choice_leave(); break;
	case UI_EDIT:   edit_leave();   break;
	case UI_DK:     dk_leave();     break;
	case UI_DBG:    dbg_leave();    break;
	case UI_PEDAL:  pedal_leave();  break;
	case UI_ANGLE:  angle_leave();  break;
	case UI_ACT:    act_leave();    break;
	case UI_ORIGIN: origin_leave(); break;
	default: break;
	}
}

void ui_redraw(void)
{
	switch (ui_cur())
	{
	case UI_CHOICE: choice_show(); break;
	case UI_EDIT:   edit_show();   break;
	case UI_DK:     dk_show();     break;
	case UI_MENU:   menu_show();   break;
	case UI_PLIST:  plist_show();  break;
	case UI_PEDIT:  pedit_show();  break;
	case UI_PWD:    pwd_show();    break;
	case UI_TACK:   tack_show();   break;
	case UI_PIECE:  piece_show();  break;
	case UI_SYS:    sys_show();    break;
	case UI_MON:    mon_show();    break;
	case UI_VER:    ver_show();    break;
	case UI_DBG:    page_switch(ui_page_no(PG_DBG, 1, 0));    break;
	case UI_PEDAL:  pedal_show();  break;
	case UI_ANGLE:  angle_show();  break;
	case UI_ACT:    act_show();    break;
	case UI_ORIGIN: origin_show(); break;
	case UI_RESET:  page_switch(ui_page_no(PG_RESET, 1, 0));  break;
	case UI_ERR:    err_show();    break;
	case UI_ALARM:  page_switch(ui_page_no(PG_ALARM, 1, 0));  break;
	default: break;
	}
	if (ui_cur() != UI_HOME)
		vp_set(VP_UI_TOAST, toast_left ? (u16)(IC_UI_TOAST + toast_id) : ICON_NONE);
}

void ui_open(u8 id, u16 arg)
{
	if (id == UI_HOME)
	{
		ui_home();
		return;
	}
	if (sp >= STACK_MAX)
		return;
	if (ui_cur() == UI_HOME)
		leave(UI_HOME);
	if (id == UI_ERR)
		err_allow = 0;                  /* 每次进故障页都从"禁止运行"开始 */
	stk[sp] = id;
	stk_arg[sp] = arg;
	sp++;
	ui_arg = arg;
	vp_write(VP_KEY, KEY_NONE);
	enter(id);
	ui_redraw();
}

void ui_replace(u8 id, u16 arg)
{
	sp--;
	ui_open(id, arg);
}

void ui_back(void)
{
	u8 id = ui_cur();

	if (sp <= 1)
		return;
	leave(id);
	sp--;
	ui_arg = stk_arg[sp - 1];
	vp_write(VP_KEY, KEY_NONE);
	if (ui_cur() == UI_HOME)
		home_enter();
	else
		ui_redraw();
}

void ui_home(void)
{
	while (sp > 1)
	{
		leave(stk[sp - 1]);
		sp--;
	}
	stk[0] = UI_HOME;
	sp = 1;
	home_enter();
}

void ui_toast(u8 ts)
{
	toast_id = ts;
	toast_left = TOAST_TICKS;
}


/* ---------------- 故障、计件报警 ---------------- */

/*
 * 故障：主控故障码（C2）或面板自己判的通讯故障（E-07）变成非 0、或者变了，就进故障页（原程序 vErrorDetect）；
 * 在故障页上故障码归零就自动回首页。
 */
static void check_err(void)
{
	u8 e = proto_err();

	if (e && e != err_last)
	{
		err_last = e;
		/* 出故障先取消准备，磨合（P25）开着一起关：D1=0、B2 P25=0、D0=0。
		 * 不然清除故障后主控可能接着磨合循环（用户 2026-10-06 定，原程序没有） */
		home_cancel_ready();
		ui_home();
		ui_open(UI_ERR, e);
		return;
	}
	if (!e)
	{
		err_last = 0;
		if (ui_cur() == UI_ERR)
			ui_home();
	}
}

/*
 * 计件报警（原程序 vPieceWarning）：P29≠0、P27≠0，且（P28=4 且计件值=0）或（P28=3 且计件值=P27）。
 * 参数表里 P28 最大是 2，所以实际不会触发，照原程序保留。
 */
static void check_alarm(void)
{
	s32 m = param_get(28), set = param_get(27);
	u16 c = main_state.piece_cnt;

	if (ui_cur() == UI_ALARM || ui_cur() == UI_ERR || !proto_ready())
		return;
	if (!param_get(29) || !set)
		return;
	if ((m == 4 && c == 0) || (m == 3 && c == (u16)set))
	{
		ui_home();
		ui_open(UI_ALARM, 0);
	}
}


/* ---------------- 周期任务 ---------------- */

void ui_init(void)
{
	stk[0] = UI_HOME;
	sp = 1;
	toast_left = 0;
	err_last = 0;
}

/* ---------------- 数值加减键长按连发 ----------------
 * DGUS 的"按键值返回"控件只在按下那一下写一次键码，不会自己重复，所以长按由 OS 做：
 * 加减键被处理时登记键码和按下的坐标；之后每 10ms 读触摸屏状态系统变量 0x0016
 * （T5L系统变量接口说明：D6 = 0x00 松开 / 0x01 第一次按压 / 0x02 抬起 / 0x03 按压中，D5:D4 = X，D3:D2 = Y），
 * 手指还按着并且没滑出按键，就按节奏把键码写回 VP_KEY，由各页照常处理一次。
 * 步幅倍数按"从按下算起"的时间：不到 1 秒 ×1，1 秒 ×2，2 秒 ×5，3 秒起 ×10 封顶。
 * 各页都是"当前值 + 方向 × 步距 × 倍数"再按上下限截断，所以倍数再大最后一下也不会越界。
 */
#define VP_SYS_TP       0x0016      /* 触摸屏状态系统变量（4 个字）                  */
#define TP_PRESS_FIRST  0x01        /* D6：第一次按压                                */
#define TP_PRESSING     0x03        /* D6：按压中                                    */
#define RP_DELAY_MS     500         /* 按住多久开始连发（ms）                        */
#define RP_PERIOD_MS    100         /* 连发间隔（ms），每次步幅按当时的倍数          */
#define RP_MOVE_MAX     40          /* 手指离开按下位置超过这么多像素就当滑出按键，停 */
#define RP_HOLD_MAX     60000       /* 计时封顶（ms），防止 16 位回绕                */

static u16 rp_key = 0;              /* 正在长按的加减键键码，0 = 没有                */
static u16 rp_ms = 0;               /* 从按下算起已经按了多久（ms）                  */
static u16 rp_next = 0;             /* 按到这个时间就连发下一次（ms）                */
static u16 rp_x = 0, rp_y = 0;      /* 按下时的坐标                                  */
static u8  rp_inj = 0;              /* 1 = VP_KEY 里的键码是连发写进去的，不是真按下 */

static void pend_flush(void);

/* 读触摸屏状态：返回 D6 状态，坐标写进 *x、*y */
static u8 tp_read(u16 *x, u16 *y)
{
	u8 b[6];

	sys_read_vp(VP_SYS_TP, b, 3);           /* b[0] = D7（0x5A 更新标记）、b[1] = D6 状态、b[2..3] X、b[4..5] Y */
	*x = ((u16)b[2] << 8) | b[3];
	*y = ((u16)b[4] << 8) | b[5];
	return b[1];
}

void ui_repeat_arm(u16 key)
{
	/* 连发写进去的键码被处理时也会调到这里：不重置，继续计时（倍数才会越来越大） */
	if (rp_inj && key == rp_key)
	{
		rp_inj = 0;
		return;
	}
	rp_inj = 0;
	pend_flush();                           /* 上一次按住攒下的协议还没发（紧接着又按了），先发掉 */
	rp_key = key;
	rp_ms = 0;
	rp_next = RP_DELAY_MS;
	tp_read(&rp_x, &rp_y);
}

s8 ui_step_mul(void)
{
	if (!rp_key || rp_ms < 1000)
		return 1;
	if (rp_ms < 2000)
		return 2;
	if (rp_ms < 3000)
		return 5;
	return 10;
}

/* ---------------- 加减键的协议延后到松手再发 ----------------
 * 长按连发时数值每 0.1 秒变一次，如果每次都发 B2 / A1，按 3 秒就是几十条，
 * 把发送队列占满、主控也跟着频繁改参数（用户 2026-09-30 提出）。
 * 所以加减键改值时只记下"松手后要发什么"，屏上数值照常实时变；手指抬起（或滑出按键）时发一次最终值。
 * 快速点一下也是松手才发，只晚十几毫秒。没有按住加减键时（rp_key = 0）照常立即发送。
 */
static u16 pend_param = 0;          /* 松手后要发的参数号（B2，原点 / 压脚参数另加 B4），0 = 没有 */
static u8  pend_patt = 0;           /* 1 = 松手后要发 A1（当前花样）                             */

/* 把记下的协议发出去（松手时调用） */
static void pend_flush(void)
{
	if (pend_param)
		ui_param_send(pend_param);
	if (pend_patt)
		proto_send_pattern();
	pend_param = 0;
	pend_patt = 0;
}

void ui_send_param(u16 no)
{
	if (!rp_key)
	{
		ui_param_send(no);
		return;
	}
	/* 按住期间只改同一个参数；万一换了别的参数，先把上一个发掉 */
	if (pend_param && pend_param != no)
		ui_param_send(pend_param);
	pend_param = no;
}

void ui_send_pattern(void)
{
	if (!rp_key)
	{
		proto_send_pattern();
		return;
	}
	pend_patt = 1;
}

/* 停止长按：清掉登记的键，把按住期间攒下的协议发出去 */
static void rp_stop(void)
{
	rp_key = 0;
	pend_flush();
}

/* 10ms 调用（ui_tick_10ms 开头）：手指还按着就计时、到点连发；抬手或滑出就停，并发出最终值 */
static void ui_repeat_tick(void)
{
	u16 x, y;
	u8 st;

	rp_inj = 0;                             /* 上一次连发的键码如果没被处理（比如已经切页），作废 */
	if (!rp_key)
		return;
	st = tp_read(&x, &y);
	if ((st != TP_PRESS_FIRST && st != TP_PRESSING) ||
	    (x > rp_x ? x - rp_x : rp_x - x) > RP_MOVE_MAX ||
	    (y > rp_y ? y - rp_y : rp_y - y) > RP_MOVE_MAX)
	{
		rp_stop();
		return;
	}
	/* 计时封顶：到 RP_HOLD_MAX 时把"已按时间"和"下次连发时刻"一起往回拨一个连发周期，
	 * 倍数照样是 ×10、连发不停。原来只是 rp_ms 不再增加，而 rp_next 每次连发后还是 rp_ms + 100，
	 * rp_ms 永远追不上 rp_next，按住 60 秒后就不连发了（2026-10-14 代码审查发现） */
	if (rp_ms >= RP_HOLD_MAX)
	{
		rp_ms -= RP_PERIOD_MS;
		rp_next -= RP_PERIOD_MS;
	}
	rp_ms += 10;
	if (rp_ms >= rp_next)
	{
		rp_next = (u16)(rp_ms + RP_PERIOD_MS);
		rp_inj = 1;
		vp_write(VP_KEY, rp_key);           /* 下面马上读到，按真按键一样处理 */
	}
}

/* ---------------- 按住一段时间才生效的键 ----------------
 * 东昂首页"结束重针"：原程序 2026-09-23 把"短按进 K112"改成"长按 3 秒进"（KEY_JSCZ 短按不响应、
 * KEY_JSCZ_3S 才进参数页，防止误碰），用户 2026-10-04 定触摸屏也照做。
 * DGUS"按键值返回"只在按下那一下写一次键码，所以和上面的长按连发一样由 OS 读触摸屏状态 0x0016 计时：
 *   ui_hold 第一次被调（真按下）-> 记下坐标从 0 计时，返回 0；
 *   ui_hold_tick 每 10ms 看手指还按着、没滑出（判断标准和连发一样），到时间把键码写回 VP_KEY；
 *   页面紧接着处理到它，ui_hold 认出是写回来的那一下，返回 1。
 * 中途抬手 / 滑出就作废，不执行任何动作（原程序按不到 3 秒松手也是什么都不做）。
 */
static u16 hd_key = 0;              /* 正在计时的键码，0 = 没有                         */
static u16 hd_ms = 0;               /* 已经按住多久（ms）                               */
static u16 hd_need = 0;             /* 要按住多久（ms）                                 */
static u16 hd_x = 0, hd_y = 0;      /* 按下时的坐标                                     */
static u16 hd_fire = 0;             /* 到时间写回 VP_KEY 的键码，等页面处理；0 = 没有    */

u8 ui_hold(u16 key, u16 ms)
{
	if (hd_fire && key == hd_fire)          /* 按住够时间后写回来的那一下：执行 */
	{
		hd_fire = 0;
		return 1;
	}
	hd_fire = 0;                            /* 真按下：从头计时 */
	hd_key = key;
	hd_ms = 0;
	hd_need = ms;
	tp_read(&hd_x, &hd_y);
	return 0;
}

/* 10ms 调用（ui_tick_10ms 开头，在页面读键之前）：计时，到点写回键码；抬手或滑出就作废 */
static void ui_hold_tick(void)
{
	u16 x, y;
	u8 st;

	hd_fire = 0;                            /* 上一次写回的键码没被处理（比如已经切页、主控在运行），作废 */
	if (!hd_key)
		return;
	st = tp_read(&x, &y);
	if ((st != TP_PRESS_FIRST && st != TP_PRESSING) ||
	    (x > hd_x ? x - hd_x : hd_x - x) > RP_MOVE_MAX ||
	    (y > hd_y ? y - hd_y : hd_y - y) > RP_MOVE_MAX)
	{
		hd_key = 0;                         /* 没按够时间就松手 / 滑出：作废 */
		return;
	}
	hd_ms += 10;
	if (hd_ms >= hd_need)
	{
		hd_fire = hd_key;
		hd_key = 0;                         /* 只触发一次，手指继续按着也不再触发 */
		vp_write(VP_KEY, hd_fire);          /* 下面马上读到，按真按键一样处理 */
	}
}

void ui_tick_10ms(void)
{
	u8  id = ui_cur();
	u16 key;

	ui_repeat_tick();
	ui_hold_tick();

	if (id == UI_HOME)
	{
		home_tick_10ms();
		return;
	}
	key = vp_read(VP_KEY);
	if (key == KEY_NONE)
		return;
	vp_write(VP_KEY, KEY_NONE);
	if ((key >> 8) != (u16)(id + 1))    /* 键码高字节 = 页面组，不是本页的键（切页前按下的）丢掉 */
		return;
	if (key == BACK_KEY[id])
	{
		ui_back();
		return;
	}
	switch (id)
	{
	case UI_CHOICE: choice_key(key); break;
	case UI_EDIT:   edit_key(key);   break;
	case UI_DK:     dk_key(key);     break;
	case UI_MENU:   menu_key(key);   break;
	case UI_PLIST:  plist_key(key);  break;
	case UI_PEDIT:  pedit_key(key);  break;
	case UI_PWD:    pwd_key(key);    break;
	case UI_TACK:   tack_key(key);   break;
	case UI_PIECE:  piece_key(key);  break;
	case UI_SYS:    sys_key(key);    break;
	case UI_DBG:    dbg_key(key);    break;
	case UI_PEDAL:  pedal_key(key);  break;
	case UI_ANGLE:  angle_key(key);  break;
	case UI_ACT:    act_key(key);    break;
	case UI_ORIGIN: origin_key(key); break;
	case UI_RESET:  reset_key(key);  break;
	case UI_ERR:    err_key(key);    break;
	case UI_ALARM:  alarm_key(key);  break;
	default: break;
	}
	if (ui_cur() != UI_HOME)
		ui_redraw();
}

void ui_tick_50ms(void)
{
	if (toast_left)
		toast_left--;
	check_err();
	check_alarm();
	home_tick_bg();                     /* 运行结束补做取消准备（运行中能进菜单，不一定在首页） */
	/* D1：当前页是蓝色就允许运行，橘色禁止；状态没变 proto_set_run 不会重发 */
	proto_set_run(ui_run_theme());
	if (ui_cur() == UI_HOME)
		home_tick_50ms();
	else
		ui_redraw();
}
