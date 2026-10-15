#include "task.h"
#include "store.h"
#include "uart.h"
#include "proto.h"
#include "vp_map.h"
#include "welcome.h"
#include "home.h"
#include "ui.h"

/*
 * ============================================================================
 * task.c —— 任务调度表
 * ============================================================================
 * 1ms 定时器中断里 Time1ms_syscount 计数，到周期置标志；
 * 主循环里 task_scheduler 看到标志就执行对应周期的任务。
 * 想知道某个功能多久执行一次，看这里。
 * 界面：10ms 读按键（欢迎页 / ui.c），50ms 刷新当前页、发 D1、检测故障。
 * ============================================================================
 */

volatile u8 Time10msFlag  = 0;
volatile u8 Time50msFlag  = 0;
volatile u8 Time200msFlag = 0;
volatile u8 Time1sFlag    = 0;


void task_scheduler(void)
{
	/* 喂狗：主循环每转一圈（main 里 while(1) 不停调本函数）喂一次。
	 * 任何一个任务卡住超过 WDT_TIMEOUT_S 秒，这里就喂不到，看门狗让芯片复位重启。
	 * sys.h 的 WDT_ENABLE = 0 时这一句什么都不做 */
	WDT_FEED();

	/* ---- 10ms：存盘计时 + 串口收发 ---- */
	if (Time10msFlag)
	{
		Time10msFlag = 0;

		/* 参数、花样改动后停手 1 秒写 Flash */
		store_tick();

		/* 收：主控应答完整了就校验，对了让队首出队 */
		proto_tick_recv();

		/* 发：队首命令组帧发出，没收到正确应答前一直是它；
		 * 等应答的同时判超时重发。收发都放 10ms，收到应答后
		 * 最快 10ms 下一条就发出去 */
		proto_tick_send();

		/* 读屏上按键（DGUS 按下写 VP_KEY）：欢迎页播放期间只归它处理，
		 * 之后交给页面管理 ui.c，由它分给首页或当前页面 */
		if (welcome_active())
			welcome_tick_10ms();
		else
			ui_tick_10ms();
	}

	/* ---- 50ms：界面刷新 ---- */
	if (Time50msFlag)
	{
		Time50msFlag = 0;

		/* 欢迎页计时换帧；之后由 ui.c 刷新当前页、发 D1、检测故障和计件报警 */
		if (welcome_active())
			welcome_tick_50ms();
		else
			ui_tick_50ms();
	}

	/* ---- 200ms：C2 状态轮询 ----
	 * 周期照原 GD32 程序 SysPop.c 的 vTimerFuncs（TIMER00_0S2 = 200ms），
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
 * 页号在 DGUS 工程里不存在时指令会被忽略，不会切页也不会死机
 */
void page_switch(u16 page)
{
	/* 上一次切到的页。各页面每 50ms 刷新时都会调一次，页没变就不再写系统变量，
	 * 省得 GUI 核反复重画同一页（切页时整屏重画会闪） */
	static u16 last = 0xFFFF;
	u8 b[4];

	if (page == last)
		return;
	last = page;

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

	/* 串口接收空闲计时：靠它判断"多久没收到新字节"即帧尾，
	 * 漏掉这一句 proto_tick_recv 永远等不到完整帧 */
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
