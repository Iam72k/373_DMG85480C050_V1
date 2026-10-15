#include "param.h"
#include "store.h"
#include "vp.h"

/*
 * ============================================================================
 * param.c —— 参数表的访问
 * ============================================================================
 * 一个字只能存 16 位：负数按补码存（-5 存成 0xFFFB），读的时候看 v_min
 * 是否为负来决定按有符号还是无符号还原（60000 要按无符号）。
 * ============================================================================
 */

/* 表的条数，0 表示还没数过。
 * 依赖启动文件把 XDATA 清零（STARTUP_M5.A51 的 XDATALEN 不能为 0），
 * 否则上电是垃圾值，循环会越过表尾把垃圾写进参数区。 */
static u16 total = 0;


u16 param_total(void)
{
	u16 i;

	if (total == 0)
	{
		for (i = 0; param_tbl[i].no != PARAM_END_NO; i++)
			;
		total = i;
	}
	return total;
}

const PARAM_UNIT code *param_at(u16 idx)
{
	if (idx >= param_total())
		return 0;
	return &param_tbl[idx];
}

/* 顺序查找，不用"编号减一"直接索引：表里有机型分支，编号与下标不保证对应 */
const PARAM_UNIT code *param_by_no(u16 no)
{
	u16 i, n = param_total();

	/* 快速路径：现在的表是按编号 1~270 顺序排的，第 no - 1 条就是编号 no，先直接看一眼，对上就不用查。
	 * 为什么要加：param_get / param_set 都要先查表，首页、参数列表等每 50ms 刷新要调几十次，
	 * 每次从头顺序比较最多 270 条，8051 上很费时间（2026-10-14 代码审查后加）。
	 * 对不上（以后表里插了行、顺序变了）就走下面原来的顺序查找，结果一样 */
	if (no >= 1 && no <= n && param_tbl[no - 1].no == no)
		return &param_tbl[no - 1];

	for (i = 0; i < n; i++)
	{
		if (param_tbl[i].no == no)
			return &param_tbl[i];
	}
	return 0;
}

s32 param_get(u16 no)
{
	const PARAM_UNIT code *p = param_by_no(no);
	u16 raw;

	if (!p)
		return 0;

	raw = vp_read(PARAM_VP(p->paddr));
	if (p->v_min < 0)
		return (s32)(s16)raw;
	return (s32)raw;
}

void param_set(u16 no, s32 v)
{
	const PARAM_UNIT code *p = param_by_no(no);

	if (!p)
		return;

	if (v < (s32)p->v_min)
		v = (s32)p->v_min;
	if (v > (s32)p->v_max)
		v = (s32)p->v_max;

	vp_write(PARAM_VP(p->paddr), (u16)v);
	store_mark_dirty();
}

/*
 * 按步距加减：新值 = 当前值 + dir × 步距，再由 param_set 按上下限截断
 *   dir  带符号的倍数：±1 普通按一下；长按加减键时是 ±2 / ±5 / ±10（ui_step_mul），
 *        所以步幅变大后最后一下也只会停在上限 / 下限，不会越界
 */
void param_step(u16 no, s8 dir)
{
	const PARAM_UNIT code *p = param_by_no(no);

	if (!p)
		return;
	param_set(no, param_get(no) + (s32)dir * (s32)p->v_step);
}

/* RESERVED 的参数也照样填，它们的位置要保存，以后启用时不用改布局 */
void param_load_defaults(void)
{
	u16 i, n = param_total();

	for (i = 0; i < n; i++)
		vp_write(PARAM_VP(param_tbl[i].paddr), (u16)param_tbl[i].v_df);
}

static u8 visible(u16 idx, u8 level)
{
	return (param_tbl[idx].enable == VALID) && (param_tbl[idx].level == level);
}

u16 param_next_visible(u16 idx, u8 level, s8 dir)
{
	u16 n = param_total();
	u16 i = idx;

	if (n == 0)
		return idx;

	for (;;)
	{
		if (dir > 0)
		{
			if (i + 1 >= n)
				return idx;
			i++;
		}
		else
		{
			if (i == 0)
				return idx;
			i--;
		}
		if (visible(i, level))
			return i;
	}
}

u16 param_first_visible(u8 level)
{
	u16 i, n = param_total();

	for (i = 0; i < n; i++)
	{
		if (visible(i, level))
			return i;
	}
	return 0;
}
