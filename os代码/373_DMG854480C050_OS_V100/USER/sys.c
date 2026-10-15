#include "sys.h"
#include "task.h"

/*
 * ============================================================================
 * sys.c —— OS CPU（8051 核）底层：寄存器初始化、1ms 定时器、延时、DGUS 变量存储器读写
 * ============================================================================
 * T5L 芯片里有两个 8051 核：GUI 核跑迪文的 DGUS 系统（显示、触摸），OS 核跑本工程的程序。
 * 两个核通过"DGUS 变量存储器"（就是 DGUS 里的 VP 地址）交换数据，
 * 本文件的 sys_read_vp / sys_write_vp 就是 OS 核访问它的接口。
 *
 * 资料（注释里 [ASIC x.x] 指这份手册的章节）：
 *   [ASIC]      《迪文 T5L ASIC 应用开发指南》Ver1.1（迪文资料/迪文 T5L ASIC应用开发指南_V1.1.pdf）：
 *               3.1 初始化配置（上电必须初始化的 SFR 和推荐值）、3.2.2 DGUS 变量存储器、3.4 定时器、3.5 看门狗
 *   [应用指南]  迪文资料/T5L_DGUS2应用指南_V71.pdf：CPU 主频 206.4384MHz（CFG PLL 配置 0x00，11.0592MHz 晶体）
 *   [头文件]    USER/T5LOS8051.h：迪文给的寄存器地址定义
 * 本文件的初始化值和 [ASIC 3.1] 推荐值一致，只有 MUX_SEL 先写 0x00、串口在 uart_init 里再打开（见下）。
 * ============================================================================
 */


static idata u16 delay_tick = 0; //sys_delay_ms 用的倒计数，1ms 中断里减 1，减到 0 延时结束
static idata u16 tick_ms = 0;    //自由运行的毫秒计数，65535 后回绕，只用来算时间差

#if WDT_ENABLE
static void sys_wdt_init(void);  //看门狗初始化，定义在 sys_cpu_init 后面
#endif



/*
 * 核心寄存器初始化（上电第一件事，由 sys_init 调用）
 * [ASIC 3.1]："OS 8051 内核上电后，必须对下表中的特殊功能寄存器（SFR）进行正确的初始化"，
 * 本函数就是按那张表初始化，另外把中断全部关掉、看门狗关掉，后面各模块再按需要逐个打开
 * （定时器 2 在 sys_timer2_init，串口 2 在 uart_init）。
 * 参数 / 返回值：无
 */
void sys_cpu_init()
{
	EA = 0;           //中断总开关（IEN0.7）先关：初始化期间不能进中断，最后由 sys_timer2_init 打开
	RS0 = 0;          //PSW.3 / PSW.4 = 00：使用第 0 组工作寄存器 R0~R7（标准 8051，数据寄存器 0x00~0x07）
	RS1 = 0;

	CKCON = 0x00;     //[ASIC 3.1] CPU 运行在 1T 模式（单周期，主频 206.4384MHz）
	T2CON = 0x70;     //[ASIC 3.1] 配置扩展中断系统、定时器 2 工作在自动重装模式。位定义见 sys_timer2_init。
	                  //  这里 TR2(.0) = 0，定时器还不跑
	DPC = 0x00;       //[ASIC 3.1] MOVX 指令执行后 DPTR 不变（0x01 = 自动 +1，0x03 = 自动 -1）。
	                  //  手册原话"如果使用 C51 开发，必须配置为 0x00"：Keil C51 生成的代码默认 DPTR 不会自己变
	                  //  （注意：头文件 T5LOS8051.h 的注释把 -1 写成了 2，以手册的 0x03 为准）
	PAGESEL = 0x01;   //[ASIC 3.1] 64KB 代码空间
	D_PAGESEL = 0x02; //[ASIC 3.1] 32KB 片内数据 RAM，用 MOVX 访问，地址 0x8000~0xFFFF（Keil 的 xdata）
	MUX_SEL = 0x00;   //[ASIC 3.1] 外设引脚复用 + 看门狗控制，各位：
	                  //  .7 CAN 引出到 P0.2/P0.3   .6 UART2 引出到 P0.4/P0.5   .5 UART3 引出到 P0.6/P0.7
	                  //  .4~.2 保留   .1 看门狗 1=开 0=关   .0 写 1 喂狗一次（计数归零，默认溢出时间 1 秒）
	                  //  手册推荐值 0x60（UART2、UART3 引出）；这里先全写 0（引脚当 IO、看门狗关），
	                  //  串口在 uart_init 里用 MUX_SEL |= 0x60 打开
	RAMMODE = 0x00;   //[ASIC 3.1 / 3.2.2] DGUS 变量存储器访问接口：.7 请求占用 .6 APP_EN 启动一次读写
	                  //  .5 APP_RW 1=读 0=写  .4 APP_ACK 硬件应答 1=可以读写  .3~.0 DATA3~DATA0 字节写使能。
	                  //  写 0 = 不占用接口（手册："不占用时必须清零"），用的时候 sys_read_vp / sys_write_vp 再申请
	PORTDRV = 0x01;   //[ASIC 3.6] IO 口输出驱动能力：0x00=4mA 0x01=8mA（推荐值）0x02=16mA 0x03=32mA
	IEN0 = 0x00;      //中断使能 0（.7 EA 总开关 .5 ET2 定时器2 .4 ES0 串口2 .3 ET1 .2 EX1 .1 ET0 .0 EX0）：全关
	IEN1 = 0x00;      //中断使能 1（UART4 / UART5 收发、CAN）：全关，本工程不用
	IEN2 = 0x00;      //中断使能 2（[头文件] .0 = UART3，.7~.1 必须写 0）：全关
	IP0 = 0x00;       //中断优先级 0 / 1：全部用默认的最低级，不嵌套（硬件最多支持四级嵌套）
	IP1 = 0x00;

	WDT_OFF();      	//关闭看门狗（MUX_SEL.1 = 0）。上面 MUX_SEL = 0x00 已经关了，这里是明确再写一次；
	                  //[ASIC 3.5] 设溢出时间前必须先关

#if WDT_ENABLE
	sys_wdt_init();   //sys.h 里 WDT_ENABLE = 1 时：把溢出时间设成 WDT_TIMEOUT_S 秒并开启看门狗
#endif
}


#if WDT_ENABLE
/*
 * 看门狗初始化（sys.h 的 WDT_ENABLE = 1 时由 sys_cpu_init 调用）
 * 照 [ASIC 3.5] 的参考代码：
 *   1. 先关看门狗（调用前 sys_cpu_init 已经 WDT_OFF）
 *   2. 把溢出时间写进 OS 变量存储器地址 0xFF:001B（32 位，值 = 秒数 × CPU 主频）。
 *      这个地址在 OS 核自己的地址空间（ADR_H = 0xFF），不是 DGUS 的 VP 地址，
 *      所以不能用 sys_write_vp（它把 VP 地址除 2、ADR_H 固定 0），这里直接操作接口寄存器
 *   3. 开看门狗、喂一次狗
 * 上电时 EA 还是关着的（sys_timer2_init 才开），访问变量存储器接口不会被中断打断。
 * 参数 / 返回值：无
 */
static void sys_wdt_init(void)
{
	u32 cnt = WDT_TIMEOUT_CNT;   //溢出时间计数值（3 秒 = 0x24EB4000）

	ADR_H = 0xFF;                //地址 0xFF:001B：看门狗溢出时间
	ADR_M = 0x00;
	ADR_L = 0x1B;
	ADR_INC = 0x00;              //只写一个地址，不用自动增量
	RAMMODE = 0x8F;              //请求占用变量存储器接口、写模式、4 个字节都写
	while(APP_ACK==0);           //等硬件应答拿到控制权
	DATA3 = (u8)(cnt >> 24);     //高字节在 DATA3
	DATA2 = (u8)(cnt >> 16);
	DATA1 = (u8)(cnt >> 8);
	DATA0 = (u8)cnt;
	APP_EN = 1;                  //启动一次写
	while(APP_EN==1);            //等硬件写完自动清 0
	RAMMODE = 0x00;              //释放接口

	WDT_ON();                    //开启看门狗：从现在起 WDT_TIMEOUT_S 秒内必须喂狗，否则芯片复位
	WDT_RST();                   //先喂一次，从 0 开始计时
}
#endif


/*
 * 定时器 2 初始化：每 1ms 产生一次中断（sys_timer2_isr），整个程序的时间基准
 * 作用：1ms 中断里给 tick_ms 加 1、调 Time1ms_syscount() 推动任务调度（task.c 的 10ms / 50ms / 200ms 任务）、
 *       给串口接收计空闲时间，并给 sys_delay_ms 倒计数。
 * [ASIC 3.4]：T2 只能工作在 16 位自动重装模式；时钟可选 主频 / 12 或 主频 / 24；
 *       重装值 = 65536 - 定时间隔(us) × T2 时钟(MHz)。
 *       主频 206.4384MHz、选 /12（17.2032MHz），1ms → 65536 - 17203 = 48333 = 0xBCCD（手册原例，也就是 sys.h 的 T1MS），
 *       实际周期 17203 / 17.2032MHz = 1.0000116ms。
 * 参数 / 返回值：无
 */
void sys_timer2_init()
{
	T2CON = 0x70;     //[ASIC 3.4] T2 控制寄存器：.7 = 0 时钟取 主频/12（1 = 主频/24）；.6~.4 必须写 1；
	                  //  .3~.1 必须写 0；.0 = TR2 运行位，这里还是 0，最后再开
	TH2 = 0x00;       //当前计数值清 0。注意：第一次要从 0 数到溢出（65536 下，约 3.81ms）才进第一次中断，
	TL2 = 0x00;       //  之后每次溢出都自动从 TRL2 重装，才是准确的 1ms。只影响上电后第一个节拍，无所谓

	TRL2H = 0xBC;	//[ASIC 3.4] 重装值 0xBCCD（48333），每次溢出后计数从这里重新开始
	TRL2L = 0xCD;       

	IEN0 |= 0x20;	//IEN0.5 = ET2：允许定时器 2 中断（[ASIC 3.4] 入口 0x002B，Keil 中断号 5，即 sys_timer2_isr）
	TR2 = 0x01;     //T2CON.0 = TR2：定时器 2 开始计数
	EA = 1;         //IEN0.7：打开中断总开关。从这里开始 1ms 中断生效；
	                //  以后各模块只开自己的那一路（例如 uart_init 里的 ES0），不再动总开关
}


/*
 * 系统初始化：main() 里第一个调用，后面的模块都依赖它
 *   1. sys_cpu_init：按 [ASIC 3.1] 初始化 SFR（中断全关、串口和看门狗关、存储器映射）
 *   2. sys_timer2_init：开 1ms 定时器中断，并打开中断总开关 EA
 * 之后 store_init（读 Flash 参数）、proto_init（开串口 2 + 握手）等才能用 sys_delay_ms、sys_get_tick 和 VP 读写。
 * 参数 / 返回值：无
 */
void sys_init()
{
	sys_cpu_init();//核心寄存器初始化
	sys_timer2_init();//定时器2初始化
}


//软件大致延时,单位ms
//如果修改了优化等级,那么此函数内部的参数需要重新调试
void sys_delay_about_ms(u16 ms)
{
	u16 i,j;
	for(i=0;i<ms;i++)
			for(j=0;j<3000;j++);    
}


//软件大致延时,单位us
//如果修改了优化等级,那么此函数内部的参数需要重新调试
void sys_delay_about_us(u8 us)
{
	u8 i,j;
	for(i=0;i<us;i++)
			for(j=0;j<5;j++);    
}


//利用定时器2进行精确延时,单位ms
void sys_delay_ms(u16 ms)
{
	delay_tick = ms;
	while(delay_tick);
}


//读DGUS中的VP变量数据
//流程照 [ASIC 3.2.2]：设地址和增量 -> RAMMODE=0xAF（读）-> 等 APP_ACK=1 拿到控制权 -> 每次 APP_EN=1 读 4 字节 -> RAMMODE=0x00 释放。
//OS 核的变量存储器每个地址 32 位，对应 DGUS 的两个 VP（D3:D2 = 偶数地址那个字，D1:D0 = 奇数地址那个字），所以地址要除 2、奇数地址从 D1:D0 开始。
//手册要求：中断里也访问的话主程序读写时必须关中断。本工程只在主循环里访问（1ms 中断不碰 VP），所以不用关中断
//addr:就是直接传入DGUS中的地址
//buf:缓冲区
//len:读取的字数,一个字等于2个字节
void sys_read_vp(u16 addr,u8* buf,u16 len)
{   
	u8 i; 
	
	i = (u8)(addr&0x01);
	addr >>= 1;
	ADR_H = 0x00;
	ADR_M = (u8)(addr>>8);
	ADR_L = (u8)addr;
	ADR_INC = 0x01;
	RAMMODE = 0xAF;
	while(APP_ACK==0);
	while(len>0)
	{   
		APP_EN=1;
		while(APP_EN==1);
		if((i==0)&&(len>0))   
		{   
			*buf++ = DATA3;
			*buf++ = DATA2;                      
			i = 1;
			len--;	
		}
		if((i==1)&&(len>0))   
		{   
			*buf++ = DATA1;
			*buf++ = DATA0;                      
			i = 0;
			len--;	
		}
	}
	RAMMODE = 0x00;
}


//写DGUS中的VP变量数据
//流程同上，RAMMODE=0x8F（写，4 个字节都写）；只写半个 32 位地址时用 .3~.0 字节写使能：0x83 只写 D1:D0（奇数地址），0x8C 只写 D3:D2
//addr:就是直接传入DGUS中的地址
//buf:缓冲区
//len:被发送数据的字数,一个字等于2个字节
void sys_write_vp(u16 addr,u8* buf,u16 len)
{   
	u8 i;  
	
	i = (u8)(addr&0x01);
	addr >>= 1;
	ADR_H = 0x00;
	ADR_M = (u8)(addr>>8);
	ADR_L = (u8)addr;    
	ADR_INC = 0x01;
	RAMMODE = 0x8F;
	while(APP_ACK==0);
	//每次 APP_EN=1 之后都必须等硬件把它清 0 再继续，
	//否则硬件还在搬时就改 RAMMODE 或塞下一批数据，这次写入会丢失或写错
	if(i && len>0)
	{
		RAMMODE = 0x83;
		DATA1 = *buf++;
		DATA0 = *buf++;
		APP_EN = 1;
		while(APP_EN==1);
		len--;
	}
	RAMMODE = 0x8F;
	while(len>=2)
	{
		DATA3 = *buf++;
		DATA2 = *buf++;
		DATA1 = *buf++;
		DATA0 = *buf++;
		APP_EN = 1;
		while(APP_EN==1);
		len -= 2;
	}
	if(len)
	{
		RAMMODE = 0x8C;
		DATA3 = *buf++;
		DATA2 = *buf++;
		APP_EN = 1;
		while(APP_EN==1);
	}
	RAMMODE = 0x00;
}


//定时器2中断服务程序
void sys_timer2_isr()	interrupt 5
{
	TF2=0;//清除定时器2的中断标志位（[ASIC 3.4] T2 中断标志 IRCON.6 硬件不会自动清，不清会马上再次进中断）

	tick_ms++;//毫秒计数
	Time1ms_syscount();//任务调度节拍（同时给串口接收计空闲时间）

	//精准延时处理
	if(delay_tick)
		delay_tick--;
}





//读取毫秒计数，用于算时间差（超时、延时存盘等）
//16 位计数约 65 秒回绕一次，只能按 (u16)(现在 - 之前) 算差值，回绕时结果仍然正确
//tick_ms 是 16 位变量，8051 要两条指令才能读完，中间可能被 1ms 中断改掉，所以读的时候关中断
u16 sys_get_tick(void)
{
	u16 t;
	EA = 0;
	t = tick_ms;
	EA = 1;
	return t;
}
