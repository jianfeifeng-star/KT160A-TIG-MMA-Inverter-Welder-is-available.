#ifndef MODULE_CONTROL_H
#define MODULE_CONTROL_H

/*
 * control.h
 * 主控制模块公共接口
 *
 * 该模块负责核心状态机调度、开机动画、运行保护、显示控制和按键逻辑。
 * 内部实现细节由 control.c 静态函数封装，尽量避免外部模块直接依赖。
 */

/*
 * function: 主状态机入口
 * - 处理系统运行状态切换、开机自检、保护报警和显示更新
 * - 由主循环周期性调用
 */
void function(void);

/*
 * Operation: 按键与设置界面处理
 * - 由 1ms 定时器中断或运行循环周期调用
 * - 管理功能键长按、短按、设置项切换、闪烁显示等
 */
void Operation(void);

#endif // MODULE_CONTROL_H
