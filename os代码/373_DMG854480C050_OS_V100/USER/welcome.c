#include "welcome.h"
#include "vp.h"
#include "vp_map.h"
#include "task.h"
#include "home.h"

/*
 * ============================================================================
 * welcome.c —— 开机欢迎页
 * ============================================================================
 * 每帧停 0.5 秒（50ms × 10），4 帧放完或点屏幕后进首页。
 * 画面：上面缝纫机的针上 / 下交替，下面钮扣按 Z 字顺序一帧缝一段红线（原型 welcome）。
 * 4 帧所有语言共用（2026-10-01 用户定稿，画面里没有文字），页号 PAGE_WELCOME + 帧，不按 K20 换图。
 * ============================================================================
 */

#define FRAME_TICKS     10      /* 每帧多少个 50ms */

static u8  active = 0;
static u8  frame = 0;           /* 当前第几帧，0 起 */
static u8  ticks = 0;

static void finish(void)
{
	active = 0;
	vp_write(VP_KEY, KEY_NONE);
	home_enter();
}

void welcome_start(void)
{
	active = 1;
	frame = 0;
	ticks = 0;
	vp_write(VP_KEY, KEY_NONE);      /* 清掉上电时变量空间里可能的残留键码 */
	page_switch(PAGE_WELCOME);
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
	if (key == KEY_NONE)
		return;
	if (key == KEY_WELCOME_SKIP)
		finish();
	else
		vp_write(VP_KEY, KEY_NONE);  /* 别的键码不该在欢迎页出现，丢掉 */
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
		page_switch((u16)(PAGE_WELCOME + frame));
}
