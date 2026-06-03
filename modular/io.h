#ifndef MODULE_IO_H
#define MODULE_IO_H

/*
 * 硬件 I/O 与中断初始化接口
 * 由 io.c 实现，用于初始化 GPIO、PWM、定时器、外部中断和电源监控
 * 平台相关初始化代码集中放在此模块
 */
void io_init(void);      // 初始化 GPIO、ADC 引脚和输出封波状态
void pwm_init(void);     // 初始化 PWM 输出通道、频率与初始占空比
void t0_init(void);      // 初始化定时器 T0/T1，用于显示扫描与 1ms 系统节拍
void exint_init(void);   // 初始化外部中断，处理旋钮/按键事件
void bor_lvd_init(void); // 初始化欠压复位与低电压检测保护

#endif // MODULE_IO_H
