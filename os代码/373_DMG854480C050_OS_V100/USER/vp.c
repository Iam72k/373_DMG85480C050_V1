#include "vp.h"

/* 读一个字：b[0] 是高字节，b[1] 是低字节 */
u16 vp_read(u16 addr)
{
	u8 b[2];
	sys_read_vp(addr, b, 1);
	return ((u16)b[0] << 8) | b[1];
}

/* 写一个字 */
void vp_write(u16 addr, u16 v)
{
	u8 b[2];
	b[0] = (u8)(v >> 8);
	b[1] = (u8)v;
	sys_write_vp(addr, b, 1);
}

/*
 * 只在值变了时才写（各页面 50ms 周期刷新显示用）
 * 参数 addr：VP 地址；v：要显示的值。先读回 VP 现在的值，一样就不写。
 * 为什么：CLAUDE.md 规定"周期刷新的 VP 都要内容没变不写"——每 50ms 把几十个图标 VP 原样重写一遍，
 * 会一直占用变量存储器接口、和 GUI 核抢；以前反复重写出过数字闪烁 / 显示错乱（字段那部分由 ui.c 的 fd_str 自己比较）。
 * 值变了的时候和 vp_write 完全一样（直接写最终值），所以显示行为不变。2026-10-14 代码审查后改。
 */
void vp_set(u16 addr, u16 v)
{
	if (vp_read(addr) != v)
		vp_write(addr, v);
}
