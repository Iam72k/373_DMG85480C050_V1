#include "sys.h"
#include "store.h"
#include "param.h"
#include "proto.h"
#include "task.h"
#include "welcome.h"
#include "home.h"
#include "ui.h"


void main(void)
{
	sys_init();//系统初始化（CPU 寄存器 + 1ms 定时器），必须第一个调用

	//参数与花样上电加载：
	//Flash 里有合法数据（魔数、版本、校验和都对）就直接用；
	//没有就从默认表 param_tbl / patt_def 装入，并立即写入 Flash 供下次开机使用
	store_init();

	//上电把自动磨合 P25 清成 0（照原程序 FlashApi.c 读参数后 u32gE2PROMBuffer[P25_NO] = 0）：
	//磨合不跨断电保留，开关显示和主控（握手发 D0=0 主界面）一致。只在不是 0 时才写，免得每次上电都写 Flash。
	//必须在 proto_init 之前：握手的 B1 整包要带上 P25 = 0
	if (param_get(25))
		param_set(25, 0);

	//串口与主控通讯：开串口，并把开机握手命令排进发送队列
	//（B1 -> B2 P111 -> B2 P112 -> A1 -> D0 主界面，共 5 条；主控收到后自己回初始位置）。
	//必须在 store_init 之后：B1 和 A1 要读参数、花样的当前值
	proto_init();

	//首页状态初始化：上电是准备前。D1 禁止运行不在这里发，欢迎页放完后由 ui.c 按页面颜色发，而且要等寻找初始位置有了结果（C2 报 04 在初始位置，或收到 D0 应答 2 秒后新的 C2 还是 0、或报了故障）才真正发出（proto.c home_pos_check）。
	//不切页，欢迎页放完再进首页
	home_init();

	//页面管理初始化：页面栈里只有首页。欢迎页放完由 home_enter 进首页
	ui_init();

	//开机欢迎页：4 帧各 0.5 秒（所有语言共用一套），放完或点屏幕结束。
	//放在最后：前面的初始化都做完再开始计时放帧（欢迎页不分语言，不读 K20）
	welcome_start();

	while(1)
	{
		//所有业务按周期分派：10ms 存盘计时、串口收发，200ms 发 C2 轮询
		task_scheduler();
	}
}
