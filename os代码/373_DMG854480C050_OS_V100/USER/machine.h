#ifndef __MACHINE_H__
#define __MACHINE_H__

/*********************************************************************************************************
  机型定义
  一套程序编译三个机型，修改 MACHINE_X 选择当前编译的机型。
  参数表中用法：
      #if MACHINE_PK        东昂专用
      #elif MACHINE_NW      纽王专用
      #else                 通用
      #endif
*********************************************************************************************************/

/* 机型码 */
#define ID_373              1           /* 通用  A565 */
#define ID_373_PK           2           /* 东昂  A608 */
#define ID_373_NW           3           /* 纽王  A622 */

/* 当前编译机型 */
#define MACHINE_X           ID_373

/* 机型判断 */
#define MACHINE_373_ONLY    (MACHINE_X == ID_373)                           /* 通用专用         */
#define MACHINE_PK          (MACHINE_X == ID_373_PK)                        /* 东昂专用         */
#define MACHINE_NW          (MACHINE_X == ID_373_NW)                        /* 纽王专用         */
#define MACHINE_373         (MACHINE_X == ID_373 || MACHINE_X == ID_373_NW) /* 通用与纽王共用   */

/* 机型型号（版本号界面显示 A565 / A608 / A622） */
#if MACHINE_PK
    #define MACHINE_MODEL_NO    608
#elif MACHINE_NW
    #define MACHINE_MODEL_NO    622
#elif MACHINE_373_ONLY
    #define MACHINE_MODEL_NO    565
#else
    #error "MACHINE_X 只能是 ID_373 / ID_373_PK / ID_373_NW"
#endif

/* 面板软件版本号（版本号界面显示 A565-V100），三个机型共用 */
#define HMI_VERSION         100

#endif
