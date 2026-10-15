#ifndef __PARAM_H__
#define __PARAM_H__
#include "sys.h"
#include "store.h"

/*
 * ============================================================================
 * param.h —— 参数表
 * ============================================================================
 * 全部 270 个参数（编号 1~270，存储地址 0~269），表在 param_table.c，
 * 来自 readme.txt 里整理的 csAdv_Param_Null_def，三个机型用 MACHINE_PK /
 * MACHINE_NW 分支区分（见 machine.h）。
 *
 * 表只描述参数（范围、步距、默认值），当前值存在 store 数据块的参数区，
 * 编号 n 的值在参数区第 paddr 个字，paddr 取表里的字段，不要用编号推算。
 * 中英文名称不放进程序（以注释保留在表里）：参数列表每行的名称、范围是从原型渲染的行图（机型图标库）。
 * ============================================================================
 */

/* 是否有效：RESERVED 照样存储，只是不在参数页显示 */
#define RESERVED      0
#define VALID         1

/* 权限等级 */
#define PAR_LEVEL_0   0     /* 一级参数（操作员）            */
#define PAR_LEVEL_1   1     /* 二级参数（技术员，需密码）    */
#define PAR_LEVEL_2   2     /* 内部数据，不显示              */

/*
 * 借用参数区末尾位置的内部数据（编号 251~270），沿用原程序的安排。
 * 当前花样号存在 PATT_INDEX_ADDR（地址 254 = VP 0x3100）。
 */
#define PSW_ADDR          250   /* 二级密码                  */
#define VERIFY_ADDR1      252   /* 校验码高字节              */
#define VERIFY_ADDR2      253   /* 校验码低字节              */
#define PATT_INDEX_ADDR   254   /* 当前花样号                */
#define TRYTIME_L_ADDR    256   /* 试用计时低字节            */
#define TRYTIME_H_ADDR    257   /* 试用计时高字节            */
#define EVALPSW1_H_ADDR   258   /* 试用解锁密码高字节        */
#define EVALPSW1_L_ADDR   259   /* 试用解锁密码低字节        */
#define SPD_SCALE_ADDR    261   /* 速度比例                  */
#define CNTDX_L_ADDR      263   /* 底线计数低字节            */
#define CNTDX_H_ADDR      264   /* 底线计数高字节            */
#define CNTPIECE_L_ADDR   265   /* 计件目标低字节            */
#define CNTPIECE_H_ADDR   266   /* 计件目标高字节            */
#define PIECE_COUNT_L     268   /* 计件数低字节              */
#define PIECE_COUNT_H     269   /* 计件数高字节              */

/* 主控能收的参数号上限：原程序 B1 / B3 只打包前 250 个（PAR_ADV_DEF_SIZE 160 + PAR_DATAB3_SEZE 90），
 * K251~K270 是面板内部数据，在三级参数里改了只存面板、不发 B2（ui_param_send 里拦住，用户 2026-10-04 定） */
#define PARAM_SEND_MAX    250

/* 校验码 = 面板软件版本号，写在参数区给主控看，沿用原程序机制 */
#define VERIFY_CODE       HMI_VERSION
#define VERIFY_CODE1      (VERIFY_CODE / 256)
#define VERIFY_CODE2      (VERIFY_CODE % 256)

/* 参数存储地址 -> VP 地址。例：PARAM_VP(0) = 0x3002（K1），PARAM_VP(254) = 0x3100（花样号） */
#define PARAM_VP(paddr)   store_addr((u16)(STORE_OFS_PARAM + (paddr)))

/* 表结束标识：编号 0x10F，不占存储 */
#define PARAM_END_NO      0x10F

/*
 * 一条参数的描述，全部放程序存储区（code），不占 RAM。
 *   v_min 最小到 -9999 用 s16；v_max 最大 60000 用 u16；
 *   v_df  既有 -5 又有 60000，用 s32。
 */
typedef struct
{
	u16 no;        /* 参数编号 1~270              */
	u8  enable;    /* VALID / RESERVED            */
	u8  level;     /* PAR_LEVEL_0 / 1 / 2         */
	u16 paddr;     /* 存储地址 0~269              */
	s16 v_min;
	u16 v_max;
	u16 v_step;
	s32 v_df;      /* 出厂默认值                  */
} PARAM_UNIT;

extern const PARAM_UNIT code param_tbl[];

/* ---------------- 对外函数 ---------------- */

u16  param_total(void);                         /* 表里条数（不含结束标识）            */
const PARAM_UNIT code *param_at(u16 idx);       /* 按表中顺序取，越界返回 0            */
const PARAM_UNIT code *param_by_no(u16 no);     /* 按编号查，找不到返回 0              */

s32  param_get(u16 no);                         /* 读当前值（按 v_min 正负还原符号）   */
void param_set(u16 no, s32 v);                  /* 写当前值，自动限幅、自动标记存盘    */
void param_step(u16 no, s8 dir);                /* 当前值 + dir × 步距（dir 带倍数），自动限幅 */

void param_load_defaults(void);                 /* 参数区全部填出厂默认值（不写 Flash）*/

/* 参数页翻页：下一个 / 上一个可见参数（VALID 且等级等于 level，与原程序一致：
 * 一级页只显示一级参数，二级页只显示二级参数），到头停住 */
u16  param_next_visible(u16 idx, u8 level, s8 dir);
u16  param_first_visible(u8 level);

#endif
