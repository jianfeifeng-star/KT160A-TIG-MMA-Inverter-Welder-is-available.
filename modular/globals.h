#ifndef MODULE_GLOBALS_H
#define MODULE_GLOBALS_H

#include "config.h"

/*
 * 全局变量声明
 * 这些变量在多个模块间共享，用于保存状态、输入/输出值、参数与定时器
 */
extern unsigned char code LogoData[13];                        // 开机动画或LOGO显示数据
extern unsigned char BootAnimMode;                            // 开机动画选择，0=原始动画，1=段亮新动画
extern unsigned char code curve[189];                          // 曲线查表数据
extern unsigned char code ditab[CURRENT_MAX_220V - CURRENT_MIN + 1];  // 数值显示映射表

/* 运行状态与保护计时器 */
extern unsigned char State;    // 主状态机当前状态
extern unsigned int  Standby;  // 休眠倒计时
extern unsigned int  Arcing;   // 起弧保护计时器
extern unsigned int  VrdTime;  // VRD 冷却时间
extern unsigned int  Sticking; // 粘弧保护计时器

/* 采样结果与传感器数据 */
extern unsigned int  Imean;   // 输入电源电压平均值
extern unsigned int  Voltage; // 输出电压采样结果
extern unsigned int  Power;   // 供电电压检测结果
extern unsigned int  TEMPE;   // 温度值

/* 旋钮与按键输入控制 */
extern unsigned char Key_F;      // 按键滤波状态
extern unsigned char KeySpeed;   // 旋钮速度计时器
extern unsigned int  Key_FSpeed; // 按键速度或采样窗口
extern unsigned int  Transient;  // 输入变化保持时间
extern unsigned int  HoldState;  // 按键保持时长

/* 参数设置与显示控制 */
extern unsigned char SetState; // 当前设置项索引
extern unsigned char L_Error;  // 错误指示标志
extern unsigned char OFF_ON;   // 系统开机标志
extern unsigned int  TimeON;   // 关机延时计时
extern unsigned int  Time;     // 通用倒计时
extern unsigned int  TimeSave; // 参数保存倒计时

/* 用户参数与实时工作值 */
extern unsigned int  Current;  // 目标电流值
extern unsigned int  _Current; // 实际输出电流值或内部工作电流
extern unsigned int  Temp1;    // 临时缓存 Current
extern unsigned int  Thrust;   // 推力设置值
extern unsigned int  _Thrust;  // 实际推力值
extern unsigned int  Temp2;    // 临时缓存 Thrust
extern unsigned int  ArcSet;   // 热起弧设置值
extern unsigned int  _ArcSet;  // 实际起弧电流值
extern unsigned int  Temp3;    // 临时缓存 ArcSet
extern unsigned char VrdEN;    // VRD 开关状态
extern unsigned char Temp4;    // 临时缓存 VrdEN
extern unsigned char TigEN;    // TIG 功能使能状态
extern unsigned char Temp5;    // 临时缓存 TigEN
extern unsigned int  kaiji;    // 开机计数或运行次数
extern unsigned int  Temp6;    // 临时缓存 kaiji

/* 模式与运行标志 */
extern unsigned char Change;    // 110V/220V 电压模式标志
extern unsigned char StartingUp; // 启动过程标志

#endif // MODULE_GLOBALS_H
