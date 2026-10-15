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
