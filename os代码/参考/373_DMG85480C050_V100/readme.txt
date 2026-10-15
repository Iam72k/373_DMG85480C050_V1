const PARAM_UNIT csAdv_Param_Null_def[] =
    {
        // 一级参数 P + 加号进入
        //***编号***是否有效*****权限级别***存储地址***最小值***最大值***步进值***缺省值**/
        {1, VALID, PAR_LEVEL_0, 0, 160, 2500, 20, 1200, "最大缝纫速度", "范围:160~2500RPM", "MAX Sewing speed", "Range:160~2500RPM"},
        {2, VALID, PAR_LEVEL_0, 1, 160, 800, 10, 250, "最低转速", "范围:160~800RPM", "Start sewing speed", "Range:160~800RPM"},
        {3, RESERVED, PAR_LEVEL_0, 2, 10, 100, 1, 85, "踏板加速曲线", "范围:10~100%", "Pedal acceleration curve", "Range:10~100%"},
        {4, RESERVED, PAR_LEVEL_0, 3, 0, 99, 1, 0, "", "", "", ""},
        {5, RESERVED, PAR_LEVEL_0, 4, 0, 0, 0, 0, "", "", "", ""},
        {6, RESERVED, PAR_LEVEL_0, 5, 10, 600, 1, 600, "最大X原点位置设定", "", "", ""},
        {7, RESERVED, PAR_LEVEL_0, 6, 10, 600, 1, 600, "最大Y原点位置设定", "", "", ""},
        {8, RESERVED, PAR_LEVEL_0, 7, 0, 0, 0, 0, "", "", "", ""},
        {9, RESERVED, PAR_LEVEL_0, 8, 0, 0, 0, 0, "", "", "", ""},
        {10, RESERVED, PAR_LEVEL_0, 9, 0, 0, 0, 0, "", "", "", ""},
        {11, VALID, PAR_LEVEL_0, 10, 0, 1, 1, 0, "慢启动设定", "0:禁用 1:启用", "Slow Start Selection", "0:Disable 1:Enabled"},
        {12, VALID, PAR_LEVEL_0, 11, 1, 30, 1, 2, "慢启动针数", "范围:1~30", "Slow start Stitch number", "Range:1~30"},
        {13, VALID, PAR_LEVEL_0, 12, 200, 1500, 1, 1400, "慢启动速度", "范围:200~1500RPM", "Slow start speed", "Range:200~1500RPM"},
        {14, RESERVED, PAR_LEVEL_0, 13, 10, 9999, 1, 800, "最大X缩放值设定", "", "", ""},
        {15, RESERVED, PAR_LEVEL_0, 14, 10, 9999, 1, 800, "最大Y缩放值设定", "", "", ""},
        {16, RESERVED, PAR_LEVEL_0, 15, 10, 9999, 1, 150, "最大X轴补偿量设定", "", "", ""},
        {17, RESERVED, PAR_LEVEL_0, 16, 10, 9999, 1, 150, "最大Y轴补偿量设定", "", "", ""},
        {18, RESERVED, PAR_LEVEL_0, 17, 10, 100, 1, 100, "最大压脚高度设定", "", "", ""},

#if MACHINE_PK
        {19, VALID, PAR_LEVEL_0, 18, 0, 1, 1, 1, "计数加减方式", "0:只能减 1:可加减", "Counting increase and decrease method", "0:Sub Only 1:Add Or Sub"},
#elif MACHINE_NW
        {19, RESERVED, PAR_LEVEL_0, 18, 0, 1, 1, 0, "计数加减方式", "0:只能减 1:可加减", "Counting increase and decrease method", "0:Sub Only 1:Add Or Sub"},
#else
        {19, RESERVED, PAR_LEVEL_0, 18, 0, 1, 1, 0, "计数加减方式", "0:只能减 1:可加减", "Counting increase and decrease method", "0:Sub Only 1:Add Or Sub"},
#endif

        {20, VALID, PAR_LEVEL_0, 19, 1, 2, 1, 1, "中英文切换", "1:中文 2:英文", "Switching between Chinese and English", "1:Chinese 2:English"},
        {21, VALID, PAR_LEVEL_0, 20, 0, 30, 1, 20, "语音音量调整", "范围:0~30", "Voice volume adjustment", "Range:0~30"},
        {22, RESERVED, PAR_LEVEL_0, 21, 0, 1, 1, 0, "电机驱动方向", "0:逆时针 1:顺时针", "Motor drive orientation", "0:Counterclockwise 1:Clockwise"},
        {23, VALID, PAR_LEVEL_0, 22, 0, 5, 1, 5, "LED灯亮度调节", "范围:0~5", "LED brightness adjustment", "Range:0~5"},
        {24, VALID, PAR_LEVEL_0, 23, 1, 10, 1, 5, "显示屏背光亮度设定", "范围:1~10", "Display screen backlight brightness setting", "Range:1~10"},
        {25, VALID, PAR_LEVEL_0, 24, 0, 1, 1, 0, "自动磨合运行设定", "0:关闭 1:启动", "Automatic run-run", "0:OFF 1:ON"},
        {26, VALID, PAR_LEVEL_0, 25, 10, 100, 1, 20, "自动磨合运行间隔时间", "范围:10~100/0.1s", "Automatic running in interval time", "Range:10~100/0.1s"},
        {27, VALID, PAR_LEVEL_0, 26, 0, 60000, 1, 60000, "计件值设定", "范围:0~60000", "Piece rate setting", "Range:0~60000"},
        {28, VALID, PAR_LEVEL_0, 27, 0, 2, 1, 1, "计件模式设定", "0:关闭 1:循环加 2:循环减", "Piece rate mode setting", "0:Disable 1:Cycle addition 2:Cycle reduction"},
        {29, VALID, PAR_LEVEL_0, 28, 1, 99, 1, 1, "计件倍率", "范围:1~99", "Piece rate multiplier", "Range:1~99"},
        {30, RESERVED, PAR_LEVEL_0, 29, 0, 0, 1, 0, "", "", "", ""},
        // 二级参数 P + 减号进入 2014
        {31, VALID, PAR_LEVEL_1, 30, 0, 1, 1, 1, "剪线电磁铁开关", "0:禁用 1:启用", "The wire cutting electromagnet is turned on", "0:Disable 1:Enabled"},
        {32, RESERVED, PAR_LEVEL_1, 31, 0, 10, 1, 0, "", "", "", ""},
        {33, RESERVED, PAR_LEVEL_1, 32, 0, 359, 1, 268, "电机初始角度", "范围:0~359度", "Initial angle of motor", "Range:0~359"}, // 电机初始角度

#if MACHINE_PK
        {34, VALID, PAR_LEVEL_1, 33, -30, 30, 1, -5, "上停针角度", "", "Up stop needle angle", ""}, // 上停针角度
#elif MACHINE_NW
        {34, VALID, PAR_LEVEL_1, 33, 0, 359, 1, 0, "上停针角度", "", "Up stop needle angle", ""}, // 上停针角度
#else
        {34, VALID, PAR_LEVEL_1, 33, 0, 359, 1, 0, "上停针角度", "", "Up stop needle angle", ""}, // 上停针角度
#endif

        {35, RESERVED, PAR_LEVEL_1, 34, 0, 359, 1, 180, "下停针角度", "范围:0~359度", "Dn stop needle angle", "Range:0~359"}, // 下停针角度
        {36, VALID, PAR_LEVEL_1, 35, 0, 2000, 1, 0, "剪线动作延迟启动时间", "范围:0~2000ms", "Delay time for Scissors action", "Range:0~2000ms"},
        {37, VALID, PAR_LEVEL_1, 36, 30, 330, 1, 270, "剪线角度", "范围:30~330度", "Scissors action length", "Range:30~330Pulse"},
        {38, VALID, PAR_LEVEL_1, 37, 10, 1000, 1, 110, "剪线全功率时间", "范围:10~1000ms", "Full power scissors action time", "Range:10~1000ms"},
        {39, VALID, PAR_LEVEL_1, 38, 10, 2000, 1, 120, "剪线动作总时间", "范围:10~2000ms", "Total time for cutting action", "Range:10~2000ms"},
        {40, VALID, PAR_LEVEL_1, 39, 1, 100, 1, 50, "剪刀动作维持功率调整", "范围:1~100%", "Scissors action to maintain power adjustment", "Range:1~100%"},
        {41, VALID, PAR_LEVEL_1, 40, 20, 800, 1, 35, "剪刀动作释放保护时间", "范围:20~800ms", "Scissors action to release the protect time", "Range:20~800ms"},
        {42, RESERVED, PAR_LEVEL_1, 41, 0, 0, 1, 0, "", "", "", ""},
        {43, RESERVED, PAR_LEVEL_1, 42, 0, 1, 1, 0, "剪刀动作复位开关使能", "0:禁用 1:启用", "Scissors action reset switch function", "0:Disable 1:Enabled"},
        {44, RESERVED, PAR_LEVEL_1, 43, 0, 0, 1, 0, "", "", "", ""},
        {45, RESERVED, PAR_LEVEL_1, 44, 0, 0, 1, 0, "", "", "", ""},
        {46, VALID, PAR_LEVEL_1, 45, 0, 2000, 1, 35, "拨线动作延时启动时间", "范围:0~2000ms", "Wiper action delayed start time", "Range:0~2000ms"},

#if MACHINE_PK
        {47, VALID, PAR_LEVEL_1, 46, 10, 2000, 1, 20, "", "", "", ""},
#elif MACHINE_NW
        {47, VALID, PAR_LEVEL_1, 46, 10, 2000, 1, 120, "拨线动作时间", "范围:10~2000ms", "Wiper action time", "Range:10~2000ms"},
#else
        {47, VALID, PAR_LEVEL_1, 46, 10, 2000, 1, 120, "拨线动作时间", "范围:10~2000ms", "Wiper action time", "Range:10~2000ms"},
#endif

        {48, VALID, PAR_LEVEL_1, 47, 10, 990, 1, 80, "拨线动作全功率时间", "范围:10~990ms", "Wiper action time at full power time", "Range:10~990ms"},
        {49, RESERVED, PAR_LEVEL_1, 48, 0, 0, 1, 0, "", "", "", ""},
        {50, VALID, PAR_LEVEL_1, 49, 1, 100, 1, 25, "拨线动作维持功率调整", "范围:1~100%", "Wiper action time at maintain power", "Range:1~100%"},
        {51, VALID, PAR_LEVEL_1, 50, 20, 800, 1, 25, "拨线动作释放保护时间", "范围:20~800ms", "Wiper action to release the protect time", "Range:20~800ms"},
        {52, RESERVED, PAR_LEVEL_1, 51, 0, 0, 1, 0, "", "", "", ""},
        {53, RESERVED, PAR_LEVEL_1, 52, 0, 0, 1, 0, "", "", "", ""},
        {54, RESERVED, PAR_LEVEL_1, 53, 0, 0, 1, 0, "", "", "", ""},
        {55, VALID, PAR_LEVEL_1, 54, 0, 1, 1, 1, "拨线电磁铁开启", "0:关闭 1:开启", "Open the wire pulling electromagnet", "0:Disable 1:Enabled"},
        {56, VALID, PAR_LEVEL_1, 55, 0, 2000, 1, 0, "压脚动作延时启动时间", "范围:0~2000ms", "Foot-lifter action delayed start time", "Range:0~2000ms"},

#if MACHINE_PK
        {57, VALID, PAR_LEVEL_1, 56, 550, 700, 1, 630, "压脚动作行程", "范围:550~700脉冲", "Foot-lifter action length", "Range:550~700Pulse"},
        {58, VALID, PAR_LEVEL_1, 57, 10, 990, 1, 200, "压脚动作全功率时间", "范围:10~990ms", "Foot-lifter action time at full power time", "Range:10~990ms"},
#elif MACHINE_NW
        {57, VALID, PAR_LEVEL_1, 56, 100, 3400, 1, 600, "压脚动作行程", "范围:100~3400脉冲", "Foot-lifter action length", "Range:100~3400Pulse"},
        {58, VALID, PAR_LEVEL_1, 57, 10, 990, 1, 160, "压脚动作全功率时间", "范围:10~990ms", "Foot-lifter action time at full power time", "Range:10~990ms"},
#else
        {57, VALID, PAR_LEVEL_1, 56, 100, 3400, 1, 1000, "压脚动作行程", "范围:100~3400脉冲", "Foot-lifter action length", "Range:100~3400Pulse"},
        {58, VALID, PAR_LEVEL_1, 57, 10, 990, 1, 160, "压脚动作全功率时间", "范围:10~990ms", "Foot-lifter action time at full power time", "Range:10~990ms"},
#endif

        {59, RESERVED, PAR_LEVEL_1, 58, 0, 0, 1, 0, "", "", "", ""},

#if MACHINE_PK
        {60, VALID, PAR_LEVEL_1, 59, 1, 90, 1, 60, "压脚动作维持功率调整", "范围:1~90%", "Foot-lifter action time at maintain power", "Range:1~90%"},
        {61, VALID, PAR_LEVEL_1, 60, 0, 200, 1, 10, "压脚动作释放保护时间", "范围:0~200ms", "Foot-lifter action to release the protect time", "Range:0~200ms"},
        {62, VALID, PAR_LEVEL_1, 61, 1, 300, 1, 100, "压脚保护时间", "范围:1~300s", "Automatic presser foot lift down time", "Range:1~300s"},
#elif MACHINE_NW

        {60, VALID, PAR_LEVEL_1, 59, 1, 90, 1, 20, "压脚动作维持功率调整", "范围:1~90%", "Foot-lifter action time at maintain power", "Range:1~90%"},
        {61, VALID, PAR_LEVEL_1, 60, 0, 200, 1, 10, "压脚动作释放保护时间", "范围:0~200ms", "Foot-lifter action to release the protect time", "Range:0~200ms"},
        {62, VALID, PAR_LEVEL_1, 61, 1, 300, 1, 100, "压脚保护时间", "范围:1~300s", "Automatic presser foot lift down time", "Range:1~300s"},
#else
        {60, VALID, PAR_LEVEL_1, 59, 1, 90, 1, 20, "压脚动作维持功率调整", "范围:1~90%", "Foot-lifter action time at maintain power", "Range:1~90%"},
        {61, VALID, PAR_LEVEL_1, 60, 0, 200, 1, 10, "压脚动作释放保护时间", "范围:0~200ms", "Foot-lifter action to release the protect time", "Range:0~200ms"},
        {62, VALID, PAR_LEVEL_1, 61, 1, 300, 1, 100, "压脚保护时间", "范围:1~300s", "Automatic presser foot lift down time", "Range:1~300s"},

#endif

        {63, RESERVED, PAR_LEVEL_1, 62, 1, 100, 1, 50, "夹线全功率", "范围:1~100", "Wire clamp full power", "Range:1~100"},
        {64, RESERVED, PAR_LEVEL_1, 63, 0, 1000, 1, 10, "夹线全功率时间", "范围:0~1000", "Full power clamping time", "Range:0~1000"},
        {65, RESERVED, PAR_LEVEL_1, 64, 1, 100, 1, 20, "夹线维持功率", "范围:1~100", "Maintaining power through wire clamping", "Range:1~100"},
        {66, RESERVED, PAR_LEVEL_1, 65, 0, 359, 1, 300, "夹线角度", "范围:0~359", "Pinch angle", "Range:0~359"},
        {67, RESERVED, PAR_LEVEL_1, 66, 1, 2000, 1, 200, "夹线维持时间", "范围:1~2000", "Wire clamping maintenance time", "Range:1~2000"},
        {68, RESERVED, PAR_LEVEL_1, 67, 5, 800, 1, 10, "夹线动作释放保护时间", "范围:5~800", "Wire clamping action releases protection time", "Range:5~800"},
        {69, RESERVED, PAR_LEVEL_1, 68, 0, 0, 1, 0, "", "", "", ""},
        {70, VALID, PAR_LEVEL_1, 69, 50, 600, 1, 350, "电机最大电流限制", "范围:50~600/10ma", "Motor max electric current", "Range:50~600/10ma"},

#if MACHINE_PK
        // 2026-09-28 原程序：东昂 K71 默认值 2300 改为 2000
        {71, VALID, PAR_LEVEL_1, 70, 160, 2500, 1, 2000, "最高速度锁定", "范围:160~2500RPM", "Maximum speed lock", "Range:160~2500RPM"},
        {72, VALID, PAR_LEVEL_1, 71, 0, 9999, 1, 1238, "", "", "", ""},
#elif MACHINE_NW
        {71, VALID, PAR_LEVEL_1, 70, 160, 2400, 1, 1700, "最高速度锁定", "范围:160~2400RPM", "Maximum speed lock", "Range:160~2400RPM"},
        {72, VALID, PAR_LEVEL_1, 71, 0, 9999, 1, 2014, "系统密码", "", "System Password", ""},
#else
        {71, VALID, PAR_LEVEL_1, 70, 160, 2400, 1, 1700, "最高速度锁定", "范围:160~2400RPM", "Maximum speed lock", "Range:160~2400RPM"},
        {72, VALID, PAR_LEVEL_1, 71, 0, 9999, 1, 2014, "系统密码", "", "System Password", ""},
#endif

        {73, RESERVED, PAR_LEVEL_1, 72, 0, 0, 1, 0, "", "", "", ""},
        {74, RESERVED, PAR_LEVEL_1, 73, 0, 0, 1, 0, "", "", "", ""},
        {75, RESERVED, PAR_LEVEL_1, 74, 0, 0, 1, 0, "", "", "", ""},
        {76, RESERVED, PAR_LEVEL_1, 75, 0, 9000, 1, 2, "主电机锁定时间", "范围:0~9000*0.125s", "motor locking time", "Range:0~9000*0.125s"},
        {77, RESERVED, PAR_LEVEL_1, 76, 0, 320, 1, 64, "步进原点偏移量", "范围:0~320脉冲", "Step origin offset", "Range:0~320Pulse"},
        {78, RESERVED, PAR_LEVEL_1, 77, 10, 400, 1, 120, "步进剪线进刀速度", "范围:10~400缩放比", "Step cutting line feed rate", "Range:10~400rate"},
        {79, RESERVED, PAR_LEVEL_1, 78, 0, 10, 1, 0, "", "", "", ""},
        {80, VALID, PAR_LEVEL_1, 79, 10, 500, 1, 500, "步进抬压脚速度", "范围:10~500缩放比", "Step foot lifting speed", "Range:10~500rate"},

#if MACHINE_PK
        {81, VALID, PAR_LEVEL_1, 80, 10, 500, 1, 400, "", "", "", ""},
#elif MACHINE_NW
        {81, VALID, PAR_LEVEL_1, 80, 10, 500, 1, 500, "步进放压脚速度", "范围:10~500缩放比", "Step down foot speed", "Range:10~500rate"},
#else
        {81, VALID, PAR_LEVEL_1, 80, 10, 500, 1, 500, "步进放压脚速度", "范围:10~500缩放比", "Step down foot speed", "Range:10~500rate"},
#endif

        {82, RESERVED, PAR_LEVEL_1, 81, 10, 900, 1, 500, "步进剪线进刀加速曲线", "范围:10~900", "Stepping shear feed acceleration curve", "Range:10~900"},
        {83, RESERVED, PAR_LEVEL_1, 82, 10, 900, 1, 500, "步进剪线进刀减速曲线", "范围:10~900", "Step shear feed deceleration curve", "Range:10~900"},
        {84, RESERVED, PAR_LEVEL_1, 83, 10, 900, 1, 500, "步进剪线退刀加速曲线", "范围:10~900", "Step cutting line retreat acceleration curve", "Range:10~900"},
        {85, RESERVED, PAR_LEVEL_1, 84, 10, 900, 1, 500, "步进剪线退刀减速曲线", "范围:10~900", "Step cutting line retreat tool deceleration curve", "Range:10~900"},
        {86, RESERVED, PAR_LEVEL_1, 85, 10, 900, 1, 350, "步进剪线最大速度", "范围:10~900", "Maximum speed of step cutting line", "Range:10~900"},

#if MACHINE_PK
        {87, VALID, PAR_LEVEL_1, 86, 10, 5000, 1, 800, "", "", "", ""},
        {88, VALID, PAR_LEVEL_1, 87, 10, 5000, 1, 800, "", "", "", ""},
        {89, VALID, PAR_LEVEL_1, 88, 10, 5000, 1, 800, "", "", "", ""},
        {90, VALID, PAR_LEVEL_1, 89, 10, 5000, 1, 500, "", "", "", ""},
#elif MACHINE_NW
        {87, VALID, PAR_LEVEL_1, 86, 10, 5000, 1, 1800, "步进抬压脚加速曲线", "范围:10~5000", "Step lift foot acceleration curve", "Range:10~5000"},
        {88, VALID, PAR_LEVEL_1, 87, 10, 5000, 1, 1500, "步进抬压脚减速曲线", "范围:10~5000", "Step foot deceleration curve", "Range:10~5000"},
        {89, VALID, PAR_LEVEL_1, 88, 10, 5000, 1, 1500, "步进放压脚加速曲线", "范围:10~5000", "Step release foot acceleration curve", "Range:10~5000"},
        {90, VALID, PAR_LEVEL_1, 89, 10, 5000, 1, 1200, "步进放压脚减速曲线", "范围:10~5000", "Step release pin deceleration curve", "Range:10~5000"},

#else
        {87, VALID, PAR_LEVEL_1, 86, 10, 5000, 1, 1800, "步进抬压脚加速曲线", "范围:10~5000", "Step lift foot acceleration curve", "Range:10~5000"},
        {88, VALID, PAR_LEVEL_1, 87, 10, 5000, 1, 1500, "步进抬压脚减速曲线", "范围:10~5000", "Step foot deceleration curve", "Range:10~5000"},
        {89, VALID, PAR_LEVEL_1, 88, 10, 5000, 1, 1500, "步进放压脚加速曲线", "范围:10~5000", "Step release foot acceleration curve", "Range:10~5000"},
        {90, VALID, PAR_LEVEL_1, 89, 10, 5000, 1, 1200, "步进放压脚减速曲线", "范围:10~5000", "Step release pin deceleration curve", "Range:10~5000"},

#endif

        {91, RESERVED, PAR_LEVEL_1, 90, 10, 900, 1, 500, "步进压脚最大速度", "范围:10~900", "Maximum speed of stepping press foot", "Range:10~900"},
        {92, RESERVED, PAR_LEVEL_1, 91, 0, 0, 1, 0, "", "", "", ""},
        {93, RESERVED, PAR_LEVEL_1, 92, 0, 0, 1, 0, "", "", "", ""},
        {94, RESERVED, PAR_LEVEL_1, 93, 0, 0, 1, 0, "", "", "", ""},
        {95, RESERVED, PAR_LEVEL_1, 94, 0, 0, 1, 0, "", "", "", ""},
        {96, RESERVED, PAR_LEVEL_1, 95, 0, 0, 1, 0, "", "", "", ""},
        {97, RESERVED, PAR_LEVEL_1, 96, 0, 0, 1, 0, "", "", "", ""},
        {98, RESERVED, PAR_LEVEL_1, 97, 0, 0, 1, 0, "", "", "", ""},
        {99, RESERVED, PAR_LEVEL_1, 98, 0, 0, 1, 0, "", "", "", ""},
        {100, RESERVED, PAR_LEVEL_1, 99, 0, 0, 1, 0, "", "", "", ""},
        {101, VALID, PAR_LEVEL_1, 100, 0, 359, 1, 225, "X电机起针同步角度", "范围:0~359度", "X motor needle starting synchronization angle", "Range:0~359"},
        {102, RESERVED, PAR_LEVEL_1, 101, 0, 0, 1, 0, "", "", "", ""},
        {103, VALID, PAR_LEVEL_1, 102, 0, 359, 1, 225, "Y电机起针同步角度", "范围:0~359度", "Y motor needle starting synchronization angle", "Range:0~359"},
        {104, RESERVED, PAR_LEVEL_1, 103, 0, 0, 1, 0, "", "", "", ""},
        {105, RESERVED, PAR_LEVEL_1, 104, 0, 0, 1, 0, "", "", "", ""},
        {106, VALID, PAR_LEVEL_1, 105, 50, 6200, 1, 2400, "X加速曲线", "范围:50~6200", "X acceleration curve", "Range:50~6200"},
        {107, VALID, PAR_LEVEL_1, 106, 50, 6200, 1, 1500, "X减速曲线", "范围:50~6200", "X deceleration curve", "Range:50~6200"},

#if MACHINE_PK
        {108, VALID, PAR_LEVEL_1, 107, 50, 6200, 1, 1500, "Y加速曲线", "范围:50~6200", "Y acceleration curve", "Range:50~6200"},
#elif MACHINE_NW
        {108, VALID, PAR_LEVEL_1, 107, 50, 6200, 1, 1800, "Y加速曲线", "范围:50~6200", "Y acceleration curve", "Range:50~6200"},
#else
        {108, VALID, PAR_LEVEL_1, 107, 50, 6200, 1, 1800, "Y加速曲线", "范围:50~6200", "Y acceleration curve", "Range:50~6200"},
#endif

        {109, VALID, PAR_LEVEL_1, 108, 50, 6200, 1, 500, "Y减速曲线", "范围:50~6200", "Y deceleration curve", "Range:50~6200"},
        {110, RESERVED, PAR_LEVEL_1, 109, 0, 0, 1, 0, "", "", "", ""},

#if MACHINE_PK
        // 2026-09-28 原程序：东昂 K111 / K112 范围 1~4 改为 0~4，默认值改为 0
        {111, VALID, PAR_LEVEL_1, 110, 0, 4, 1, 0, "前加固缝针数", "范围:0~4", "Number of front reinforcement stitches", "Range:0~4"},
        {112, VALID, PAR_LEVEL_1, 111, 0, 4, 1, 0, "后加固缝针数", "范围:0~4", "Number of stitches for post reinforcement", "Range:0~4"},
#elif MACHINE_NW
        {111, VALID, PAR_LEVEL_1, 110, 1, 4, 1, 2, "前加固缝针数", "范围:1~4", "Number of front reinforcement stitches", "Range:1~4"},
        {112, VALID, PAR_LEVEL_1, 111, 1, 4, 1, 2, "后加固缝针数", "范围:1~4", "Number of stitches for post reinforcement", "Range:1~4"},
#else
        {111, VALID, PAR_LEVEL_1, 110, 1, 4, 1, 2, "前加固缝针数", "范围:1~4", "Number of front reinforcement stitches", "Range:1~4"},
        {112, VALID, PAR_LEVEL_1, 111, 1, 4, 1, 2, "后加固缝针数", "范围:1~4", "Number of stitches for post reinforcement", "Range:1~4"},

#endif

        {113, VALID, PAR_LEVEL_1, 112, -100, 100, 1, 20, "前加固缝X轴移动间距", "范围:-100~100", "Front reinforcement seam X-axis movement distance", "Range:-100~100"},
        {114, VALID, PAR_LEVEL_1, 113, -100, 100, 1, 20, "后加固缝X轴移动间距", "范围:-100~100", "Rear reinforcement seam X-axis movement distance", "Range:-100~100"},
        {115, VALID, PAR_LEVEL_1, 114, -100, 100, 1, 20, "前加固缝Y轴移动间距", "范围:-100~100", "Front reinforcement seam Y-axis movement distance", "Range:-100~100"},
        {116, VALID, PAR_LEVEL_1, 115, -100, 100, 1, 20, "后加固缝Y轴移动间距", "范围:-100~100", "Rear reinforcement seam Y-axis movement distance", "Range:-100~100"},
        {117, VALID, PAR_LEVEL_1, 116, 0, 1, 1, 0, "起缝加固针功能开启", "范围:0~1", "Stitch reinforcement function enabled", "Range:0~1"},
        {118, VALID, PAR_LEVEL_1, 117, 0, 99, 1, 0, "起缝加固针挂载针序", "范围:0~99", "Stitch reinforcement needle loading sequence", "Range:0~99"},
        {119, VALID, PAR_LEVEL_1, 118, -100, 100, 1, 20, "起缝加固针X偏移", "范围:-100~100", "Seam reinforcement needle offset X", "Range:-100~100"}, //
        {120, VALID, PAR_LEVEL_1, 119, -100, 100, 1, 20, "起缝加固针Y偏移", "范围:-100~100", "Seam reinforcement needle offset Y", "Range:-100~100"}, //
        {121, VALID, PAR_LEVEL_1, 120, 0, 1, 1, 0, "X电机方向", "0:正向 1:反向", "X motor direction", "0:forward direction 1:reverse direction"},
        {122, VALID, PAR_LEVEL_1, 121, 0, 1, 1, 0, "Y电机方向", "0:正向 1:反向", "Y motor direction", "0:forward direction 1:reverse direction"},
        {123, RESERVED, PAR_LEVEL_1, 122, 0, 0, 1, 2900, "踏板下踩最大值", "", "Maximum pedal depression", ""},
        {124, RESERVED, PAR_LEVEL_1, 123, 0, 0, 1, 2480, "踏板下踩一档值", "", "Step down on the pedal to the first gear value", ""},
        {125, RESERVED, PAR_LEVEL_1, 124, 0, 0, 1, 2280, "踏板归中值", "", "Pedal centering", ""},
        {126, RESERVED, PAR_LEVEL_1, 125, 0, 0, 1, 1850, "踏板后踩值", "", "Rear pedal value", ""},
        {127, RESERVED, PAR_LEVEL_1, 126, 0, 9999, 1, 0, "", "", "", ""},
        {128, VALID, PAR_LEVEL_1, 127, 0, 99, 1, 0, "前加固缝挂载针序", "范围:0~99", "Pre-reinforcement joint mounting pin sequence", "Range:0~99"},
        {129, VALID, PAR_LEVEL_1, 128, 0, 99, 1, 0, "后加固缝挂载针序", "范围:0~99", "Post-reinforcement seam mounting pin sequence", "Range:0~99"},
       

#if MACHINE_PK
        {130, VALID, PAR_LEVEL_1, 129, 0, 800, 1, 0, "压脚下落角度", "范围:0~800", "Angle of foot pressure drop", "Range:0~800"},
#elif MACHINE_NW
        {130, VALID, PAR_LEVEL_1, 129, 0, 800, 1, 0, "压脚下落角度", "范围:0~800", "Angle of foot pressure drop", "Range:0~800"}, // 放压脚落点
#else

        {130, VALID, PAR_LEVEL_1, 129, 0, 800, 1, 260, "压脚下落角度", "范围:0~800", "Angle of foot pressure drop", "Range:0~800"},

#endif

        {131, VALID, PAR_LEVEL_1, 130, 0, 10, 1, 2, "最后一针模式", "", "Final stitch pattern", ""},

#if MACHINE_PK
        {132, VALID, PAR_LEVEL_1, 131, 0, 10, 1, 3, "起针点选择", "", "Selection of starting point", ""},
        {133, VALID, PAR_LEVEL_1, 132, -800, 800, 1, 10, "X全局花样原点", "范围:-800~800", "X global pattern origin", "Range:-800~800"},
        {134, VALID, PAR_LEVEL_1, 133, -800, 800, 1, 420, "Y全局花样原点", "范围:-800~800", "Y global pattern origin", "Range:-800~800"},
        {135, VALID, PAR_LEVEL_1, 134, 0, 9999, 1, 0, "缝纫间隔时间", "范围:0~9999", "Sewing interval time", "Range:0~9999"}, // 缝纫间隔时间
#elif MACHINE_NW
        {132, VALID, PAR_LEVEL_1, 131, 0, 3, 1, 2, "起针点选择", "", "Selection of starting point", ""},
        {133, VALID, PAR_LEVEL_1, 132, -800, 800, 1, 0, "X全局花样原点", "范围:-800~800", "X global pattern origin", "Range:-800~800"},
        {134, VALID, PAR_LEVEL_1, 133, -800, 800, 1, 368, "Y全局花样原点", "范围:-800~800", "Y global pattern origin", "Range:-800~800"},
        {135, VALID, PAR_LEVEL_1, 134, 0, 9999, 1, 100, "缝纫间隔时间", "范围:0~9999", "Sewing interval time", "Range:0~9999"}, // 缝纫间隔时间
#else
        {132, VALID, PAR_LEVEL_1, 131, 0, 3, 1, 1, "起针点选择", "", "Selection of starting point", ""},
        {133, VALID, PAR_LEVEL_1, 132, -800, 800, 1, 0, "X全局花样原点", "范围:-800~800", "X global pattern origin", "Range:-800~800"},
        {134, VALID, PAR_LEVEL_1, 133, -800, 800, 1, 0, "Y全局花样原点", "范围:-800~800", "Y global pattern origin", "Range:-800~800"},
        {135, VALID, PAR_LEVEL_1, 134, 0, 9999, 1, 100, "缝纫间隔时间", "范围:0~9999", "Sewing interval time", "Range:0~9999"}, // 缝纫间隔时间

#endif

        {136, VALID, PAR_LEVEL_1, 135, -270, 70, 1, 0, "", "", "", ""}, // 保留抬压脚切入角度

#if MACHINE_PK
        {137, VALID, PAR_LEVEL_1, 136, 0, 9999, 1, 1, "缩放模式选择", "", "Zoom mode selection", ""},
        {138, VALID, PAR_LEVEL_1, 137, 0, 9999, 1, 0, "", "", "", ""}, // 调试模式下 7-装机模式 圆盘的移动角度
        {139, VALID, PAR_LEVEL_1, 138, 0, 9999, 1, 0, "对孔第一针选择", "范围:0~9999", "Choice of the first needle for the hole", "Range:0~9999"},
        {140, VALID, PAR_LEVEL_1, 139, 0, 1, 1, 1, "对孔自动回到上针位", "", "", ""}, // 对孔自动回到上针位  0-不回，1-回到上针位
#elif MACHINE_NW
        {137, VALID, PAR_LEVEL_1, 136, 0, 9999, 1, 2, "缩放模式选择", "", "Zoom mode selection", ""},                // 缩放模式选择
        {138, VALID, PAR_LEVEL_1, 137, 0, 9999, 1, 260, "", "", "", ""},                                             // 调试模式下 7-装机模式 圆盘的移动角度
        {139, VALID, PAR_LEVEL_1, 138, 0, 1, 1, 1, "对孔第一针选择", "", "First needle selection for the hole", ""}, // 对孔第一针选择 0-停在原点，1-直接走到第一针位置
        {140, VALID, PAR_LEVEL_1, 139, 0, 9999, 1, 0, "", "", "", ""},
#else

        {137, VALID, PAR_LEVEL_1, 136, 0, 9999, 1, 0, "缩放模式选择", "", "Zoom mode selection", ""},
        {138, VALID, PAR_LEVEL_1, 137, 0, 9999, 1, 260, "", "", "", ""}, // 调试模式下 7-装机模式 圆盘的移动角度
        {139, VALID, PAR_LEVEL_1, 138, 0, 9999, 1, 0, "对孔第一针选择", "范围:0~9999", "Choice of the first needle for the hole", "Range:0~9999"},
        {140, VALID, PAR_LEVEL_1, 139, 0, 9999, 1, 0, "", "", "", ""},
#endif

        {141, VALID, PAR_LEVEL_1, 140, -9999, 9999, 1, 0, "", "", "", ""},
        {142, VALID, PAR_LEVEL_1, 141, -9999, 9999, 1, 0, "", "", "", ""},
        {143, VALID, PAR_LEVEL_1, 142, -9999, 9999, 1, 0, "", "", "", ""},
        {144, VALID, PAR_LEVEL_1, 143, -9999, 9999, 1, 0, "", "", "", ""},
        {145, VALID, PAR_LEVEL_1, 144, -9999, 9999, 1, 0, "", "", "", ""},
#if 1
        {146, RESERVED, PAR_LEVEL_1, 145, 0, 0, 1, 0, "", "", "", ""},
        {147, RESERVED, PAR_LEVEL_1, 146, 0, 0, 1, 0, "", "", "", ""},
        {148, RESERVED, PAR_LEVEL_1, 147, 0, 0, 1, 0, "", "", "", ""},
        {149, RESERVED, PAR_LEVEL_1, 148, 0, 0, 1, 0, "", "", "", ""},
        {150, RESERVED, PAR_LEVEL_1, 149, 0, 0, 1, 0, "", "", "", ""},
        {151, RESERVED, PAR_LEVEL_1, 150, 0, 0, 1, 0, "", "", "", ""},
        {152, RESERVED, PAR_LEVEL_1, 151, 0, 0, 1, 0, "", "", "", ""},
        {153, RESERVED, PAR_LEVEL_1, 152, 0, 0, 1, 0, "", "", "", ""},
        {154, RESERVED, PAR_LEVEL_1, 153, 0, 0, 1, 0, "", "", "", ""},
        {155, RESERVED, PAR_LEVEL_1, 154, 0, 0, 1, 0, "", "", "", ""},
        {156, RESERVED, PAR_LEVEL_1, 155, 0, 0, 1, 0, "", "", "", ""},
        {157, RESERVED, PAR_LEVEL_1, 156, 0, 0, 1, 0, "", "", "", ""},
        {158, RESERVED, PAR_LEVEL_1, 157, 0, 0, 1, 0, "", "", "", ""},
        {159, RESERVED, PAR_LEVEL_1, 158, 0, 0, 1, 0, "", "", "", ""},
        {160, RESERVED, PAR_LEVEL_1, 159, 0, 0, 1, 0, "", "", "", ""},
#else
        {146, VALID, PAR_LEVEL_1, 145, -9999, 9999, 1, 0, "", "", "", ""},
        {147, VALID, PAR_LEVEL_1, 146, -9999, 9999, 1, 0, "", "", "", ""},
        {148, VALID, PAR_LEVEL_1, 147, -9999, 9999, 1, 0, "", "", "", ""},
        {149, VALID, PAR_LEVEL_1, 148, -9999, 9999, 1, 0, "", "", "", ""},
        {150, VALID, PAR_LEVEL_1, 149, -9999, 9999, 1, 0, "", "", "", ""},
        {151, VALID, PAR_LEVEL_1, 150, -9999, 9999, 1, 0, "", "", "", ""},
        {152, VALID, PAR_LEVEL_1, 151, -9999, 9999, 1, 0, "", "", "", ""},
        {153, VALID, PAR_LEVEL_1, 152, -9999, 9999, 1, 0, "", "", "", ""},
        {154, VALID, PAR_LEVEL_1, 153, -9999, 9999, 1, 0, "", "", "", ""},
        {155, VALID, PAR_LEVEL_1, 154, -9999, 9999, 1, 0, "", "", "", ""},
        {156, VALID, PAR_LEVEL_1, 155, -9999, 9999, 1, 0, "", "", "", ""},
        {157, VALID, PAR_LEVEL_1, 156, -9999, 9999, 1, 0, "", "", "", ""},
        {158, VALID, PAR_LEVEL_1, 157, -9999, 9999, 1, 0, "", "", "", ""},
        {159, VALID, PAR_LEVEL_1, 158, -9999, 9999, 1, 0, "", "", "", ""},
        {160, VALID, PAR_LEVEL_1, 159, -9999, 9999, 1, 0, "", "", "", ""},
#endif

        {161, RESERVED, PAR_LEVEL_1, 160, 0, 0, 1, 0, "", "", "", ""},
        {162, RESERVED, PAR_LEVEL_1, 161, 0, 0, 1, 0, "", "", "", ""},
        {163, RESERVED, PAR_LEVEL_1, 162, 0, 0, 1, 0, "", "", "", ""},
        {164, RESERVED, PAR_LEVEL_1, 163, 0, 0, 1, 0, "", "", "", ""},
        {165, RESERVED, PAR_LEVEL_1, 164, 0, 0, 1, 0, "", "", "", ""},
        {166, RESERVED, PAR_LEVEL_1, 165, 0, 0, 1, 0, "", "", "", ""},
        {167, RESERVED, PAR_LEVEL_1, 166, 0, 0, 1, 0, "", "", "", ""},
        {168, RESERVED, PAR_LEVEL_1, 167, 0, 0, 1, 0, "", "", "", ""},
        {169, RESERVED, PAR_LEVEL_1, 168, 0, 0, 1, 0, "", "", "", ""},
        {170, RESERVED, PAR_LEVEL_1, 169, 0, 0, 1, 0, "", "", "", ""},
        {171, RESERVED, PAR_LEVEL_1, 170, 0, 0, 1, 0, "", "", "", ""},
        {172, RESERVED, PAR_LEVEL_1, 171, 0, 0, 1, 0, "", "", "", ""},
        {173, RESERVED, PAR_LEVEL_1, 172, 0, 0, 1, 0, "", "", "", ""},
        {174, RESERVED, PAR_LEVEL_1, 173, 0, 0, 1, 0, "", "", "", ""},
        {175, RESERVED, PAR_LEVEL_1, 174, 0, 0, 1, 0, "", "", "", ""},
        {176, RESERVED, PAR_LEVEL_1, 175, 0, 0, 1, 0, "", "", "", ""},
        {177, RESERVED, PAR_LEVEL_1, 176, 0, 0, 1, 0, "", "", "", ""},
        {178, RESERVED, PAR_LEVEL_1, 177, 0, 0, 1, 0, "", "", "", ""},
        {179, RESERVED, PAR_LEVEL_1, 178, 0, 0, 1, 0, "", "", "", ""},
        {180, RESERVED, PAR_LEVEL_1, 179, 0, 0, 1, 0, "", "", "", ""},
        {181, RESERVED, PAR_LEVEL_1, 180, 0, 0, 1, 0, "", "", "", ""},
        {182, RESERVED, PAR_LEVEL_1, 181, 0, 0, 1, 0, "", "", "", ""},
        {183, RESERVED, PAR_LEVEL_1, 182, 0, 0, 1, 0, "", "", "", ""},
        {184, RESERVED, PAR_LEVEL_1, 183, 0, 0, 1, 0, "", "", "", ""},
        {185, RESERVED, PAR_LEVEL_1, 184, 0, 0, 1, 0, "", "", "", ""},
        {186, RESERVED, PAR_LEVEL_1, 185, 0, 0, 1, 0, "", "", "", ""},
        {187, RESERVED, PAR_LEVEL_1, 186, 0, 0, 1, 0, "", "", "", ""},
        {188, RESERVED, PAR_LEVEL_1, 187, 0, 0, 1, 0, "", "", "", ""},
        {189, RESERVED, PAR_LEVEL_1, 188, 0, 0, 1, 0, "", "", "", ""},
        {190, RESERVED, PAR_LEVEL_1, 189, 0, 0, 1, 0, "", "", "", ""},
        {191, RESERVED, PAR_LEVEL_1, 190, 0, 0, 1, 0, "", "", "", ""},
        {192, RESERVED, PAR_LEVEL_1, 191, 0, 0, 1, 0, "", "", "", ""},
        {193, RESERVED, PAR_LEVEL_1, 192, 0, 0, 1, 0, "", "", "", ""},
        {194, RESERVED, PAR_LEVEL_1, 193, 0, 0, 1, 0, "", "", "", ""},
        {195, RESERVED, PAR_LEVEL_1, 194, 0, 0, 1, 0, "", "", "", ""},
        {196, RESERVED, PAR_LEVEL_1, 195, 0, 0, 1, 0, "", "", "", ""},
        {197, RESERVED, PAR_LEVEL_1, 196, 0, 0, 1, 0, "", "", "", ""},
        {198, RESERVED, PAR_LEVEL_1, 197, 0, 0, 1, 0, "", "", "", ""},
        {199, RESERVED, PAR_LEVEL_1, 198, 0, 0, 1, 0, "", "", "", ""},
        {200, RESERVED, PAR_LEVEL_1, 199, 0, 0, 1, 0, "", "", "", ""},
        {201, RESERVED, PAR_LEVEL_1, 200, 0, 0, 1, 0, "", "", "", ""},
        {202, RESERVED, PAR_LEVEL_1, 201, 0, 0, 1, 0, "", "", "", ""},
        {203, RESERVED, PAR_LEVEL_1, 202, 0, 0, 1, 0, "", "", "", ""},
        {204, RESERVED, PAR_LEVEL_1, 203, 0, 0, 1, 0, "", "", "", ""},
        {205, RESERVED, PAR_LEVEL_1, 204, 0, 0, 1, 0, "", "", "", ""},
        {206, RESERVED, PAR_LEVEL_1, 205, 0, 0, 1, 0, "", "", "", ""},
        {207, RESERVED, PAR_LEVEL_1, 206, 0, 0, 1, 0, "", "", "", ""},
        {208, RESERVED, PAR_LEVEL_1, 207, 0, 0, 1, 0, "", "", "", ""},
        {209, RESERVED, PAR_LEVEL_1, 208, 0, 0, 1, 0, "", "", "", ""},
        {210, RESERVED, PAR_LEVEL_1, 209, 0, 0, 1, 0, "", "", "", ""},
        {211, RESERVED, PAR_LEVEL_1, 210, 0, 0, 1, 0, "", "", "", ""},
        {212, RESERVED, PAR_LEVEL_1, 211, 0, 0, 1, 0, "", "", "", ""},
        {213, RESERVED, PAR_LEVEL_1, 212, 0, 0, 1, 0, "", "", "", ""},
        {214, RESERVED, PAR_LEVEL_1, 213, 0, 0, 1, 0, "", "", "", ""},
        {215, RESERVED, PAR_LEVEL_1, 214, 0, 0, 1, 0, "", "", "", ""},
        {216, RESERVED, PAR_LEVEL_1, 215, 0, 0, 1, 0, "", "", "", ""},
        {217, RESERVED, PAR_LEVEL_1, 216, 0, 0, 1, 0, "", "", "", ""},
        {218, RESERVED, PAR_LEVEL_1, 217, 0, 0, 1, 0, "", "", "", ""},
        {219, RESERVED, PAR_LEVEL_1, 218, 0, 0, 1, 0, "", "", "", ""},
        {220, RESERVED, PAR_LEVEL_1, 219, 0, 0, 1, 0, "", "", "", ""},
        {221, RESERVED, PAR_LEVEL_1, 220, 0, 0, 1, 0, "", "", "", ""},
        {222, RESERVED, PAR_LEVEL_1, 221, 0, 0, 1, 0, "", "", "", ""},
        {223, RESERVED, PAR_LEVEL_1, 222, 0, 0, 1, 0, "", "", "", ""},
        {224, RESERVED, PAR_LEVEL_1, 223, 0, 0, 1, 0, "", "", "", ""},
        {225, RESERVED, PAR_LEVEL_1, 224, 0, 0, 1, 0, "", "", "", ""},
        {226, RESERVED, PAR_LEVEL_1, 225, 0, 0, 1, 0, "", "", "", ""},
        {227, RESERVED, PAR_LEVEL_1, 226, 0, 0, 1, 0, "", "", "", ""},
        {228, RESERVED, PAR_LEVEL_1, 227, 0, 0, 1, 0, "", "", "", ""},
        {229, RESERVED, PAR_LEVEL_1, 228, 0, 0, 1, 0, "", "", "", ""},
        {230, RESERVED, PAR_LEVEL_1, 229, 0, 0, 1, 0, "", "", "", ""},
        {231, RESERVED, PAR_LEVEL_1, 230, 0, 0, 1, 0, "", "", "", ""},
        {232, RESERVED, PAR_LEVEL_1, 231, 0, 0, 1, 0, "", "", "", ""},
        {233, RESERVED, PAR_LEVEL_1, 232, 0, 0, 1, 0, "", "", "", ""},
        {234, RESERVED, PAR_LEVEL_1, 233, 0, 0, 1, 0, "", "", "", ""},
        {235, RESERVED, PAR_LEVEL_1, 234, 0, 0, 1, 0, "", "", "", ""},
        {236, RESERVED, PAR_LEVEL_1, 235, 0, 0, 1, 0, "", "", "", ""},
        {237, RESERVED, PAR_LEVEL_1, 236, 0, 0, 1, 0, "", "", "", ""},
        {238, RESERVED, PAR_LEVEL_1, 237, 0, 0, 1, 0, "", "", "", ""},
        {239, RESERVED, PAR_LEVEL_1, 238, 0, 0, 1, 0, "", "", "", ""},
        {240, RESERVED, PAR_LEVEL_1, 239, 0, 0, 1, 0, "", "", "", ""},
        {241, RESERVED, PAR_LEVEL_1, 240, 0, 0, 1, 0, "", "", "", ""},
        {242, RESERVED, PAR_LEVEL_1, 241, 0, 0, 1, 0, "", "", "", ""},
        {243, RESERVED, PAR_LEVEL_1, 242, 0, 0, 1, 0, "", "", "", ""},
        {244, RESERVED, PAR_LEVEL_1, 243, 0, 1, 1, 0, "", "", "", ""},
        {245, RESERVED, PAR_LEVEL_1, 244, 0, 1, 1, 0, "", "", "", ""},
        //{246, RESERVED, PAR_LEVEL_0, 245, 0, 255, 1, 0x32, "字体颜色调整", "", "Reserved", ""},
        //{247, RESERVED, PAR_LEVEL_0, 246, 0, 255, 1, 0xD5, "字体颜色调整", "", "Reserved", ""},
        {246, RESERVED, PAR_LEVEL_0, 245, 0, 255, 1, 0x00, "字体颜色调整", "", "Reserved", ""}, // 纯黑
        {247, RESERVED, PAR_LEVEL_0, 246, 0, 255, 1, 0x00, "字体颜色调整", "", "Reserved", ""},
        //{248, RESERVED, PAR_LEVEL_0, 247, 0, 255, 1, 0XDF, "背景颜色调整", "", "Reserved", ""},
        //{249, RESERVED, PAR_LEVEL_0, 248, 0, 255, 1, 0X1D, "背景颜色调整", "", "Reserved", ""},
        {248, RESERVED, PAR_LEVEL_0, 247, 0, 255, 1, 0xFF, "背景颜色调整", "", "Reserved", ""}, // 纯白
        {249, RESERVED, PAR_LEVEL_0, 248, 0, 255, 1, 0xFF, "背景颜色调整", "", "Reserved", ""},
        {250, RESERVED, PAR_LEVEL_0, 249, 0, 0, 0, 0, "预留", "", "Reserved", ""},

#if MACHINE_PK
        {251, RESERVED, PAR_LEVEL_2, PSW_ADDR, 1, 9999, 1, 1238, "二级密码", "范围:1~9999 面板内部", "Level-2 password", "Range:1~9999 Panel only"},
#elif MACHINE_NW
        {251, RESERVED, PAR_LEVEL_2, PSW_ADDR, 1, 9999, 1, 2014, "二级密码", "范围:1~9999 面板内部", "Level-2 password", "Range:1~9999 Panel only"},
#else

        {251, RESERVED, PAR_LEVEL_2, PSW_ADDR, 1, 9999, 1, 2014, "二级密码", "范围:1~9999 面板内部", "Level-2 password", "Range:1~9999 Panel only"},

#endif

        {252, RESERVED, PAR_LEVEL_2, 251, 0, 0, 1, 0, "预留", "", "Reserved", ""},
        {253, RESERVED, PAR_LEVEL_2, VERIFY_ADDR1, 0, 255, 1, VERIFY_CODE1, "校验码高位", "范围:0~255 面板内部", "Check code high byte", "Range:0~255 Panel only"},
        {254, RESERVED, PAR_LEVEL_2, VERIFY_ADDR2, 0, 255, 1, VERIFY_CODE2, "校验码低位", "范围:0~255 面板内部", "Check code low byte", "Range:0~255 Panel only"},
#if MACHINE_PK
        // 2026-09-28 原程序：东昂默认花样由两眼（1 号）改为普通四眼（2 号）
        {255, RESERVED, PAR_LEVEL_2, PATT_INDEX_ADDR, 1, 23, 1, 2, "当前花样号", "范围:1~23 面板内部", "Current pattern No.", "Range:1~23 Panel only"},
#else
        {255, RESERVED, PAR_LEVEL_2, PATT_INDEX_ADDR, 1, 23, 1, 1, "当前花样号", "范围:1~23 面板内部", "Current pattern No.", "Range:1~23 Panel only"},
#endif
        {256, RESERVED, PAR_LEVEL_2, 255, 0, 0, 1, 0, "预留", "", "Reserved", ""},
        {257, RESERVED, PAR_LEVEL_2, TRYTIME_L_ADDR, 0, 255, 1, 0, "试用时间低位", "范围:0~255 面板内部", "Trial time low byte", "Range:0~255 Panel only"},
        {258, RESERVED, PAR_LEVEL_2, TRYTIME_H_ADDR, 0, 255, 1, 0, "试用时间高位", "范围:0~255 面板内部", "Trial time high byte", "Range:0~255 Panel only"},
        {259, RESERVED, PAR_LEVEL_2, EVALPSW1_H_ADDR, 0, 255, 1, 16, "试用密码高位", "范围:0~255 面板内部", "Trial password high byte", "Range:0~255 Panel only"},
        {260, RESERVED, PAR_LEVEL_2, EVALPSW1_L_ADDR, 0, 255, 1, 0, "试用密码低位", "范围:0~255 面板内部", "Trial password low byte", "Range:0~255 Panel only"},
        {261, RESERVED, PAR_LEVEL_2, 260, 0, 0, 1, 0, "预留", "", "Reserved", ""},
        {262, RESERVED, PAR_LEVEL_2, SPD_SCALE_ADDR, 0, 2500, 1, 0, "速度比例", "范围:0~2500RPM 面板内部", "Speed scale", "Range:0~2500RPM Panel only"},
        {263, RESERVED, PAR_LEVEL_2, 262, 0, 0, 1, 0, "预留", "", "Reserved", ""},
        {264, RESERVED, PAR_LEVEL_2, CNTDX_L_ADDR, 0, 255, 1, 0xFF, "底线计数低位", "范围:0~255 面板内部", "Bobbin count low byte", "Range:0~255 Panel only"},
        {265, RESERVED, PAR_LEVEL_2, CNTDX_H_ADDR, 0, 255, 1, 0xFF, "底线计数高位", "范围:0~255 面板内部", "Bobbin count high byte", "Range:0~255 Panel only"},
        {266, RESERVED, PAR_LEVEL_2, CNTPIECE_L_ADDR, 0, 255, 1, 100, "计件计数备份低位", "范围:0~255 面板内部", "Piece counter backup low byte", "Range:0~255 Panel only"},
        {267, RESERVED, PAR_LEVEL_2, CNTPIECE_H_ADDR, 0, 255, 1, 0, "计件计数备份高位", "范围:0~255 面板内部", "Piece counter backup high byte", "Range:0~255 Panel only"},
        {268, RESERVED, PAR_LEVEL_2, 267, 0, 0, 1, 0, "预留", "", "Reserved", ""},
        {269, RESERVED, PAR_LEVEL_2, PIECE_COUNT_L, 0, 255, 1, 0, "计件数低位", "范围:0~255 面板内部", "Piece count low byte", "Range:0~255 Panel only"},
        {270, RESERVED, PAR_LEVEL_2, PIECE_COUNT_H, 0, 255, 1, 0, "计件数高位", "范围:0~255 面板内部", "Piece count high byte", "Range:0~255 Panel only"},
        {0x10F, RESERVED, PAR_LEVEL_2, 0x10E, 0, 0, 0, 0, "", "", "", ""},
};


/*
 * ---------------- 出厂默认花样表 ----------------
 * 23 个花样，每个 15 个字，取自原 GD32 程序里 373 机型那一组。
 * 列的含义依次是：
 *   钉扣花型 速度 针数 X原点 Y原点 X缩放 Y缩放 X补偿1 Y补偿1 X补偿2 Y补偿2 预留×4
 *
 * code 关键字：把这张表放进程序存储区（Flash）而不是 RAM。
 * 8051 的 RAM 只有几百字节，这张表有 23×15×2 = 690 字节，放 RAM 装不下。
 */
static const u16 code patt_def[PATT_COUNT][PATT_WORDS] =
{
	{ 0, 1600, 12, 1, 1, 200, 200, 0, 0, 0, 0, 0, 0, 0, 0 },   /* 1 号花样  */
	{ 1, 1500, 16, 1, 1, 200, 200, 0, 0, 0, 0, 0, 0, 0, 0 },   /* 2 号花样  */
	{ 2, 1400, 16, 1, 1, 200, 200, 0, 0, 0, 0, 0, 0, 0, 0 },   /* 3 号花样  */
	{ 3, 1500, 14, 1, 1, 250, 250, 0, 0, 0, 0, 0, 0, 0, 0 },   /* 4 号花样  */
	{ 4, 1500, 18, 1, 1, 250, 250, 0, 0, 0, 0, 0, 0, 0, 0 },   /* 5 号花样  */
	{ 5, 1400, 18, 1, 1, 250, 250, 0, 0, 0, 0, 0, 0, 0, 0 },   /* 6 号花样  */
	{ 6, 1500, 14, 1, 1, 300, 300, 0, 0, 0, 0, 0, 0, 0, 0 },   /* 7 号花样  */
	{ 7, 1400, 20, 1, 1, 300, 300, 0, 0, 0, 0, 0, 0, 0, 0 },   /* 8 号花样  */
	{ 8, 1400, 20, 1, 1, 300, 300, 0, 0, 0, 0, 0, 0, 0, 0 },   /* 9 号花样  */
	{ 0, 1200,  8, 1, 1, 200, 200, 0, 0, 0, 0, 0, 0, 0, 0 },   /* 10 号花样 */
	{ 0, 1200,  8, 1, 1, 200, 200, 0, 0, 0, 0, 0, 0, 0, 0 },   /* 11 号花样 */
	{ 0, 1200,  8, 1, 1, 200, 200, 0, 0, 0, 0, 0, 0, 0, 0 },   /* 12 号花样 */
	{ 0, 1200,  8, 1, 1, 200, 200, 0, 0, 0, 0, 0, 0, 0, 0 },   /* 13 号花样 */
	{ 0, 1200,  8, 1, 1, 200, 200, 0, 0, 0, 0, 0, 0, 0, 0 },   /* 14 号花样 */
	{ 0, 1200,  8, 1, 1, 200, 200, 0, 0, 0, 0, 0, 0, 0, 0 },   /* 15 号花样 */
	{ 0, 1200,  8, 0, 0, 200, 200, 0, 0, 0, 0, 0, 0, 0, 0 },   /* 16 号花样 */
	{ 0, 1200,  8, 0, 0, 200, 200, 0, 0, 0, 0, 0, 0, 0, 0 },   /* 17 号花样 */
	{ 0, 1200,  8, 0, 0, 200, 200, 0, 0, 0, 0, 0, 0, 0, 0 },   /* 18 号花样 */
	{ 0, 1200,  8, 0, 0, 200, 200, 0, 0, 0, 0, 0, 0, 0, 0 },   /* 19 号花样 */
	{ 0, 1200,  8, 0, 0, 200, 200, 0, 0, 0, 0, 0, 0, 0, 0 },   /* 20 号花样 */
	{ 0, 1200,  8, 0, 0, 200, 200, 0, 0, 0, 0, 0, 0, 0, 0 },   /* 21 号花样 */
	{ 0, 1200,  8, 0, 0, 200, 200, 0, 0, 0, 0, 0, 0, 0, 0 },   /* 22 号花样 */
	{ 0, 1200,  8, 0, 0, 200, 200, 0, 0, 0, 0, 0, 0, 0, 0 }    /* 23 号花样 */
};