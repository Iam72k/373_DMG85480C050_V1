#include "welcome.h"
#include "vp.h"
#include "vp_map.h"
#include "task.h"
#include "home.h"

/*
 * ============================================================================
 * welcome.c —— 开机欢迎页
 * ============================================================================
 * 每帧停 0.5 秒（50ms × 10），4 帧放完进首页。时长由用户 2026-09-28 确定。
 * ============================================================================
 */

#define FRAME_TICKS     10      /* 每帧多少个 50ms */

static u8 active = 0;
static u8 frame = 0;            /* 当前第几帧，0 起 */
static u8 ticks = 0;

/* 第一帧的页号：按当前语言选中文或英文那套 */
static u16 first_page(void)
{
	return (ui_lang() == LANG_EN) ? PAGE_WELCOME_EN : PAGE_WELCOME_ZH;
}

static void finish(void)
{
	active = 0;
	vp_write(VP_KEY, 0);
	home_enter();
}

void welcome_start(void)
{
	active = 1;
	frame = 0;
	ticks = 0;
	vp_write(VP_KEY, 0);
	page_switch(first_page());
}

u8 welcome_active(void)
{
	return active;
}

void welcome_tick_10ms(void)
{
	u16 key;

	if (!active)
		return;
	key = vp_read(VP_KEY);
	if (key == 0)
		return;
	if (key == KEY_WELCOME_SKIP)
		finish();
	else
		vp_write(VP_KEY, 0);        /* 欢迎页上只有跳过键，其他键码不应出现，清掉 */
}

void welcome_tick_50ms(void)
{
	if (!active)
		return;
	if (++ticks < FRAME_TICKS)
		return;
	ticks = 0;
	if (++frame >= WELCOME_FRAMES)
		finish();
	else
		page_switch((u16)(first_page() + frame));
}
