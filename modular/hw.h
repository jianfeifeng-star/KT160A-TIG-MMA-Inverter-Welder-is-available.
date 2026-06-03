#ifndef MODULE_HW_H
#define MODULE_HW_H

#include "../inc/Rb57F095A.h"

/*
 * 硬件引脚定义
 * 平台相关引脚与板级控制集中管理
 * 通过 sbit 映射数码管位选、段选、按键与功率管控制引脚
 */
sbit A_C1 = P1^6; // 数码管位选 1
sbit A_C2 = P2^3; // 数码管位选 2
sbit A_C3 = P3^3; // 数码管位选 3
sbit A_C4 = P3^5; // 数码管附加指示灯位选

sbit PIN_A = P3^0; // 数码管段 A
sbit PIN_B = P3^7; // 数码管段 B
sbit PIN_C = P1^3; // 数码管段 C
sbit PIN_D = P3^1; // 数码管段 D
sbit PIN_E = P2^4; // 数码管段 E
sbit PIN_F = P0^1; // 数码管段 F
sbit PIN_G = P3^6; // 数码管段 G
sbit PIN_Dp = P3^4; // 数码管小数点

sbit K_A = P1^2; // 旋钮/按键 A 相
sbit K2  = P3^2; // 按键输入 K2
sbit K_B = P1^1; // 旋钮/按键 B 相
sbit Q1B = P0^2; // 功率管输出封波控制引脚

#endif // MODULE_HW_H
