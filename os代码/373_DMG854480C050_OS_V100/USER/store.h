#ifndef __STORE_H__
#define __STORE_H__
#include "sys.h"

/*
 * ============================================================================
 * store.h —— 参数与花样的掉电保存
 * ============================================================================
 * 【为什么不能直接写 Flash】
 * T5L 的 OS 核没有访问 Flash 的指令，只有 GUI 核能操作 Flash。保存分三步：
 *   1. 数据放在变量空间一块连续区域里（VP_STORE_BASE 起）
 *   2. 往系统变量 0x0008 写命令，请 GUI 核把这块区域搬进 Flash
 *   3. 等 GUI 核把命令首字节清 0，表示搬完
 * 读取反过来，请 GUI 核把 Flash 搬回变量空间。
 *
 * 【整块读写】
 * 不管改了哪一项，都整块写入，不会出现"只更新一半"的不一致。
 *
 * 【Flash 寿命】
 * Flash 约可擦写 10 万次，所以改动后先打"脏"标记，停手 1 秒后才写一次。
 *
 * 【存在哪】
 * 片内 Nor Flash 数据库 LIB ID 0（Flash 字地址 0 起），每个 ID 2K 字，只用一个。
 * DGUS 生成的 DWIN_SET 里的 120.lib 占 ID 120，不冲突。
 * ============================================================================
 */

/*
 * ---------------- 数据块布局（共 618 字）----------------
 *   偏移   字数   VP 地址            内容
 *   0      1      0x3000             魔数 0xAA55
 *   1      1      0x3001             版本字 STORE_VERSION（高字节机型、低字节布局版本号）
 *   2      270    0x3002 ~ 0x310F    参数区（编号 1~270，存储地址 0~269）
 *   272    345    0x3110 ~ 0x3268    花样区（23 个花样 × 15 字）
 *   617    1      0x3269             校验和（第 0 ~ 616 字相加）
 *
 * 迪文 Flash 命令要求 VP 地址、Flash 地址、长度都是偶数（硬件一次搬 2 个字），
 * 618 是偶数；版本号那一个字顺便让参数区落在偶地址上。
 *
 * 当前花样号不单独占位置，存在参数 K255（存储地址 254 = 0x3100），
 * 用 PARAM_VP(PATT_INDEX_ADDR) 访问，见 param.h。
 */
#define STORE_OFS_MAGIC    0
#define STORE_OFS_VER      1
#define STORE_OFS_PARAM    2
#define PARAM_COUNT        270                                /* 编号 1~270，地址 0~269 */
#define STORE_OFS_PATT     (STORE_OFS_PARAM + PARAM_COUNT)    /* 272 */
#define PATT_COUNT         23                                 /* 花样槽位数，与原程序、A1 报文一致 */
#define PATT_WORDS         15                                 /* 每个花样 15 个字 */
#define PATT_AREA_WORDS    (PATT_COUNT * PATT_WORDS)          /* 345 */
#define STORE_OFS_SUM      (STORE_OFS_PATT + PATT_AREA_WORDS) /* 617 */
#define STORE_WORDS        (STORE_OFS_SUM + 1)                /* 618 */

#define STORE_MAGIC        0xAA55

/* 布局版本号。改了上面的布局、或参数/花样默认值需要强制重建时加 1，
 * 老数据版本对不上就会自动用当前默认值重建，不会按新布局误读旧数据。 */
#define STORE_LAYOUT_VER   1

/*
 * 存在偏移 1 的版本字 = 高字节机型 + 低字节布局版本号（通用 0x0001、东昂 0x0101、纽王 0x0201）。
 * 【为什么带机型】同一块屏换烧别的机型程序时，参数区和花样区还是上一个机型存的数据，
 *   版本字只有布局版本号时会判为有效、照用不误：2026-10-04 东昂上屏，二级密码 1238 进不去、
 *   2014 才进去——K251 还是之前烧的通用机型的 2014（其他东昂默认值 K71、K111/K112、花样缩放等也一样）。
 *   带上机型后换机型版本字对不上，store_init 自动按新机型的默认值重建（参数 + 花样全部恢复）。
 *   原程序用校验码 VERIFY_CODE（K253 / K254，各机型各版本不同）做同样的事，移植时漏了比对。
 * 通用机型高字节是 0，版本字和改之前一样还是 1，已经在用的通用机型屏升级后数据不会被清掉。
 */
#define STORE_VERSION      ((u16)(((u16)(MACHINE_X - ID_373) << 8) | STORE_LAYOUT_VER))

/*
 * ---------------- 一个花样 15 个字的含义 ----------------
 * 顺序照搬原 GD32 程序，将来原样打包进 A1 报文发给主控，不能乱。
 */
#define PW_NO       0    /* 钉扣花型编号                    */
#define PW_SPEED    1    /* 速度 rpm                        */
#define PW_STITCH   2    /* 针数                            */
#define PW_XNUM     3    /* X 原点位置                      */
#define PW_YNUM     4    /* Y 原点位置                      */
#define PW_XZOOM    5    /* X 缩放，单位 0.01，240 = 2.4    */
#define PW_YZOOM    6    /* Y 缩放                          */
#define PW_XCOMP1   7    /* X 轴补偿 1                      */
#define PW_YCOMP1   8    /* Y 轴补偿 1                      */
#define PW_XCOMP2   9    /* X 轴补偿 2                      */
#define PW_YCOMP2   10   /* Y 轴补偿 2                      */
                         /* 11 ~ 14 预留                    */

/* ---------------- 对外函数 ---------------- */

/* 块内偏移 -> VP 地址 */
u16  store_addr(u16 ofs);

/* 花样 no（1 起）字段 word（PW_xxx）的 VP 地址 */
u16  store_patt_addr(u8 no, u8 word);

/* 读写花样字段。值按 16 位存，补偿、原点可能为负，调用方按需转 s16 */
u16  store_patt_get(u8 no, u8 word);
void store_patt_set(u8 no, u8 word, u16 v);   /* 自动标记需要存盘 */

/* 开机初始化：读 Flash；魔数、版本、校验和任一不对就填默认值并立即保存。
 * 返回 1 = 用的是 Flash 里的数据，0 = 用了出厂默认值 */
u8   store_init(void);

/* 整块填成出厂默认值（只改变量空间，不写 Flash） */
void store_defaults(void);

/* 标记"数据改动了"，停手 1 秒后由 store_tick 写入 */
void store_mark_dirty(void);

/* 主循环里反复调用，到时间就写 Flash */
void store_tick(void);

/* 立即写 Flash，不等 1 秒。返回 1 成功，0 超时 */
u8   store_save_now(void);

/* 立即从 Flash 读回变量空间。返回 1 成功，0 超时 */
u8   store_load_now(void);

#endif
