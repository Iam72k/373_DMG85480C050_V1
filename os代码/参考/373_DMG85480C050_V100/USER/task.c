#include "task.h"
#include "store.h"
#include "uart.h"
#include "proto.h"
#include "vp_map.h"
#include "home.h"
#include "welcome.h"

/*
 * ============================================================================
 * task.c —— 任务调度表
 * ============================================================================
 * 想知道某个功能多久执行一次，看这里。
 * 按键、界面刷新等以后加功能时往对应周期里填。
 * ============================================================================
 */

volatile u8 Time10msFlag  = 0;
volatile u8 Time50msFlag  = 0;
volatile u8 Time200msFlag = 0;
volatile u8 Time1sFlag    = 0;


void task_scheduler(void)
{
	/* ---- 10ms：存盘计时 + 串口收发 ---- */
	if (Time10msFlag)
	{
		Time10msFlag = 0;

		/* 参数、花样改动后停手 1 秒写 Flash */
		store_tick();

		/* 收：主控应答收全了就校验，对了才让队首命令出队 */
		proto_tick_recv();

		/* 发：队首命令组帧发出。收到正确应答前一直留在队首，
		 * 所以这里同时承担超时重发。收发都放 10ms，收到应答后
		 * 最多 10ms 下一条就发出去 */
		proto_tick_send();

		/* 屏上按键：DGUS 按下写 VP_KEY，这里读出来处理。欢迎页播放期间由它接管 */
		if (welcome_active())
			welcome_tick_10ms();
		else
			home_tick_10ms();
	}

	/* ---- 50ms：界面刷新 ----
	 * 欢迎页：计时换帧，放完进首页。
	 * 首页：提示条计时、按准备状态切页、把花样 / 参数 / 计件写进各显示变量 */
	if (Time50msFlag)
	{
		Time50msFlag = 0;
		if (welcome_active())
			welcome_tick_50ms();
		else
			home_tick_50ms();
	}

	/* ---- 200ms：C2 状态轮询 ----
	 * 周期照原 GD32 程序 SysPop.c 的 vTimerFuncs（TIMER00_0S2 = 200ms）。
	 * 握手完成、队列空闲时才排 C2 */
	if (Time200msFlag)
	{
		Time200msFlag = 0;
		proto_tick_poll();
	}

	/* ---- 1s：预留 ---- */
	if (Time1sFlag)
	{
		Time1sFlag = 0;
	}
}


/*
 * 切换 DGUS 页面
 * 往系统变量 0x0084（PIC_Set）写 4 字节：5A 01 <页号高> <页号低>
 *   0x5A：启动一次页面处理，GUI 核处理完自动清 0
 *   0x01：处理模式，01 = 切换页面
 * 页号在 DGUS 工程里不存在时指令会被忽略，不切页也不报错。
 */
void page_switch(u16 page)
{
	u8 b[4];

	b[0] = 0x5A;
	b[1] = 0x01;
	b[2] = (u8)(page >> 8);
	b[3] = (u8)page;
	sys_write_vp(VP_SYS_PAGE_CTRL, b, 2);   /* 4 字节 = 2 个字 */
}


/*
 * 1ms 中断里调用，只做计数，保证中断耗时极短
 */
void Time1ms_syscount(void)
{
	static u8  count10ms  = 0;
	static u8  count50ms  = 0;
	static u8  count200ms = 0;
	static u16 count1s    = 0;

	/* 串口接收空闲计时：串口是字节流，靠"多久没收到新字节"判帧尾，
	 * 漏掉这一行 proto_tick_recv 永远等不到完整帧 */
	uart_tick_1ms();

	if (++count10ms >= TASK_PERIOD_10MS_TICKS)
	{
		count10ms = 0;
		Time10msFlag = 1;
	}
	if (++count50ms >= TASK_PERIOD_50MS_TICKS)
	{
		count50ms = 0;
		Time50msFlag = 1;
	}
	if (++count200ms >= TASK_PERIOD_200MS_TICKS)
	{
		count200ms = 0;
		Time200msFlag = 1;
	}
	if (++count1s >= TASK_PERIOD_1S_TICKS)
	{
		count1s = 0;
		Time1sFlag = 1;
	}
}
