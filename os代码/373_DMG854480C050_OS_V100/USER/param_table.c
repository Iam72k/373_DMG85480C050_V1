#include "param.h"

/*
 * ============================================================================
 * param_table.c —— 参数表数据
 * ============================================================================
 * 由 os代码/参考/373_DMG85480C050_V100/readme.txt 中的 csAdv_Param_Null_def 转换而来，
 * 只保留存储需要的 8 个字段，中文名称放在行尾注释里。
 * 列：编号 有效 权限 存储地址 最小值 最大值 步距 默认值
 * 三个机型的差异用 MACHINE_PK / MACHINE_NW 分支，#else 为通用机型。
 * ============================================================================
 */

const PARAM_UNIT code param_tbl[] =
    {
        // 一级参数 P + 加号进入
        //***编号***是否有效*****权限级别***存储地址***最小值***最大值***步进值***缺省值**/
        {1, VALID, PAR_LEVEL_0, 0, 160, 2500, 20, 1200},           /* 最大缝纫速度 */
        {2, VALID, PAR_LEVEL_0, 1, 160, 800, 10, 250},             /* 最低转速 */
        {3, RESERVED, PAR_LEVEL_0, 2, 10, 100, 1, 85},             /* 踏板加速曲线 */
        {4, RESERVED, PAR_LEVEL_0, 3, 0, 99, 1, 0},               
        {5, RESERVED, PAR_LEVEL_0, 4, 0, 0, 0, 0},                
        {6, RESERVED, PAR_LEVEL_0, 5, 10, 600, 1, 600},            /* 最大X原点位置设定 */
        {7, RESERVED, PAR_LEVEL_0, 6, 10, 600, 1, 600},            /* 最大Y原点位置设定 */
        {8, RESERVED, PAR_LEVEL_0, 7, 0, 0, 0, 0},                
        {9, RESERVED, PAR_LEVEL_0, 8, 0, 0, 0, 0},                
        {10, RESERVED, PAR_LEVEL_0, 9, 0, 0, 0, 0},               
        {11, VALID, PAR_LEVEL_0, 10, 0, 1, 1, 0},                  /* 慢启动设定 */
        {12, VALID, PAR_LEVEL_0, 11, 1, 30, 1, 2},                 /* 慢启动针数 */
        {13, VALID, PAR_LEVEL_0, 12, 200, 1500, 1, 1400},          /* 慢启动速度 */
        {14, RESERVED, PAR_LEVEL_0, 13, 10, 9999, 1, 800},         /* 最大X缩放值设定 */
        {15, RESERVED, PAR_LEVEL_0, 14, 10, 9999, 1, 800},         /* 最大Y缩放值设定 */
        {16, RESERVED, PAR_LEVEL_0, 15, 10, 9999, 1, 150},         /* 最大X轴补偿量设定 */
        {17, RESERVED, PAR_LEVEL_0, 16, 10, 9999, 1, 150},         /* 最大Y轴补偿量设定 */
        {18, RESERVED, PAR_LEVEL_0, 17, 10, 100, 1, 100},          /* 最大压脚高度设定 */

#if MACHINE_PK
        {19, VALID, PAR_LEVEL_0, 18, 0, 1, 1, 1},                  /* 计数加减方式 */
#elif MACHINE_NW
        {19, RESERVED, PAR_LEVEL_0, 18, 0, 1, 1, 0},               /* 计数加减方式 */
#else
        {19, RESERVED, PAR_LEVEL_0, 18, 0, 1, 1, 0},               /* 计数加减方式 */
#endif

        {20, VALID, PAR_LEVEL_0, 19, 1, 2, 1, 1},                  /* 中英文切换 */
        {21, VALID, PAR_LEVEL_0, 20, 0, 30, 1, 20},                /* 语音音量调整 */
        {22, RESERVED, PAR_LEVEL_0, 21, 0, 1, 1, 0},               /* 电机驱动方向 */
        {23, VALID, PAR_LEVEL_0, 22, 0, 5, 1, 5},                  /* LED灯亮度调节 */
        {24, VALID, PAR_LEVEL_0, 23, 1, 10, 1, 5},                 /* 显示屏背光亮度设定 */
        {25, VALID, PAR_LEVEL_0, 24, 0, 1, 1, 0},                  /* 自动磨合运行设定 */
        {26, VALID, PAR_LEVEL_0, 25, 10, 100, 1, 20},              /* 自动磨合运行间隔时间 */
        {27, VALID, PAR_LEVEL_0, 26, 0, 60000, 1, 60000},          /* 计件值设定 */
        {28, VALID, PAR_LEVEL_0, 27, 0, 2, 1, 1},                  /* 计件模式设定 */
        {29, VALID, PAR_LEVEL_0, 28, 1, 99, 1, 1},                 /* 计件倍率 */
        {30, RESERVED, PAR_LEVEL_0, 29, 0, 0, 1, 0},              
        // 二级参数 P + 减号进入 2014
        {31, VALID, PAR_LEVEL_1, 30, 0, 1, 1, 1},                  /* 剪线电磁铁开关 */
        {32, RESERVED, PAR_LEVEL_1, 31, 0, 10, 1, 0},             
        {33, RESERVED, PAR_LEVEL_1, 32, 0, 359, 1, 268},           /* 电机初始角度 · 电机初始角度 */

#if MACHINE_PK
        {34, VALID, PAR_LEVEL_1, 33, -30, 30, 1, -5},              /* 上停针角度 · 上停针角度 */
#elif MACHINE_NW
        {34, VALID, PAR_LEVEL_1, 33, 0, 359, 1, 0},                /* 上停针角度 · 上停针角度 */
#else
        {34, VALID, PAR_LEVEL_1, 33, 0, 359, 1, 0},                /* 上停针角度 · 上停针角度 */
#endif

        {35, RESERVED, PAR_LEVEL_1, 34, 0, 359, 1, 180},           /* 下停针角度 · 下停针角度 */
        {36, VALID, PAR_LEVEL_1, 35, 0, 2000, 1, 0},               /* 剪线动作延迟启动时间 */
        {37, VALID, PAR_LEVEL_1, 36, 30, 330, 1, 270},             /* 剪线角度 */
        {38, VALID, PAR_LEVEL_1, 37, 10, 1000, 1, 110},            /* 剪线全功率时间 */
        {39, VALID, PAR_LEVEL_1, 38, 10, 2000, 1, 120},            /* 剪线动作总时间 */
        {40, VALID, PAR_LEVEL_1, 39, 1, 100, 1, 50},               /* 剪刀动作维持功率调整 */
        {41, VALID, PAR_LEVEL_1, 40, 20, 800, 1, 35},              /* 剪刀动作释放保护时间 */
        {42, RESERVED, PAR_LEVEL_1, 41, 0, 0, 1, 0},              
        {43, RESERVED, PAR_LEVEL_1, 42, 0, 1, 1, 0},               /* 剪刀动作复位开关使能 */
        {44, RESERVED, PAR_LEVEL_1, 43, 0, 0, 1, 0},              
        {45, RESERVED, PAR_LEVEL_1, 44, 0, 0, 1, 0},              
        {46, VALID, PAR_LEVEL_1, 45, 0, 2000, 1, 35},              /* 拨线动作延时启动时间 */

#if MACHINE_PK
        {47, VALID, PAR_LEVEL_1, 46, 10, 2000, 1, 20},            
#elif MACHINE_NW
        {47, VALID, PAR_LEVEL_1, 46, 10, 2000, 1, 120},            /* 拨线动作时间 */
#else
        {47, VALID, PAR_LEVEL_1, 46, 10, 2000, 1, 120},            /* 拨线动作时间 */
#endif

        {48, VALID, PAR_LEVEL_1, 47, 10, 990, 1, 80},              /* 拨线动作全功率时间 */
        {49, RESERVED, PAR_LEVEL_1, 48, 0, 0, 1, 0},              
        {50, VALID, PAR_LEVEL_1, 49, 1, 100, 1, 25},               /* 拨线动作维持功率调整 */
        {51, VALID, PAR_LEVEL_1, 50, 20, 800, 1, 25},              /* 拨线动作释放保护时间 */
        {52, RESERVED, PAR_LEVEL_1, 51, 0, 0, 1, 0},              
        {53, RESERVED, PAR_LEVEL_1, 52, 0, 0, 1, 0},              
        {54, RESERVED, PAR_LEVEL_1, 53, 0, 0, 1, 0},              
        {55, VALID, PAR_LEVEL_1, 54, 0, 1, 1, 1},                  /* 拨线电磁铁开启 */
        {56, VALID, PAR_LEVEL_1, 55, 0, 2000, 1, 0},               /* 压脚动作延时启动时间 */

#if MACHINE_PK
        {57, VALID, PAR_LEVEL_1, 56, 550, 700, 1, 630},            /* 压脚动作行程 */
        {58, VALID, PAR_LEVEL_1, 57, 10, 990, 1, 200},             /* 压脚动作全功率时间 */
#elif MACHINE_NW
        {57, VALID, PAR_LEVEL_1, 56, 100, 3400, 1, 600},           /* 压脚动作行程 */
        {58, VALID, PAR_LEVEL_1, 57, 10, 990, 1, 160},             /* 压脚动作全功率时间 */
#else
        {57, VALID, PAR_LEVEL_1, 56, 100, 3400, 1, 1000},             /* 压脚动作行程 */
        {58, VALID, PAR_LEVEL_1, 57, 10, 990, 1, 160},             /* 压脚动作全功率时间 */
#endif

        {59, RESERVED, PAR_LEVEL_1, 58, 0, 0, 1, 0},              

#if MACHINE_PK
        {60, VALID, PAR_LEVEL_1, 59, 1, 90, 1, 60},                /* 压脚动作维持功率调整 */
        {61, VALID, PAR_LEVEL_1, 60, 0, 200, 1, 10},               /* 压脚动作释放保护时间 */
        {62, VALID, PAR_LEVEL_1, 61, 1, 300, 1, 100},              /* 压脚保护时间 */
#elif MACHINE_NW

        {60, VALID, PAR_LEVEL_1, 59, 1, 90, 1, 20},                /* 压脚动作维持功率调整 */
        {61, VALID, PAR_LEVEL_1, 60, 0, 200, 1, 10},               /* 压脚动作释放保护时间 */
        {62, VALID, PAR_LEVEL_1, 61, 1, 300, 1, 100},              /* 压脚保护时间 */
#else
        {60, VALID, PAR_LEVEL_1, 59, 1, 90, 1, 20},                /* 压脚动作维持功率调整 */
        {61, VALID, PAR_LEVEL_1, 60, 0, 200, 1, 10},               /* 压脚动作释放保护时间 */
        {62, VALID, PAR_LEVEL_1, 61, 1, 300, 1, 100},              /* 压脚保护时间 */

#endif

        {63, RESERVED, PAR_LEVEL_1, 62, 1, 100, 1, 50},            /* 夹线全功率 */
        {64, RESERVED, PAR_LEVEL_1, 63, 0, 1000, 1, 10},           /* 夹线全功率时间 */
        {65, RESERVED, PAR_LEVEL_1, 64, 1, 100, 1, 20},            /* 夹线维持功率 */
        {66, RESERVED, PAR_LEVEL_1, 65, 0, 359, 1, 300},           /* 夹线角度 */
        {67, RESERVED, PAR_LEVEL_1, 66, 1, 2000, 1, 200},          /* 夹线维持时间 */
        {68, RESERVED, PAR_LEVEL_1, 67, 5, 800, 1, 10},            /* 夹线动作释放保护时间 */
        {69, RESERVED, PAR_LEVEL_1, 68, 0, 0, 1, 0},              
        {70, VALID, PAR_LEVEL_1, 69, 50, 600, 1, 350},             /* 电机最大电流限制 */

#if MACHINE_PK
        /* 2026-09-28 原程序东昂改动：默认值 2300 改为 2000（Par_0_Null.c 东昂分支改成 2000，
         * Par_1_HL989.c 里覆盖成 2300 的那一项删掉了） */
        {71, VALID, PAR_LEVEL_1, 70, 160, 2500, 1, 2000},          /* 最高速度锁定 */
        {72, VALID, PAR_LEVEL_1, 71, 0, 9999, 1, 1238},           
#elif MACHINE_NW
        {71, VALID, PAR_LEVEL_1, 70, 160, 2400, 1, 1700},          /* 最高速度锁定 */
        {72, VALID, PAR_LEVEL_1, 71, 0, 9999, 1, 2014},            /* 系统密码 */
#else
        {71, VALID, PAR_LEVEL_1, 70, 160, 2400, 1, 1700},          /* 最高速度锁定 */
        {72, VALID, PAR_LEVEL_1, 71, 0, 9999, 1, 2014},            /* 系统密码 */
#endif

        {73, RESERVED, PAR_LEVEL_1, 72, 0, 0, 1, 0},              
        {74, RESERVED, PAR_LEVEL_1, 73, 0, 0, 1, 0},              
        {75, RESERVED, PAR_LEVEL_1, 74, 0, 0, 1, 0},              
        {76, RESERVED, PAR_LEVEL_1, 75, 0, 9000, 1, 2},            /* 主电机锁定时间 */
        {77, RESERVED, PAR_LEVEL_1, 76, 0, 320, 1, 64},            /* 步进原点偏移量 */
        {78, RESERVED, PAR_LEVEL_1, 77, 10, 400, 1, 120},          /* 步进剪线进刀速度 */
        {79, RESERVED, PAR_LEVEL_1, 78, 0, 10, 1, 0},             
        {80, VALID, PAR_LEVEL_1, 79, 10, 500, 1, 500},             /* 步进抬压脚速度 */

#if MACHINE_PK
        {81, VALID, PAR_LEVEL_1, 80, 10, 500, 1, 400},            
#elif MACHINE_NW
        {81, VALID, PAR_LEVEL_1, 80, 10, 500, 1, 500},             /* 步进放压脚速度 */
#else
        {81, VALID, PAR_LEVEL_1, 80, 10, 500, 1, 500},             /* 步进放压脚速度 */
#endif

        {82, RESERVED, PAR_LEVEL_1, 81, 10, 900, 1, 500},          /* 步进剪线进刀加速曲线 */
        {83, RESERVED, PAR_LEVEL_1, 82, 10, 900, 1, 500},          /* 步进剪线进刀减速曲线 */
        {84, RESERVED, PAR_LEVEL_1, 83, 10, 900, 1, 500},          /* 步进剪线退刀加速曲线 */
        {85, RESERVED, PAR_LEVEL_1, 84, 10, 900, 1, 500},          /* 步进剪线退刀减速曲线 */
        {86, RESERVED, PAR_LEVEL_1, 85, 10, 900, 1, 350},          /* 步进剪线最大速度 */

#if MACHINE_PK
        {87, VALID, PAR_LEVEL_1, 86, 10, 5000, 1, 800},           
        {88, VALID, PAR_LEVEL_1, 87, 10, 5000, 1, 800},           
        {89, VALID, PAR_LEVEL_1, 88, 10, 5000, 1, 800},           
        {90, VALID, PAR_LEVEL_1, 89, 10, 5000, 1, 500},           
#elif MACHINE_NW
        {87, VALID, PAR_LEVEL_1, 86, 10, 5000, 1, 1800},           /* 步进抬压脚加速曲线 */
        {88, VALID, PAR_LEVEL_1, 87, 10, 5000, 1, 1500},           /* 步进抬压脚减速曲线 */
        {89, VALID, PAR_LEVEL_1, 88, 10, 5000, 1, 1500},           /* 步进放压脚加速曲线 */
        {90, VALID, PAR_LEVEL_1, 89, 10, 5000, 1, 1200},           /* 步进放压脚减速曲线 */

#else
        {87, VALID, PAR_LEVEL_1, 86, 10, 5000, 1, 1800},           /* 步进抬压脚加速曲线 */
        {88, VALID, PAR_LEVEL_1, 87, 10, 5000, 1, 1500},           /* 步进抬压脚减速曲线 */
        {89, VALID, PAR_LEVEL_1, 88, 10, 5000, 1, 1500},           /* 步进放压脚加速曲线 */
        {90, VALID, PAR_LEVEL_1, 89, 10, 5000, 1, 1200},           /* 步进放压脚减速曲线 */

#endif

        {91, RESERVED, PAR_LEVEL_1, 90, 10, 900, 1, 500},          /* 步进压脚最大速度 */
        {92, RESERVED, PAR_LEVEL_1, 91, 0, 0, 1, 0},              
        {93, RESERVED, PAR_LEVEL_1, 92, 0, 0, 1, 0},              
        {94, RESERVED, PAR_LEVEL_1, 93, 0, 0, 1, 0},              
        {95, RESERVED, PAR_LEVEL_1, 94, 0, 0, 1, 0},              
        {96, RESERVED, PAR_LEVEL_1, 95, 0, 0, 1, 0},              
        {97, RESERVED, PAR_LEVEL_1, 96, 0, 0, 1, 0},              
        {98, RESERVED, PAR_LEVEL_1, 97, 0, 0, 1, 0},              
        {99, RESERVED, PAR_LEVEL_1, 98, 0, 0, 1, 0},              
        {100, RESERVED, PAR_LEVEL_1, 99, 0, 0, 1, 0},             
        {101, VALID, PAR_LEVEL_1, 100, 0, 359, 1, 225},            /* X电机起针同步角度 */
        {102, RESERVED, PAR_LEVEL_1, 101, 0, 0, 1, 0},            
        {103, VALID, PAR_LEVEL_1, 102, 0, 359, 1, 225},            /* Y电机起针同步角度 */
        {104, RESERVED, PAR_LEVEL_1, 103, 0, 0, 1, 0},            
        {105, RESERVED, PAR_LEVEL_1, 104, 0, 0, 1, 0},            
        {106, VALID, PAR_LEVEL_1, 105, 50, 6200, 1, 2400},         /* X加速曲线 */
        {107, VALID, PAR_LEVEL_1, 106, 50, 6200, 1, 1500},         /* X减速曲线 */

#if MACHINE_PK
        {108, VALID, PAR_LEVEL_1, 107, 50, 6200, 1, 1500},         /* Y加速曲线 */
#elif MACHINE_NW
        {108, VALID, PAR_LEVEL_1, 107, 50, 6200, 1, 1800},         /* Y加速曲线 */
#else
        {108, VALID, PAR_LEVEL_1, 107, 50, 6200, 1, 1800},         /* Y加速曲线 */
#endif

        {109, VALID, PAR_LEVEL_1, 108, 50, 6200, 1, 500},          /* Y减速曲线 */
        {110, RESERVED, PAR_LEVEL_1, 109, 0, 0, 1, 0},            

#if MACHINE_PK
        /* 2026-09-28 原程序东昂改动：范围 1~4 改为 0~4，默认值改为 0（0 针 = 不缝加固针）。
         * 原程序东昂同时去掉了"长按开关前 / 后固缝"和"P+P6 / P+P7 进固缝参数页"，但发 K111 / K112
         * 仍按开关 K244 / K245 门控（P111P112SendDeal），开关默认关又没地方打开，针数永远发 0。
         * 用户 2026-10-04 定：东昂保留加固缝页和里面的两个开关（不照原程序去掉），所以门控照旧、能正常打开 */
        {111, VALID, PAR_LEVEL_1, 110, 0, 4, 1, 0},                /* 前加固缝针数 */
        {112, VALID, PAR_LEVEL_1, 111, 0, 4, 1, 0},                /* 后加固缝针数 */
#elif MACHINE_NW
        {111, VALID, PAR_LEVEL_1, 110, 1, 4, 1, 2},                /* 前加固缝针数 */
        {112, VALID, PAR_LEVEL_1, 111, 1, 4, 1, 2},                /* 后加固缝针数 */
#else
        {111, VALID, PAR_LEVEL_1, 110, 1, 4, 1, 2},                /* 前加固缝针数 */
        {112, VALID, PAR_LEVEL_1, 111, 1, 4, 1, 2},                /* 后加固缝针数 */

#endif

        {113, VALID, PAR_LEVEL_1, 112, -100, 100, 1, 20},          /* 前加固缝X轴移动间距 */
        {114, VALID, PAR_LEVEL_1, 113, -100, 100, 1, 20},          /* 后加固缝X轴移动间距 */
        {115, VALID, PAR_LEVEL_1, 114, -100, 100, 1, 20},          /* 前加固缝Y轴移动间距 */
        {116, VALID, PAR_LEVEL_1, 115, -100, 100, 1, 20},          /* 后加固缝Y轴移动间距 */
        {117, VALID, PAR_LEVEL_1, 116, 0, 1, 1, 0},                /* 起缝加固针功能开启 */
        {118, VALID, PAR_LEVEL_1, 117, 0, 99, 1, 0},               /* 起缝加固针挂载针序 */
        {119, VALID, PAR_LEVEL_1, 118, -100, 100, 1, 20},          /* 起缝加固针X偏移 */
        {120, VALID, PAR_LEVEL_1, 119, -100, 100, 1, 20},          /* 起缝加固针Y偏移 */
        {121, VALID, PAR_LEVEL_1, 120, 0, 1, 1, 0},                /* X电机方向 */
        {122, VALID, PAR_LEVEL_1, 121, 0, 1, 1, 0},                /* Y电机方向 */
        {123, RESERVED, PAR_LEVEL_1, 122, 0, 0, 1, 2900},          /* 踏板下踩最大值 */
        {124, RESERVED, PAR_LEVEL_1, 123, 0, 0, 1, 2480},          /* 踏板下踩一档值 */
        {125, RESERVED, PAR_LEVEL_1, 124, 0, 0, 1, 2280},          /* 踏板归中值 */
        {126, RESERVED, PAR_LEVEL_1, 125, 0, 0, 1, 1850},          /* 踏板后踩值 */
        {127, RESERVED, PAR_LEVEL_1, 126, 0, 9999, 1, 0},         
        {128, VALID, PAR_LEVEL_1, 127, 0, 99, 1, 0},               /* 前加固缝挂载针序 */
        {129, VALID, PAR_LEVEL_1, 128, 0, 99, 1, 0},               /* 后加固缝挂载针序 */
       

#if MACHINE_PK
        {130, VALID, PAR_LEVEL_1, 129, 0, 800, 1, 0},              /* 压脚下落角度 */
#elif MACHINE_NW
        {130, VALID, PAR_LEVEL_1, 129, 0, 800, 1, 0},              /* 压脚下落角度 · 放压脚落点 */
#else

        {130, VALID, PAR_LEVEL_1, 129, 0, 800, 1, 260},            /* 压脚下落角度 */

#endif

        {131, VALID, PAR_LEVEL_1, 130, 0, 10, 1, 2},               /* 最后一针模式 */

#if MACHINE_PK
        {132, VALID, PAR_LEVEL_1, 131, 0, 10, 1, 3},               /* 起针点选择 */
        {133, VALID, PAR_LEVEL_1, 132, -800, 800, 1, 10},          /* X全局花样原点 */
        {134, VALID, PAR_LEVEL_1, 133, -800, 800, 1, 420},         /* Y全局花样原点 */
        {135, VALID, PAR_LEVEL_1, 134, 0, 9999, 1, 0},             /* 缝纫间隔时间 · 缝纫间隔时间 */
#elif MACHINE_NW
        {132, VALID, PAR_LEVEL_1, 131, 0, 3, 1, 2},                /* 起针点选择 */
        {133, VALID, PAR_LEVEL_1, 132, -800, 800, 1, 0},           /* X全局花样原点 */
        {134, VALID, PAR_LEVEL_1, 133, -800, 800, 1, 368},         /* Y全局花样原点 */
        {135, VALID, PAR_LEVEL_1, 134, 0, 9999, 1, 100},           /* 缝纫间隔时间 · 缝纫间隔时间 */
#else
        {132, VALID, PAR_LEVEL_1, 131, 0, 3, 1, 1},                /* 起针点选择 */
        {133, VALID, PAR_LEVEL_1, 132, -800, 800, 1, 0},           /* X全局花样原点 */
        {134, VALID, PAR_LEVEL_1, 133, -800, 800, 1, 0},           /* Y全局花样原点 */
        {135, VALID, PAR_LEVEL_1, 134, 0, 9999, 1, 100},           /* 缝纫间隔时间 · 缝纫间隔时间 */

#endif

        {136, VALID, PAR_LEVEL_1, 135, -270, 70, 1, 0},            /* 保留抬压脚切入角度 */

#if MACHINE_PK
        {137, VALID, PAR_LEVEL_1, 136, 0, 9999, 1, 1},             /* 缩放模式选择 */
        {138, VALID, PAR_LEVEL_1, 137, 0, 9999, 1, 0},             /* 调试模式下 7-装机模式 圆盘的移动角度 */
        {139, VALID, PAR_LEVEL_1, 138, 0, 9999, 1, 0},             /* 对孔第一针选择 */
        {140, VALID, PAR_LEVEL_1, 139, 0, 1, 1, 1},                /* 对孔自动回到上针位 · 对孔自动回到上针位  0-不回，1-回到上针位 */
#elif MACHINE_NW
        {137, VALID, PAR_LEVEL_1, 136, 0, 9999, 1, 2},             /* 缩放模式选择 · 缩放模式选择 */
        {138, VALID, PAR_LEVEL_1, 137, 0, 9999, 1, 260},           /* 调试模式下 7-装机模式 圆盘的移动角度 */
        {139, VALID, PAR_LEVEL_1, 138, 0, 1, 1, 1},                /* 对孔第一针选择 · 对孔第一针选择 0-停在原点，1-直接走到第一针位置 */
        {140, VALID, PAR_LEVEL_1, 139, 0, 9999, 1, 0},            
#else

        {137, VALID, PAR_LEVEL_1, 136, 0, 9999, 1, 0},             /* 缩放模式选择 */
        {138, VALID, PAR_LEVEL_1, 137, 0, 9999, 1, 260},           /* 调试模式下 7-装机模式 圆盘的移动角度 */
        {139, VALID, PAR_LEVEL_1, 138, 0, 9999, 1, 0},             /* 对孔第一针选择 */
        {140, VALID, PAR_LEVEL_1, 139, 0, 9999, 1, 0},            
#endif

        {141, VALID, PAR_LEVEL_1, 140, -9999, 9999, 1, 0},        
        {142, VALID, PAR_LEVEL_1, 141, -9999, 9999, 1, 0},        
        {143, VALID, PAR_LEVEL_1, 142, -9999, 9999, 1, 0},        
        {144, VALID, PAR_LEVEL_1, 143, -9999, 9999, 1, 0},        
        {145, VALID, PAR_LEVEL_1, 144, -9999, 9999, 1, 0},        
#if 1
        {146, RESERVED, PAR_LEVEL_1, 145, 0, 0, 1, 0},            
        {147, RESERVED, PAR_LEVEL_1, 146, 0, 0, 1, 0},            
        {148, RESERVED, PAR_LEVEL_1, 147, 0, 0, 1, 0},            
        {149, RESERVED, PAR_LEVEL_1, 148, 0, 0, 1, 0},            
        {150, RESERVED, PAR_LEVEL_1, 149, 0, 0, 1, 0},            
        {151, RESERVED, PAR_LEVEL_1, 150, 0, 0, 1, 0},            
        {152, RESERVED, PAR_LEVEL_1, 151, 0, 0, 1, 0},            
        {153, RESERVED, PAR_LEVEL_1, 152, 0, 0, 1, 0},            
        {154, RESERVED, PAR_LEVEL_1, 153, 0, 0, 1, 0},            
        {155, RESERVED, PAR_LEVEL_1, 154, 0, 0, 1, 0},            
        {156, RESERVED, PAR_LEVEL_1, 155, 0, 0, 1, 0},            
        {157, RESERVED, PAR_LEVEL_1, 156, 0, 0, 1, 0},            
        {158, RESERVED, PAR_LEVEL_1, 157, 0, 0, 1, 0},            
        {159, RESERVED, PAR_LEVEL_1, 158, 0, 0, 1, 0},            
        {160, RESERVED, PAR_LEVEL_1, 159, 0, 0, 1, 0},            
#else
        {146, VALID, PAR_LEVEL_1, 145, -9999, 9999, 1, 0},        
        {147, VALID, PAR_LEVEL_1, 146, -9999, 9999, 1, 0},        
        {148, VALID, PAR_LEVEL_1, 147, -9999, 9999, 1, 0},        
        {149, VALID, PAR_LEVEL_1, 148, -9999, 9999, 1, 0},        
        {150, VALID, PAR_LEVEL_1, 149, -9999, 9999, 1, 0},        
        {151, VALID, PAR_LEVEL_1, 150, -9999, 9999, 1, 0},        
        {152, VALID, PAR_LEVEL_1, 151, -9999, 9999, 1, 0},        
        {153, VALID, PAR_LEVEL_1, 152, -9999, 9999, 1, 0},        
        {154, VALID, PAR_LEVEL_1, 153, -9999, 9999, 1, 0},        
        {155, VALID, PAR_LEVEL_1, 154, -9999, 9999, 1, 0},        
        {156, VALID, PAR_LEVEL_1, 155, -9999, 9999, 1, 0},        
        {157, VALID, PAR_LEVEL_1, 156, -9999, 9999, 1, 0},        
        {158, VALID, PAR_LEVEL_1, 157, -9999, 9999, 1, 0},        
        {159, VALID, PAR_LEVEL_1, 158, -9999, 9999, 1, 0},        
        {160, VALID, PAR_LEVEL_1, 159, -9999, 9999, 1, 0},        
#endif

        {161, RESERVED, PAR_LEVEL_1, 160, 0, 0, 1, 0},            
        {162, RESERVED, PAR_LEVEL_1, 161, 0, 0, 1, 0},            
        {163, RESERVED, PAR_LEVEL_1, 162, 0, 0, 1, 0},            
        {164, RESERVED, PAR_LEVEL_1, 163, 0, 0, 1, 0},            
        {165, RESERVED, PAR_LEVEL_1, 164, 0, 0, 1, 0},            
        {166, RESERVED, PAR_LEVEL_1, 165, 0, 0, 1, 0},            
        {167, RESERVED, PAR_LEVEL_1, 166, 0, 0, 1, 0},            
        {168, RESERVED, PAR_LEVEL_1, 167, 0, 0, 1, 0},            
        {169, RESERVED, PAR_LEVEL_1, 168, 0, 0, 1, 0},            
        {170, RESERVED, PAR_LEVEL_1, 169, 0, 0, 1, 0},            
        {171, RESERVED, PAR_LEVEL_1, 170, 0, 0, 1, 0},            
        {172, RESERVED, PAR_LEVEL_1, 171, 0, 0, 1, 0},            
        {173, RESERVED, PAR_LEVEL_1, 172, 0, 0, 1, 0},            
        {174, RESERVED, PAR_LEVEL_1, 173, 0, 0, 1, 0},            
        {175, RESERVED, PAR_LEVEL_1, 174, 0, 0, 1, 0},            
        {176, RESERVED, PAR_LEVEL_1, 175, 0, 0, 1, 0},            
        {177, RESERVED, PAR_LEVEL_1, 176, 0, 0, 1, 0},            
        {178, RESERVED, PAR_LEVEL_1, 177, 0, 0, 1, 0},            
        {179, RESERVED, PAR_LEVEL_1, 178, 0, 0, 1, 0},            
        {180, RESERVED, PAR_LEVEL_1, 179, 0, 0, 1, 0},            
        {181, RESERVED, PAR_LEVEL_1, 180, 0, 0, 1, 0},            
        {182, RESERVED, PAR_LEVEL_1, 181, 0, 0, 1, 0},            
        {183, RESERVED, PAR_LEVEL_1, 182, 0, 0, 1, 0},            
        {184, RESERVED, PAR_LEVEL_1, 183, 0, 0, 1, 0},            
        {185, RESERVED, PAR_LEVEL_1, 184, 0, 0, 1, 0},            
        {186, RESERVED, PAR_LEVEL_1, 185, 0, 0, 1, 0},            
        {187, RESERVED, PAR_LEVEL_1, 186, 0, 0, 1, 0},            
        {188, RESERVED, PAR_LEVEL_1, 187, 0, 0, 1, 0},            
        {189, RESERVED, PAR_LEVEL_1, 188, 0, 0, 1, 0},            
        {190, RESERVED, PAR_LEVEL_1, 189, 0, 0, 1, 0},            
        {191, RESERVED, PAR_LEVEL_1, 190, 0, 0, 1, 0},            
        {192, RESERVED, PAR_LEVEL_1, 191, 0, 0, 1, 0},            
        {193, RESERVED, PAR_LEVEL_1, 192, 0, 0, 1, 0},            
        {194, RESERVED, PAR_LEVEL_1, 193, 0, 0, 1, 0},            
        {195, RESERVED, PAR_LEVEL_1, 194, 0, 0, 1, 0},            
        {196, RESERVED, PAR_LEVEL_1, 195, 0, 0, 1, 0},            
        {197, RESERVED, PAR_LEVEL_1, 196, 0, 0, 1, 0},            
        {198, RESERVED, PAR_LEVEL_1, 197, 0, 0, 1, 0},            
        {199, RESERVED, PAR_LEVEL_1, 198, 0, 0, 1, 0},            
        {200, RESERVED, PAR_LEVEL_1, 199, 0, 0, 1, 0},            
        {201, RESERVED, PAR_LEVEL_1, 200, 0, 0, 1, 0},            
        {202, RESERVED, PAR_LEVEL_1, 201, 0, 0, 1, 0},            
        {203, RESERVED, PAR_LEVEL_1, 202, 0, 0, 1, 0},            
        {204, RESERVED, PAR_LEVEL_1, 203, 0, 0, 1, 0},            
        {205, RESERVED, PAR_LEVEL_1, 204, 0, 0, 1, 0},            
        {206, RESERVED, PAR_LEVEL_1, 205, 0, 0, 1, 0},            
        {207, RESERVED, PAR_LEVEL_1, 206, 0, 0, 1, 0},            
        {208, RESERVED, PAR_LEVEL_1, 207, 0, 0, 1, 0},            
        {209, RESERVED, PAR_LEVEL_1, 208, 0, 0, 1, 0},            
        {210, RESERVED, PAR_LEVEL_1, 209, 0, 0, 1, 0},            
        {211, RESERVED, PAR_LEVEL_1, 210, 0, 0, 1, 0},            
        {212, RESERVED, PAR_LEVEL_1, 211, 0, 0, 1, 0},            
        {213, RESERVED, PAR_LEVEL_1, 212, 0, 0, 1, 0},            
        {214, RESERVED, PAR_LEVEL_1, 213, 0, 0, 1, 0},            
        {215, RESERVED, PAR_LEVEL_1, 214, 0, 0, 1, 0},            
        {216, RESERVED, PAR_LEVEL_1, 215, 0, 0, 1, 0},            
        {217, RESERVED, PAR_LEVEL_1, 216, 0, 0, 1, 0},            
        {218, RESERVED, PAR_LEVEL_1, 217, 0, 0, 1, 0},            
        {219, RESERVED, PAR_LEVEL_1, 218, 0, 0, 1, 0},            
        {220, RESERVED, PAR_LEVEL_1, 219, 0, 0, 1, 0},            
        {221, RESERVED, PAR_LEVEL_1, 220, 0, 0, 1, 0},            
        {222, RESERVED, PAR_LEVEL_1, 221, 0, 0, 1, 0},            
        {223, RESERVED, PAR_LEVEL_1, 222, 0, 0, 1, 0},            
        {224, RESERVED, PAR_LEVEL_1, 223, 0, 0, 1, 0},            
        {225, RESERVED, PAR_LEVEL_1, 224, 0, 0, 1, 0},            
        {226, RESERVED, PAR_LEVEL_1, 225, 0, 0, 1, 0},            
        {227, RESERVED, PAR_LEVEL_1, 226, 0, 0, 1, 0},            
        {228, RESERVED, PAR_LEVEL_1, 227, 0, 0, 1, 0},            
        {229, RESERVED, PAR_LEVEL_1, 228, 0, 0, 1, 0},            
        {230, RESERVED, PAR_LEVEL_1, 229, 0, 0, 1, 0},            
        {231, RESERVED, PAR_LEVEL_1, 230, 0, 0, 1, 0},            
        {232, RESERVED, PAR_LEVEL_1, 231, 0, 0, 1, 0},            
        {233, RESERVED, PAR_LEVEL_1, 232, 0, 0, 1, 0},            
        {234, RESERVED, PAR_LEVEL_1, 233, 0, 0, 1, 0},            
        {235, RESERVED, PAR_LEVEL_1, 234, 0, 0, 1, 0},            
        {236, RESERVED, PAR_LEVEL_1, 235, 0, 0, 1, 0},            
        {237, RESERVED, PAR_LEVEL_1, 236, 0, 0, 1, 0},            
        {238, RESERVED, PAR_LEVEL_1, 237, 0, 0, 1, 0},            
        {239, RESERVED, PAR_LEVEL_1, 238, 0, 0, 1, 0},            
        {240, RESERVED, PAR_LEVEL_1, 239, 0, 0, 1, 0},            
        {241, RESERVED, PAR_LEVEL_1, 240, 0, 0, 1, 0},            
        {242, RESERVED, PAR_LEVEL_1, 241, 0, 0, 1, 0},            
        {243, RESERVED, PAR_LEVEL_1, 242, 0, 0, 1, 0},            
        {244, RESERVED, PAR_LEVEL_1, 243, 0, 1, 1, 0},            
        {245, RESERVED, PAR_LEVEL_1, 244, 0, 1, 1, 0},            
        //{246, RESERVED, PAR_LEVEL_0, 245, 0, 255, 1, 0x32}, /* 字体颜色调整 */
        //{247, RESERVED, PAR_LEVEL_0, 246, 0, 255, 1, 0xD5}, /* 字体颜色调整 */
        {246, RESERVED, PAR_LEVEL_0, 245, 0, 255, 1, 0x00},        /* 字体颜色调整 · 纯黑 */
        {247, RESERVED, PAR_LEVEL_0, 246, 0, 255, 1, 0x00},        /* 字体颜色调整 */
        //{248, RESERVED, PAR_LEVEL_0, 247, 0, 255, 1, 0XDF}, /* 背景颜色调整 */
        //{249, RESERVED, PAR_LEVEL_0, 248, 0, 255, 1, 0X1D}, /* 背景颜色调整 */
        {248, RESERVED, PAR_LEVEL_0, 247, 0, 255, 1, 0xFF},        /* 背景颜色调整 · 纯白 */
        {249, RESERVED, PAR_LEVEL_0, 248, 0, 255, 1, 0xFF},        /* 背景颜色调整 */
        {250, RESERVED, PAR_LEVEL_0, 249, 0, 0, 0, 0},             /* 预留 */

        /*
         * K251~K270：面板内部数据（原程序参数页只翻到 K250，这些不显示）。
         * 2026-10-04 用户要求三级参数给调试人员用，把一级、二级不显示的都放进三级，能改但要限制好：
         *   二级密码 1~9999（0 在 pwd_key 里表示用出厂密码，所以不开放）、当前花样号 1~23、速度比例 0~2500，
         *   原程序拆成高 / 低 8 位存的（vSaveU16Data）每一半 0~255，空位 0~0；步距都是 1。
         * 主控只认 K1~K250（原程序 B1 / B3 只打包前 250 个），这些改了只存面板、不发 B2（pg_param.c pe_save）；
         * K255 改了等于换花样，照首页换花样发 A1。范围要和 readme.txt 一致（出参数行图用）。
         */
#if MACHINE_PK
        {251, RESERVED, PAR_LEVEL_2, PSW_ADDR, 1, 9999, 1, 1238},  /* 二级密码（面板内部，不发主控） */
#elif MACHINE_NW
        {251, RESERVED, PAR_LEVEL_2, PSW_ADDR, 1, 9999, 1, 2014},  /* 二级密码（面板内部，不发主控） */
#else

        {251, RESERVED, PAR_LEVEL_2, PSW_ADDR, 1, 9999, 1, 2014}, /* 二级密码（面板内部，不发主控） */

#endif

        {252, RESERVED, PAR_LEVEL_2, 251, 0, 0, 1, 0},            /* 预留 */
        {253, RESERVED, PAR_LEVEL_2, VERIFY_ADDR1, 0, 255, 1, VERIFY_CODE1}, /* 校验码高位（面板内部，不发主控） */
        {254, RESERVED, PAR_LEVEL_2, VERIFY_ADDR2, 0, 255, 1, VERIFY_CODE2}, /* 校验码低位（面板内部，不发主控） */
#if MACHINE_PK
        /* 当前花样号的出厂值：2026-09-28 原程序东昂改动，默认花样由两眼（1 号）改为普通四眼（2 号）。
         * 只在第一次上电 / 存储无效时用；恢复出厂只恢复 P1~P250，不动它（和原程序一样） */
        {255, RESERVED, PAR_LEVEL_2, PATT_INDEX_ADDR, 1, 23, 1, 2}, /* 当前花样号（面板内部，不发主控） */
#else
        {255, RESERVED, PAR_LEVEL_2, PATT_INDEX_ADDR, 1, 23, 1, 1}, /* 当前花样号（面板内部，不发主控） */
#endif
        {256, RESERVED, PAR_LEVEL_2, 255, 0, 0, 1, 0},             /* 预留 */
        {257, RESERVED, PAR_LEVEL_2, TRYTIME_L_ADDR, 0, 255, 1, 0}, /* 试用时间低位（面板内部，不发主控） */
        {258, RESERVED, PAR_LEVEL_2, TRYTIME_H_ADDR, 0, 255, 1, 0}, /* 试用时间高位（面板内部，不发主控） */
        {259, RESERVED, PAR_LEVEL_2, EVALPSW1_H_ADDR, 0, 255, 1, 16}, /* 试用密码高位（面板内部，不发主控） */
        {260, RESERVED, PAR_LEVEL_2, EVALPSW1_L_ADDR, 0, 255, 1, 0}, /* 试用密码低位（面板内部，不发主控） */
        {261, RESERVED, PAR_LEVEL_2, 260, 0, 0, 1, 0},             /* 预留 */
        {262, RESERVED, PAR_LEVEL_2, SPD_SCALE_ADDR, 0, 2500, 1, 0}, /* 速度比例（面板内部，不发主控） */
        {263, RESERVED, PAR_LEVEL_2, 262, 0, 0, 1, 0},             /* 预留 */
        {264, RESERVED, PAR_LEVEL_2, CNTDX_L_ADDR, 0, 255, 1, 0xFF}, /* 底线计数低位（面板内部，不发主控） */
        {265, RESERVED, PAR_LEVEL_2, CNTDX_H_ADDR, 0, 255, 1, 0xFF}, /* 底线计数高位（面板内部，不发主控） */
        {266, RESERVED, PAR_LEVEL_2, CNTPIECE_L_ADDR, 0, 255, 1, 100}, /* 计件计数备份低位（面板内部，不发主控） */
        {267, RESERVED, PAR_LEVEL_2, CNTPIECE_H_ADDR, 0, 255, 1, 0}, /* 计件计数备份高位（面板内部，不发主控） */
        {268, RESERVED, PAR_LEVEL_2, 267, 0, 0, 1, 0},             /* 预留 */
        {269, RESERVED, PAR_LEVEL_2, PIECE_COUNT_L, 0, 255, 1, 0}, /* 计件数低位（面板内部，不发主控） */
        {270, RESERVED, PAR_LEVEL_2, PIECE_COUNT_H, 0, 255, 1, 0}, /* 计件数高位（面板内部，不发主控） */
        {0x10F, RESERVED, PAR_LEVEL_2, 0x10E, 0, 0, 0, 0},        
};
