#ifndef __TASK_H__
#define __TASK_H__
#include "sys.h"

/*
 * ============================================================================
 * task.h —— 任务调度器
 * ============================================================================
 * 两半配合：
 *   Time1ms_syscount()：在 1ms 定时器中断里执行，只计数，到周期就置标志
 *   task_scheduler()  ：在主循环里执行，看到标志就跑对应任务再清标志
 * 中断里只有加法和比较，耗时的业务都在主循环里跑。
 * 每个任务都要尽量短：任务耗时超过周期，标志会反复置位挤占别的任务。
 * ============================================================================
 */

#define TASK_PERIOD_10MS_TICKS      10
#define TASK_PERIOD_50MS_TICKS      50
#define TASK_PERIOD_200MS_TICKS     200
#define TASK_PERIOD_1S_TICKS        1000

/* 各周期触发标志。volatile：会被中断改，编译器每次都要重新读 */
extern volatile u8 Time10msFlag;
extern volatile u8 Time50msFlag;
extern volatile u8 Time200msFlag;
extern volatile u8 Time1sFlag;

/* 在 1ms 定时器中断里调用（sys.c 的 sys_timer2_isr） */
void Time1ms_syscount(void);

/* 在主循环里调用（main.c 的 while(1)） */
void task_scheduler(void);

/* 切换 DGUS 页面，page 为 DGUS 工程里的页号（见 vp_map.h 的 PAGE_xxx） */
void page_switch(u16 page);

#endif
