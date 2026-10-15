#include "sys.h"
#include "store.h"
#include "proto.h"
#include "task.h"
#include "home.h"
#include "welcome.h"


void main(void)
{
	sys_init();//系统初始化（CPU 寄存器 + 1ms 定时器），必须第一个调用

	//参数与花样上电加载：
	//Flash 里有合法数据（魔数、版本、校验和都对）就直接用；
	//没有就从默认表 param_tbl / patt_def 装入，并立即写入 Flash 供下次开机使用
	store_init();

	//串口与主控通讯：开串口，并把开机握手命令排进发送队列
	//（B1 -> B2 P111 -> B2 P112 -> A1 -> D0 主界面）。
	//必须在 store_init 之后：B1 和 A1 要读参数、花样的当前值
	proto_init();

	//首页状态初始化：上电是准备前（D1 禁止运行）。必须在 proto_init 之后：要往发送队列里排 D1
	home_init();

	//开机欢迎页：4 帧各 0.5 秒（按 K20 放中文或英文那套），放完或点屏幕进首页
	welcome_start();

	while(1)
	{
		//所有业务按周期分派：10ms 存盘计时、串口收发、读屏上按键，
		//50ms 刷新界面，200ms 发 C2 轮询
		task_scheduler();
	}
}
