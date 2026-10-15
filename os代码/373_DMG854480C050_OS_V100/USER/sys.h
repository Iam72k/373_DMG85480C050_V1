#ifndef __SYS_H__
#define __SYS_H__
#include "t5los8051.h"
#include "machine.h"

//类型重定义
typedef unsigned char   u8;
typedef unsigned short  u16;
typedef unsigned long   u32;
typedef signed char     s8;
typedef signed short    s16;
typedef signed long     s32;

//看门狗宏定义（《迪文 T5L ASIC 应用开发指南》3.1 / 3.5：MUX_SEL.1 = 看门狗开关，MUX_SEL.0 写 1 = 喂狗一次）
#define	WDT_ON()				MUX_SEL|=0x02		//开启看门狗
#define	WDT_OFF()				MUX_SEL&=0xFD		//关闭看门狗
#define	WDT_RST()				MUX_SEL|=0x01		//喂狗（计数归零）

//系统主频和1ms定时数值定义
#define FOSC     				206438400UL
#define T1MS    				(65536-FOSC/12/1000)

/*
 * 看门狗开关（用户 2026-10-01 要求加，原 GD 程序没有用看门狗）
 *   WDT_ENABLE   1 = 开启看门狗：程序卡死超过 WDT_TIMEOUT_S 秒没喂狗，芯片自动复位重启
 *                0 = 关闭（用 Keil 断点调试时要关掉，不然停在断点上超时就复位）
 *   WDT_TIMEOUT_S 溢出时间（秒）。必须比程序里最长的一次等待长：store.c 等 GUI 核写 Flash 最长 2 秒
 *                （那个循环里也喂狗，这里再留余量），所以取 3 秒。手册默认是 1 秒
 *   WDT_TIMEOUT_CNT 写进溢出时间寄存器的值 = 秒数 × CPU 主频（手册 3.5："WDT 复位时间 = 设置值 / CPU 主频"），
 *                3 秒 = 619315200 = 0x24EB4000；32 位最多约 20 秒
 * 喂狗：主循环 task_scheduler 每转一圈、store.c 等 Flash 的循环里各喂一次（WDT_FEED）。
 *       不能在 1ms 定时器中断里喂：主循环卡死时中断照样在跑，看门狗就失去作用了。
 */
#define WDT_ENABLE				1
#define WDT_TIMEOUT_S			3
#define WDT_TIMEOUT_CNT			(FOSC * WDT_TIMEOUT_S)

#if WDT_ENABLE
#define	WDT_FEED()				WDT_RST()			//喂狗（看门狗开着时）
#else
#define	WDT_FEED()									//看门狗关着时什么都不做
#endif

 


//函数申明
void sys_init(void);
void sys_delay_about_ms(u16 ms);
void sys_delay_about_us(u8 us);
void sys_delay_ms(u16 ms);
void sys_read_vp(u16 addr,u8* buf,u16 len);
void sys_write_vp(u16 addr,u8* buf,u16 len);
u16  sys_get_tick(void);

#endif


