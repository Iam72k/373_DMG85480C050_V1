# 373 钉扣机操作面板 OS 程序流程

![OS 程序流程](./os-program-flow.png)

## 内容
依据 `os代码/373_DMG854480C050_OS_V100/USER/` 的 `main.c`、`task.c`、`proto.c`：
- 上电初始化顺序：sys_init → store_init → P25 清 0 → proto_init → home_init → ui_init → welcome_start
- 1ms 定时器中断只计数、置 10 / 50 / 200 / 1000ms 标志
- 主循环 task_scheduler：喂狗后按周期分派（10ms 存盘与串口收发、读按键；50ms 刷新界面；200ms C2 / C4 轮询）
- 连续 10 次收不到应答判 E-07 通讯故障

## 图类型选择
流程 + 判断分支，本应选 Mermaid，但渲染时 kroki.io 的 Mermaid 后端返回 500（连最简单的图也一样），所以改用 GraphViz（DOT），竖向排布。

## 设计说明
- 颜色：绿 = 入口，黄 = 判断，紫 = 中断，红 = 通讯故障
- 虚线表示跨区域的关系（中断置标志、通讯故障）

## 假设
- 没有展开各页面（pg_patt.c / pg_param.c / pg_sys.c）的按键处理，只画到"分派给首页或当前页"
