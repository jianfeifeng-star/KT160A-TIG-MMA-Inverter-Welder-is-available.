#ifndef MODULE_DISPLAY_H
#define MODULE_DISPLAY_H

/*
 * 数码管显示模块接口
 * 提供数值分隔、动态扫描和段选控制函数
 */
extern unsigned char idata DisData[3]; // 三位数码管显示缓存
extern unsigned char idata DisLamp;    // 显示指示灯状态位
extern unsigned char idata FlaLamp;    // 闪烁指示灯控制位图
extern unsigned int  idata FlaTime;    // 闪烁时间计数

void RefreshDisplay(void);                                  // 数码管扫描刷新函数
void SegmentCode(unsigned char Segment, unsigned char spot); // 写入指定数字段码并控制小数点
void calculation(unsigned int Temp, unsigned char *p, unsigned int x); // 将数值拆分为 3 位
void calculation1(unsigned int Temp, unsigned char *p);      // 常规数值拆分为 3 位

void display_set_digits(unsigned char d0, unsigned char d1, unsigned char d2); // 设置三位数码管显示值
void display_show_value(unsigned int value, unsigned int blankLeading);         // 显示数字值并自动拆分
void display_clear(void);                                                      // 清空三位显示

#endif // MODULE_DISPLAY_H
