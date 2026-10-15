#include "ui.h"
#include "vp.h"
#include "vp_map.h"
#include "task.h"
#include "param.h"
#include "store.h"
#include "proto.h"
#include "lang.h"
#include "home.h"

/*
 * ============================================================================
 * pg_param.c —— 参数类页面：参数列表、参数修改、密码、加固缝、计件设置、系统设置
 * ============================================================================
 * 行为照 UI素材/界面跳转原型.html（plist / pedit / pwd / tack / piece / sys 页和
 * A.pedit、key、pstep、pdef、psave、pswok、tog、pc、pmode、plang、aging、par:n 步进），
 * 参考原 GD32 程序 SysPar.c 的 vParamSet、vCodeOperate（DOC/原GD代码功能分析.md 6.4、6.5）。
 *
 * 和原程序的差别（以原型为准）：
 *   - 参数修改页用 ± 和数字键盘改值，按"保存"才生效并下发；原程序是每按一次 ± 立即保存
 *   - ± 越界停在上下限，不循环（原型 pstep 用 clamp）
 * 页面上直接带 ± 的参数（加固缝、计件、系统设置、原点）照原型每按一次立即保存并下发 B2。
 * ============================================================================
 */

/* 参数编号 */
#define K_SPEED         1           /* P01：在参数页代表"当前花样的速度" */
#define K_LANG          20
#define K_VOLUME        21
#define K_LED           23
#define K_BACKLIGHT     24
#define K_AGING         25
#define K_AGING_T       26
#define K_PIECE_SET     27
#define K_PIECE_MODE    28
#define K_PIECE_RATE    29
#define K_PIECE_UPDN    19
#define K_SX            55
#define K_SPEED_MAX     71
#define K_PASSWORD      72          /* 系统密码：只读 */
#define K_TACK_F        244         /* 前加固缝开关（隐藏参数） */
#define K_TACK_B        245         /* 后加固缝开关 */
#define K_PATT_INDEX    255         /* 当前花样号（面板内部，三级参数里可改） */

/* 系统变量 0x0082：背光亮度（高字节 = 点亮时亮度 0x00~0x64，低字节 = 待机亮度） */
#define VP_SYS_LED      0x0082


/* ---------------- 共用 ---------------- */

/* 读参数值。P01 在参数页代表当前花样速度（原程序、原型都这样） */
static s32 pv_get(u16 no)
{
	if (no == K_SPEED)
		return (s16)store_patt_get(ui_patt_no(), PW_SPEED);
	return param_get(no);
}

/* 参数上下限。P01 的上限取 K71 当前值（最高速度锁定） */
static void pv_limits(u16 no, s32 *lo, s32 *hi)
{
	const PARAM_UNIT code *p = param_by_no(no);

	*lo = p ? p->v_min : 0;
	*hi = p ? (s32)p->v_max : 0;
	if (no == K_SPEED)
		*hi = param_get(K_SPEED_MAX);
}

/* 背光：P24（1~10）→ 亮度 10%~100%（原程序 PB4 PWM 亮度 = P24）。
 * 系统设置改亮度、参数修改改 P24、恢复出厂后都要调一次，屏幕亮度才马上跟着变（声明在 ui.h） */
void apply_backlight(void)
{
	u8 b[2];
	s32 v = param_get(K_BACKLIGHT) * 10;

	b[0] = (u8)ui_clamp(v, 10, 100);
	b[1] = b[0];
	sys_write_vp(VP_SYS_LED, b, 1);
}

/*
 * 页面上 ± 直接改参数：按步距加减、限幅、存盘、下发（原型 par:n）
 *   key  这次的键码：登记长按连发（ui_repeat_arm），按住越久步幅倍数越大
 *   no   参数号；dir = ±1 方向
 * 倍数乘在步距上，param_step 里照常按上下限截断，最后一下不会越界。
 */
static void step_send(u16 key, u16 no, s8 dir)
{
	s32 old = param_get(no);

	ui_repeat_arm(key);
	param_step(no, (s8)(dir * ui_step_mul()));
	/* 值没变（已经在上限 / 下限还继续按）就不发，用户 2026-10-01 要求 */
	if (param_get(no) == old)
		return;
	ui_send_param(no);                      /* 按住加减键期间不发，松手发一次最终值 */
	if (no == K_BACKLIGHT)
		apply_backlight();
}


/* ============================================================================
 * 参数列表（原型 plist）
 * 一级 / 二级 / 三级参数和压脚参数组。每页 7 行：行图（编号 + 名称 + 范围）+ 当前值。
 * 行图在机型图标库（中文 55_机型图标.icl / 英文 15_机型图标_EN.icl）：序号 = 参数号 - 1，第 270 张是空行。三个机型的库序号相同、
 * 内容按各自参数表出图，所以 OS 换机型只改 MACHINE_X，DGUS 换对应机型的库文件即可。
 * 点一行进参数修改页。
 * ============================================================================
 */
#define PL_PER      7
/* 一个列表最多多少个参数：参数一共 K1~K270，开成 270 怎么都不会截断（三级现在 通用 / 纽王 191、东昂 190 个）。
 * 2026-10-04 上屏发现：原来开 160（以为三级约 156 个），但 K146~K160 在原程序和本表里是 #if 1 那支
 * （RESERVED，归三级），三级实际 171 / 170 个，超出的 K241~K250 被截掉，三级只显示到 K240。
 * 参数号会到 270、个数也可能超过 255，所以列表、计数、行序号都用 u16 */
#define PL_MAX      270
#define PL_ROW_EMPTY 270            /* 行图里空行的序号（参数 1~270 占 0~269） */

/* 压脚参数组（原型 GROUPS.yj，原程序压脚快捷 PAR_ENTER_FLAG_DK） */
static const u8 code YJ_LIST[] = { 57, 56, 58, 60, 61, 62, 80, 81, 87, 88, 89, 90, 91 };

static xdata u16 pl_no[PL_MAX];     /* 当前列表里的参数号（1~270） */
static u16 pl_cnt = 0;
static u8 pl_page = 0;              /* 最多 (270 + 6) / 7 = 39 页 */
static u8 pl_lv = LV_P1;

/*
 * 按级别建列表，规则和生成行图的 tools/html_export/params.mjs 一致：
 *   一级 / 二级：有效（VALID）且等级 = 0 / 1
 *   三级：一级、二级都不显示的全部参数（K1~K270），给调试人员用（用户 2026-10-04 定）。
 *     原来只放 RESERVED 且 ≤ P250（原程序参数页只翻到 K250）；K251~K270 是面板内部数据，
 *     范围在 param_table.c 里限好，改了只存面板、不发主控（ui_param_send 里拦住）
 */
void plist_enter(void)
{
	u16 i, n = param_total();
	const PARAM_UNIT code *p;
	u8 shown;

	pl_lv = (u8)ui_arg;
	pl_cnt = 0;
	pl_page = 0;
	if (pl_lv == LV_YJ)
	{
		for (i = 0; i < sizeof(YJ_LIST); i++)
			pl_no[pl_cnt++] = YJ_LIST[i];
		return;
	}
	for (i = 0; i < n && pl_cnt < PL_MAX; i++)
	{
		p = param_at(i);
		shown = (p->enable == VALID && (p->level == PAR_LEVEL_0 || p->level == PAR_LEVEL_1)) ? 1 : 0;
		if (pl_lv == LV_P3 ? !shown : (p->enable == VALID && p->level == pl_lv))
			pl_no[pl_cnt++] = p->no;
	}
}

static u8 pl_pages(void)
{
	return (u8)(pl_cnt ? (pl_cnt + PL_PER - 1) / PL_PER : 1);
}

void plist_key(u16 k)
{
	u16 i;

	if (k >= KY_PLIST_PEDIT_0 && k <= KY_PLIST_PEDIT_6)
	{
		i = (u16)pl_page * PL_PER + (k - KY_PLIST_PEDIT_0);
		if (i < pl_cnt)
			ui_open(UI_PEDIT, pl_no[i]);
		return;
	}
	if (k == KY_PLIST_LPAGE_M1 && pl_page)
		pl_page--;
	if (k == KY_PLIST_LPAGE_1 && pl_page + 1 < pl_pages())
		pl_page++;
}

void plist_show(void)
{
	u8 r;
	u16 i;
	char b[10];

	page_switch(ui_page_no(PG_PLIST, 1, 0));
	vp_set(VP_PLIST_TITLE, (u16)(IC_PLIST_TITLE + pl_lv));
	for (r = 0; r < PL_PER; r++)
	{
		i = (u16)pl_page * PL_PER + r;
		if (i < pl_cnt)
		{
			vp_set((u16)(VP_PLIST_ROW + r), (u16)(IC_PLIST_ROW + pl_no[i] - 1));
			fd_int(FD_PLIST_VAL, r, SET_DEF, pv_get(pl_no[i]));
		}
		else
		{
			vp_set((u16)(VP_PLIST_ROW + r), (u16)(IC_PLIST_ROW + PL_ROW_EMPTY));
			fd_str(FD_PLIST_VAL, r, SET_DEF, "");
		}
	}
	/* 页码 "当前页 / 总页数" */
	r = str_int(b, pl_page + 1);
	b[r++] = ' ';
	b[r++] = '/';
	b[r++] = ' ';
	str_int(b + r, pl_pages());
	fd_str(FD_PLIST_PAGE, 0, SET_DEF, b);
}


/* ============================================================================
 * 参数修改（原型 pedit）
 * 大数字显示输入中的值；± 按步距从当前值（或已输入的值）加减并限幅；数字键盘输入最多 5 位，
 * "±" 切换正负号，"退格"键 删一位；"恢复默认"填入出厂值；"保存"限幅后写入并下发，然后返回。
 * 输入超出范围（大于上限或小于下限）时提示"超出范围，保存时按上下限处理"，数字不变色。K72 系统密码只读。
 * 页面颜色跟随上一页（从蓝色页进来就是蓝色）。
 * ============================================================================
 */
static u16 pe_no = 1;
static xdata char pe_buf[8];        /* 输入中的字符串，空 = 还没输入（显示当前值） */
static u8 pe_len = 0;
static u8 pe_set = 0;               /* 1 = 已经输入过（显示 pe_buf） */

void pedit_enter(void)
{
	pe_no = ui_arg;
	pe_len = 0;
	pe_buf[0] = 0;
	pe_set = 0;
}

/* 输入的字符串是否是个数（不是空、也不只是一个 "-"） */
static u8 pe_valid(void)
{
	return (pe_set && pe_len && !(pe_len == 1 && pe_buf[0] == '-')) ? 1 : 0;
}

static s32 pe_atoi(void)
{
	u8 i = 0, neg = 0;
	s32 v = 0;

	if (pe_buf[0] == '-')
	{
		neg = 1;
		i = 1;
	}
	for (; i < pe_len; i++)
		v = v * 10 + (pe_buf[i] - '0');
	return neg ? -v : v;
}

static void pe_put(s32 v)
{
	pe_len = str_int(pe_buf, v);
	pe_set = 1;
}

/* 保存后的附加动作（原型 psave，原程序 vSaveAlterdPar / S 键）
 * 返回 1 = 已保存（或值没变不用存）；0 = 不让保存（没准备时把 P25 改成 1），已经弹了原因提示，调用处留在本页 */
static u8 pe_save(s32 v)
{
	s32 lo, hi;

	pv_limits(pe_no, &lo, &hi);
	v = ui_clamp(v, lo, hi);
	/* 和当前值一样就不写、不发（B2 / A1 / B1 都不发），用户 2026-10-01 要求 */
	if (v == pv_get(pe_no))
		return 1;
	/* 磨合 P25 只能在准备后打开（和系统设置页一样，用户 2026-10-06 定）；参数页只能在准备前进，所以这里改成 1 总是提示 */
	if (pe_no == K_AGING && v && !home_ready())
	{
		ui_toast(TS_AGING_UNREADY);
		return 0;                            /* 不保存，留在本页（调用处不再弹"已保存"、不返回） */
	}
	if (pe_no == K_SPEED)
	{
		/* P01 = 当前花样速度：写花样并发 A1 */
		store_patt_set(ui_patt_no(), PW_SPEED, (u16)v);
		proto_send_pattern();
		return 1;
	}
	param_set(pe_no, v);
	if (pe_no > PARAM_SEND_MAX)
	{
		/* K251~K270 面板内部数据：只存面板、不发 B2（主控不收）。
		 * K255 当前花样号改了等于换花样，照首页换花样（home.c select_slot）发 A1 */
		if (pe_no == K_PATT_INDEX)
			proto_send_pattern();
		return 1;
	}
	if (pe_no == K_PIECE_SET)
	{
		/* P27 改完发整包 B1，再按开关补发 P111 / P112（原程序） */
		proto_send(CMD_B1, 0, 0);
		ui_param_send(111);
		ui_param_send(112);
		return 1;
	}
	ui_param_send(pe_no);
	/* 前 / 后加固缝开关 K244 / K245 管着 P111 / P112 发给主控的值（关着发 0，见 proto.c b2_value），
	 * 开关变了要把 P111 / P112 按新开关重发一次，和加固缝页切开关（tack_key）一样。
	 * 原来三级参数里直接改 K244 / K245 只发了开关本身，主控那边的加固缝针数一直是旧值（2026-10-14 代码审查发现） */
	if (pe_no == K_TACK_F)
		ui_param_send(111);
	if (pe_no == K_TACK_B)
		ui_param_send(112);
	if (pe_no == K_AGING)
		proto_send_mode(v ? D0_MODE_AGING : D0_MODE_MAIN);     /* 老化开关 → D0=1 / 0 */
	if (pe_no == K_BACKLIGHT)
		apply_backlight();
	return 1;
}

void pedit_key(u16 k)
{
	const PARAM_UNIT code *p = param_by_no(pe_no);
	s32 base, lo, hi;
	u8 d;

	if (pe_no == K_PASSWORD && k != KY_PEDIT_PDEF)
		return;                                 /* 系统密码只读：只有返回键有用 */
	pv_limits(pe_no, &lo, &hi);
	switch (k)
	{
	case KY_PEDIT_PSTEP_M1:
	case KY_PEDIT_PSTEP_1:
		/* 长按连发：步距乘倍数，再按上下限截断 */
		ui_repeat_arm(k);
		base = pe_valid() ? pe_atoi() : pv_get(pe_no);
		base += (k == KY_PEDIT_PSTEP_1 ? 1 : -1) * (s32)(p ? p->v_step : 1) * ui_step_mul();
		pe_put(ui_clamp(base, lo, hi));
		break;
	case KY_PEDIT_KEY_BS:
		if (!pe_set)
			pe_len = 0;
		if (pe_len)
			pe_len--;
		pe_buf[pe_len] = 0;
		pe_set = 1;
		break;
	case KY_PEDIT_KEY_PM:
		/* 切换正负号：有 "-" 就去掉，没有就加在最前面 */
		if (!pe_set)
			pe_len = 0;
		if (pe_len && pe_buf[0] == '-')
		{
			for (d = 0; d < pe_len; d++)
				pe_buf[d] = pe_buf[d + 1];
			pe_len--;
		}
		else if (pe_len < 6)
		{
			for (d = pe_len + 1; d > 0; d--)
				pe_buf[d] = pe_buf[d - 1];
			pe_buf[0] = '-';
			pe_len++;
		}
		pe_buf[pe_len] = 0;
		pe_set = 1;
		break;
	case KY_PEDIT_PDEF:
		if (pe_no != K_PASSWORD && p)
			pe_put(p->v_df);
		break;
	case KY_PEDIT_PSAVE:
		/* 不让保存时 pe_save 已经弹了原因（如"请准备后再进行磨合"），不能再弹"已保存"盖掉它、也不返回
		 * （原来照样弹"已保存"并返回，看起来像改成功了，2026-10-14 用户发现；原型 psave 一直是留在本页） */
		if (pe_valid() && !pe_save(pe_atoi()))
			break;
		ui_toast(TS_SAVED);
		ui_back();
		break;
	default:
		/* 数字键 0~9：原型 key()——已有 5 位数字或当前是 "0" 就重新开始，否则接在后面 */
		if (k == KY_PEDIT_KEY_0)
			d = 0;
		else if (k >= KY_PEDIT_KEY_1 && k <= KY_PEDIT_KEY_9)
			d = (u8)(k - KY_PEDIT_KEY_1 + 1);
		else
			break;
		if (!pe_set)
			pe_len = 0;
		{
			u8 neg = (pe_len && pe_buf[0] == '-') ? 1 : 0;
			u8 digits = (u8)(pe_len - neg);
			if (digits >= 5 || (digits == 1 && pe_buf[neg] == '0'))
				pe_len = neg;
		}
		pe_buf[pe_len++] = (char)('0' + d);
		pe_buf[pe_len] = 0;
		pe_set = 1;
		break;
	}
}

void pedit_show(void)
{
	u8 th = ui_theme_idx(), bad = 0;
	s32 v, lo, hi;
	char b[8];

	/* 4 种背景：橘 / 蓝 × 普通 / 只读（K72） */
	page_switch(ui_page_no(PG_PEDIT, PG_PEDIT_N, (u8)(th + (pe_no == K_PASSWORD ? 2 : 0))));
	/* 标题 "K001" */
	b[0] = 'K';
	b[1] = (char)('0' + pe_no / 100 % 10);
	b[2] = (char)('0' + pe_no / 10 % 10);
	b[3] = (char)('0' + pe_no % 10);
	b[4] = 0;
	fd_str(FD_PEDIT_TITLE, 0, th ? GS_HDRB : GS_HDRO, b);
	/* 数值：还没输入显示当前值；输入了显示输入的字符串（空显示 0）
	 * 【超范围提示】输入的数大于上限或小于下限都马上提示（用户 2026-10-01 要求；
	 *   之前试过"正数小于下限先不提示"，用户要求小于下限也要提示）。保存时仍然按上下限截断。
	 * 【数字不变色】以前超范围换成红色字形（GS_PV86R），但字段控件的取值范围只有普通字形那一套，
	 *   红色字形序号超出范围，屏上数字直接不显示（用户看到"数值显示没了"）。现在一直用普通字形，只靠下面的提示行提醒 */
	pv_limits(pe_no, &lo, &hi);
	if (pe_set)
	{
		if (pe_valid())
		{
			v = pe_atoi();
			bad = (v < lo || v > hi) ? 1 : 0;
		}
		/* 输入缓冲在 xdata、常量字符串在 code，两种指针不能放进同一个三目运算，分开调用 */
		if (pe_len)
			fd_str(FD_PEDIT_VAL, 0, SET_DEF, pe_buf);
		else
			fd_str(FD_PEDIT_VAL, 0, SET_DEF, "0");
	}
	else
		fd_int(FD_PEDIT_VAL, 0, SET_DEF, pv_get(pe_no));
	vp_set(VP_PEDIT_BAD, (u16)(IC_PEDIT_BAD + th * 2 + bad));
}


/* ============================================================================
 * 密码（原型 pwd，原程序 vCodeOperate）
 * 输入 4 位数字，"确认"比对：二级参数用 K251（原程序 Flash 地址 250 的密码，默认 2014，东昂 1238），
 * 三级参数固定 2026（原型）。正确后换成参数列表，本次上电内不再问；错误清空重输并显示提示。
 * ============================================================================
 */
#if MACHINE_PK
#define PSW2_DEF    1238
#else
#define PSW2_DEF    2014
#endif
#define PSW3        2026

static u8 pw_lv = LV_P2;            /* 输对后进哪一级 */
static u8 pw_len = 0;
static u16 pw_val = 0;              /* 已输入的数字 */
static u8 pw_err = 0;
static u8 pw_ok2 = 0, pw_ok3 = 0;   /* 本次上电已经输对过 */

/* 菜单、故障页进二级 / 三级参数时用：已输对过就直接进列表，否则先进密码页 */
void pwd_goto(u8 lv)
{
	if ((lv == LV_P2 && pw_ok2) || (lv == LV_P3 && pw_ok3))
		ui_open(UI_PLIST, lv);
	else
		ui_open(UI_PWD, lv);
}

void pwd_enter(void)
{
	pw_lv = (u8)ui_arg;
	pw_len = 0;
	pw_val = 0;
	pw_err = 0;
}

void pwd_key(u16 k)
{
	u8 d;
	u16 psw;

	if (k == KY_PWD_PSWOK)
	{
		psw = vp_read(PARAM_VP(PSW_ADDR));
		if (psw == 0 || psw > 9999)
			psw = PSW2_DEF;
		if (pw_lv == LV_P3)
			psw = PSW3;
		if (pw_len == 4 && pw_val == psw)
		{
			if (pw_lv == LV_P3)
				pw_ok3 = 1;
			else
				pw_ok2 = 1;
			ui_replace(UI_PLIST, pw_lv);
		}
		else
		{
			pw_len = 0;
			pw_val = 0;
			pw_err = 1;
		}
		return;
	}
	if (k == KY_PWD_KEY_BS)
	{
		if (pw_len)
		{
			pw_len--;
			pw_val /= 10;
		}
		pw_err = 0;
		return;
	}
	if (k == KY_PWD_KEY_0)
		d = 0;
	else if (k >= KY_PWD_KEY_1 && k <= KY_PWD_KEY_9)
		d = (u8)(k - KY_PWD_KEY_1 + 1);
	else
		return;                                 /* "±" 在密码页没用 */
	if (pw_len < 4)
	{
		pw_val = (u16)(pw_val * 10 + d);
		pw_len++;
	}
	pw_err = 0;
}

void pwd_show(void)
{
	u8 th = ui_theme_idx();

	page_switch(ui_page_no(PG_PWD, PG_PWD_N, th));
	vp_set(VP_PWD_TITLE, (u16)(IC_PWD_TITLE + th * 2 + (pw_lv == LV_P3 ? 1 : 0)));
	vp_set(VP_PWD_DOTS, (u16)(IC_PWD_DOTS + th * 5 + pw_len));
	vp_set(VP_PWD_ERR, (u16)(IC_PWD_ERR + th * 2 + pw_err));
}


/* ============================================================================
 * 加固缝（原型 tack）
 * 前 / 后两块：开关（K244 / K245）+ 针数、X 间距、Y 间距（P111/113/115、P112/114/116）。
 * 开关切换后发 B2 P111 / P112（按开关门控：关着发 0，见 proto.c b2_value）。
 * 开关关着时这一块变淡，按 ± 只提示"请先开启…"。
 * 东昂：2026-09-28 原程序去掉了东昂的"长按开关前 / 后固缝"和"P+P6 / P+P7 固缝参数页"，
 *   用户 2026-10-04 定东昂仍保留本页和两个开关（原程序去掉开关后 K111/K112 永远发 0，是原程序的问题）。
 *   东昂针数范围是 0~4（通用 / 纽王 1~4），所以针数行的图放机型图标库，见 tack_show。
 * ============================================================================
 */
static const u8 code TK_NO[6] = { 111, 113, 115, 112, 114, 116 };   /* 6 行对应的参数 */

void tack_key(u16 k)
{
	u8 i;
	s8 dir;

	if (k == KY_TACK_TOG_TACKF || k == KY_TACK_TOG_TACKB)
	{
		u16 sw = (k == KY_TACK_TOG_TACKF) ? K_TACK_F : K_TACK_B;
		param_set(sw, param_get(sw) ? 0 : 1);
		ui_param_send(sw == K_TACK_F ? 111 : 112);
		return;
	}
	/* ± 键：KY_TACK_PAR_xxx_M1 / _1，按生成顺序找是哪一行 */
	switch (k)
	{
	case KY_TACK_PAR_111_M1: i = 0; dir = -1; break;
	case KY_TACK_PAR_111_1:  i = 0; dir = 1;  break;
	case KY_TACK_PAR_113_M1: i = 1; dir = -1; break;
	case KY_TACK_PAR_113_1:  i = 1; dir = 1;  break;
	case KY_TACK_PAR_115_M1: i = 2; dir = -1; break;
	case KY_TACK_PAR_115_1:  i = 2; dir = 1;  break;
	case KY_TACK_PAR_112_M1: i = 3; dir = -1; break;
	case KY_TACK_PAR_112_1:  i = 3; dir = 1;  break;
	case KY_TACK_PAR_114_M1: i = 4; dir = -1; break;
	case KY_TACK_PAR_114_1:  i = 4; dir = 1;  break;
	case KY_TACK_PAR_116_M1: i = 5; dir = -1; break;
	case KY_TACK_PAR_116_1:  i = 5; dir = 1;  break;
	default: return;
	}
	if (!param_get(i < 3 ? K_TACK_F : K_TACK_B))
	{
		ui_toast(i < 3 ? TS_TACKF_OFF : TS_TACKB_OFF);
		return;
	}
	step_send(k, TK_NO[i], dir);
}

/*
 * 显示加固缝页。r = 0~5 依次是 P111/113/115（前）、P112/114/116（后），和 TK_NO、数值字段的顺序一致。
 * 行图分两块区域（2026-10-04 拆开）：
 *   针数行 VP_TACK_CNT ×2（0 前 1 后）：机型图标库，东昂范围 0~4、通用 / 纽王 1~4，同一序号各机型内容不同；
 *     状态 = 底色 × 开关 × 前后（橘关 0~1、橘开 2~3、蓝关 4~5、蓝开 6~7）
 *   间距行 VP_TACK_ROW ×4（P113、P115、P114、P116）：界面图标库，三个机型共用；
 *     状态 = 底色 × 开关 × 行（橘关 0~3、橘开 4~7、蓝关 8~11、蓝开 12~15）
 */
void tack_show(void)
{
	u8 th = ui_theme_idx(), r, on, b, k;
	u8 onF = param_get(K_TACK_F) ? 1 : 0, onB = param_get(K_TACK_B) ? 1 : 0;

	page_switch(ui_page_no(PG_TACK, PG_TACK_N, th));
	vp_set(VP_TACK_SW + 0, (u16)(IC_TACK_SW + onF));
	vp_set(VP_TACK_SW + 1, (u16)(IC_TACK_SW + onB));
	for (r = 0; r < 6; r++)
	{
		b = (r < 3) ? 0 : 1;                /* 0 前加固缝块，1 后加固缝块 */
		k = (u8)(r - b * 3);                /* 块内第几行：0 针数，1 X 间距，2 Y 间距 */
		on = b ? onB : onF;
		if (k == 0)
			vp_set((u16)(VP_TACK_CNT + b), (u16)(IC_TACK_CNT + th * 4 + on * 2 + b));
		else
			vp_set((u16)(VP_TACK_ROW + b * 2 + k - 1), (u16)(IC_TACK_ROW + th * 8 + on * 4 + b * 2 + k - 1));
		fd_int(FD_TACK_VAL, r, on ? SET_DEF : GS_TK46D, param_get(TK_NO[r]));
	}
}


/* ============================================================================
 * 计件设置（原型 piece）
 * 计件减 / 清零 / 计件加：发 B2 P27 特殊值（减 0xFFFF、加 0xFFFE、清零 = P27 当前值），
 * 计件加要 P19 = 1（可加减），否则变灰、按了提示"当前设置只能减计件"。
 * 计件模式 P28 三选一；计件设定值 P27 点进参数修改；倍率 P29、加减方式 P19 用 ±。
 * 当前计件取主控 C2 报上来的计数值。
 * ============================================================================
 */
void piece_key(u16 k)
{
	switch (k)
	{
	case KY_PIECE_PC_M1:
		proto_piece_step(-1);
		break;
	case KY_PIECE_PC_1:
		if (!param_get(K_PIECE_UPDN))
			ui_toast(TS_PC_DEC_ONLY);
		else
			proto_piece_step(1);
		break;
	case KY_PIECE_PC_0:
		ui_param_send(K_PIECE_SET);             /* B2 发 P27 当前值 = 清零 */
		break;
	case KY_PIECE_PMODE_0:
	case KY_PIECE_PMODE_1:
	case KY_PIECE_PMODE_2:
		param_set(K_PIECE_MODE, k - KY_PIECE_PMODE_0);
		ui_param_send(K_PIECE_MODE);
		break;
	case KY_PIECE_PEDIT_27:
		ui_open(UI_PEDIT, K_PIECE_SET);
		break;
	case KY_PIECE_PAR_29_M1: step_send(k, K_PIECE_RATE, -1); break;
	case KY_PIECE_PAR_29_1:  step_send(k, K_PIECE_RATE, 1);  break;
	case KY_PIECE_PAR_19_M1: step_send(k, K_PIECE_UPDN, -1); break;
	case KY_PIECE_PAR_19_1:  step_send(k, K_PIECE_UPDN, 1);  break;
	default: break;
	}
}

void piece_show(void)
{
	u8 th = ui_theme_idx();
	u16 c = main_state.piece_cnt;
	char b[6];

	page_switch(ui_page_no(PG_PIECE, PG_PIECE_N, th));
	vp_set(VP_PIECE_PLUS, (u16)(IC_PIECE_PLUS + th * 2 + (param_get(K_PIECE_UPDN) ? 0 : 1)));
	vp_set(VP_PIECE_SEG, (u16)(IC_PIECE_SEG + th * 3 + (u8)ui_clamp(param_get(K_PIECE_MODE), 0, 2)));
	/* 当前计件 5 位补 0 */
	b[0] = (char)('0' + c / 10000 % 10);
	b[1] = (char)('0' + c / 1000 % 10);
	b[2] = (char)('0' + c / 100 % 10);
	b[3] = (char)('0' + c / 10 % 10);
	b[4] = (char)('0' + c % 10);
	b[5] = 0;
	fd_str(FD_PIECE_CNT, 0, SET_DEF, b);
	/* 目标：循环加（P28=1）从 0 数到设定值 P27，目标 = P27；循环减（P28=2）从 P27 减到 0，目标 = 0；
	 * 关闭（P28=0）照原型显示 P27（用户 2026-10-07 要求循环减显示 0，原型同步改） */
	fd_int(FD_PIECE_TGT, 0, SET_DEF, (param_get(K_PIECE_MODE) == 2) ? 0 : param_get(K_PIECE_SET));
	fd_int(FD_PIECE_SET, 0, SET_DEF, param_get(K_PIECE_SET));
	fd_int(FD_PIECE_VAL, 0, SET_DEF, param_get(K_PIECE_RATE));
	fd_int(FD_PIECE_VAL, 1, SET_DEF, param_get(K_PIECE_UPDN));
}


/* ============================================================================
 * 系统设置（原型 sys）
 * 语言 P20（1 中文 2 英文，只能选已经做了图的语言）、音量 P21、屏幕亮度 P24（立即生效）、
 * LED 亮度 P23、扫线 P55 开关；自动磨合：运行 P25 开关（开发 D0=1，关发 D0=0）、间隔 P26。
 * 磨合只有准备后才能打开（没准备时提示"请准备后再进行磨合"，2026-10-06 用户要求）。
 * 每次修改立即保存并下发 B2。
 * ============================================================================
 */
void sys_key(u16 k)
{
	/* 磨合中、主控运行中只能改磨合开关 P25 和间隔 P26，其他提示（用户 2026-10-07 定）。
	 * 在这里关了磨合、主控这次运行还没结束时也照"运行中"限制。返回键在 ui.c 统一处理，不受影响 */
	if ((home_aging() || home_running()) && k != KY_SYS_AGING && k != KY_SYS_PAR_26_M1 && k != KY_SYS_PAR_26_1)
	{
		ui_toast(home_aging() ? TS_AGING_BUSY : TS_RUN_BUSY);
		return;
	}
	switch (k)
	{
	case KY_SYS_PLANG_M1:
	case KY_SYS_PLANG_1:
		param_set(K_LANG, ui_clamp(param_get(K_LANG) + (k == KY_SYS_PLANG_1 ? 1 : -1), 1, LANG_AVAILABLE));
		ui_param_send(K_LANG);
		break;
	case KY_SYS_PAR_21_M1: step_send(k, K_VOLUME, -1);    break;
	case KY_SYS_PAR_21_1:  step_send(k, K_VOLUME, 1);     break;
	case KY_SYS_PAR_24_M1: step_send(k, K_BACKLIGHT, -1); break;
	case KY_SYS_PAR_24_1:  step_send(k, K_BACKLIGHT, 1);  break;
	case KY_SYS_PAR_23_M1: step_send(k, K_LED, -1);       break;
	case KY_SYS_PAR_23_1:  step_send(k, K_LED, 1);        break;
	case KY_SYS_PAR_26_M1: step_send(k, K_AGING_T, -1);   break;
	case KY_SYS_PAR_26_1:  step_send(k, K_AGING_T, 1);    break;
	case KY_SYS_TOG_SX:
		param_set(K_SX, param_get(K_SX) ? 0 : 1);
		ui_param_send(K_SX);
		break;
	case KY_SYS_AGING:
		/* 没准备时不能开磨合，提示"请准备后再进行磨合"；关闭不限制（2026-10-06 用户要求，原程序没有这个限制）。
		 * 磨合开着时在首页取消准备会一起把 P25 关掉，见 home.c 的 KEY_H_READY */
		if (!param_get(K_AGING) && !home_ready())
		{
			ui_toast(TS_AGING_UNREADY);
			break;
		}
		param_set(K_AGING, param_get(K_AGING) ? 0 : 1);
		ui_param_send(K_AGING);
		proto_send_mode(param_get(K_AGING) ? D0_MODE_AGING : D0_MODE_MAIN);
		break;
	default: break;
	}
}

void sys_show(void)
{
	u8 th = ui_theme_idx();

	page_switch(ui_page_no(PG_SYS, PG_SYS_N, th));
	vp_set(VP_SYS_LANG, (u16)(IC_SYS_LANG + (param_get(K_LANG) == 2 ? 1 : 0)));
	vp_set(VP_SYS_SW + 0, (u16)(IC_SYS_SW + (param_get(K_SX) ? 1 : 0)));
	vp_set(VP_SYS_SW + 1, (u16)(IC_SYS_SW + (param_get(K_AGING) ? 1 : 0)));
	fd_int(FD_SYS_VAL, 0, SET_DEF, param_get(K_LANG));
	fd_int(FD_SYS_VAL, 1, SET_DEF, param_get(K_VOLUME));
	fd_int(FD_SYS_VAL, 2, SET_DEF, param_get(K_BACKLIGHT));
	fd_int(FD_SYS_VAL, 3, SET_DEF, param_get(K_LED));
	fd_int(FD_SYS_VAL, 4, SET_DEF, param_get(K_AGING_T));
}
