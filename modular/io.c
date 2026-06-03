#include "io.h"
#include "hw.h"
#include "globals.h"
#include "display.h"
#include "control.h"
#include "config.h"

/*
 * io.c
 * 硬件 I/O、PWM、定时器、外部中断及低压检测模块
 */

/*
 * io_init: 端口和 ADC 引脚初始化
 * - 关闭所有数码管位选输出
 * - 初始化各端口的双向口和模拟输入控制寄存器
 * - 上电默认封波，避免开机瞬间输出
 */
void io_init()
{
    A_C1 = 1;
    A_C2 = 1;
    A_C3 = 1;
    A_C4 = 1;

    P0DPL = 0x2A;
    P1DPH = 0x20;
    P1DPL = 0x96;
    P2DPH = 0x02;
    P2DPL = 0x80;
    P3DPH = 0xAA;
    P3DPL = 0x9A;

    P0AMEN = 0x08;
    P1AMEN = 0x30;
    P2AMEN = 0x20;

    Q1B = 1; // 默认封波，禁止输出
}

/*
 * pwm_init: PWM 输出配置
 * - 使能 PWM 通道
 * - 设定 PWM 时基、分频和周期
 * - 初始化风扇和主 PWM 占空比为 0
 */
void pwm_init()
{
    IOMUXC1 |= 0x02; // PWM0 输出复用到 P00
    IOMUXC3 |= 0x08; // PWM11 输出复用到 P10

    PWMCFG = 0x01;   // PWM 时基选择 IHRCCLK
    PWMPSC = 4;      // PWM 分频 5
    PWMP = 0xFF;     // PWM 周期 256

    PWMD0 = 0;       // 风扇 PWM 初始 0
    PWMD1 = 0;       // 主 PWM 初始 0

    PWMCON &= 0xF8;  // 清除死区设置
    PWMCON |= 0x10;  // PWM11 反相输出
    PWMCON |= 0x80;  // 使能 PWM
}

/*
 * t0_init: 定时器 T0/T1 初始化
 * - T0 用于显示刷新扫描
 * - T1 用于 1ms 系统时钟与按键轮询
 */
void t0_init()
{
    TIMPRS = 0x33;
    TMOD = 0x11;
    TCON = 0;
    TH0 = 0xF8;
    TL0 = 0x30;
    TH1 = 0xFE;
    TL1 = 0x0C;
    IE = 0x0A;  // 允许 T0 和 T1 中断
    TCON = 0x50;
    PT0 = 1;    // T0 高优先级
}

/*
 * exint_init: 外部中断 INT2 配置
 * - 主要用于编码器/旋钮输入检测
 */
void exint_init()
{
    INTCON1 |= 0x10; // INT2 下降沿触发
    EIE2 |= 0x02;    // 允许 EX2 中断
}

/*
 * bor_lvd_init: 欠压复位与低压检测配置
 * - 弱电压、掉电时触发中断保护
 */
void bor_lvd_init()
{
    BORCON |= 0x09;  // 设置 BOR 复位阈值
    LVDCON |= 0x03;  // 设置 LVD 低压检测阈值
    EIE1 |= 0x08;    // 允许 LVD 中断
}

/*
 * int1_isr: 外部中断服务函数
 * - 响应编码器旋转输入
 * - 支持快/慢速调节
 * - 根据当前 SetState 更新 Current/ArcSet/Thrust/VRD 开关
 */
void int1_isr() interrupt 15
{
    INTCON1 &= 0xFE;
    INTCON1 &= 0xFE; // 双缓冲清标志

    if(Transient)
    {
        if((K_B == 1) && (K_A == 0))
        {
            // 编码器反转：增加数值
            if(KeySpeed)
            {
                // 快速调节
                switch(SetState)
                {
                    default:
                    case 0:
                        if(Change)
                        {
                            if(Current < (CURRENT_MAX_220V - ENCODER_STEP)) Current += ENCODER_STEP;
                            else if(Current < CURRENT_MAX_220V) Current++;
                        }
                        else
                        {
                            if(Current < (CURRENT_MAX_110V - ENCODER_STEP)) Current += ENCODER_STEP;
                            else if(Current < CURRENT_MAX_110V) Current++;
                        }
                        break;
                    case 1:
                        if(ArcSet < (MAXHOT - ENCODER_STEP)) ArcSet += ENCODER_STEP;
                        else if(ArcSet < MAXHOT) ArcSet++;
                        break;
                    case 2:
                        if(Thrust < (MAXFOC - ENCODER_STEP)) Thrust += ENCODER_STEP;
                        else if(Thrust < MAXFOC) Thrust++;
                        break;
                }
            }
            else
            {
                // 慢速调节
                switch(SetState)
                {
                    default:
                    case 0:
                        if(Change) { if(Current < CURRENT_MAX_220V) Current++; }
                        else { if(Current < CURRENT_MAX_110V) Current++; }
                        break;
                    case 1:
                        if(ArcSet < 99) ArcSet++;
                        break;
                    case 2:
                        if(Thrust < 99) Thrust++;
                        break;
                    case 3:
                        if(VRD_MODE == 0) VrdEN = !VrdEN;
                        break;
                }
            }
        }
        else if((K_B == 0) && (K_A == 0))
        {
            // 编码器正转：减少数值
            if(KeySpeed)
            {
                switch(SetState)
                {
                    default:
                    case 0:
                        if(Current > (CURRENT_MIN + ENCODER_STEP)) Current -= ENCODER_STEP;
                        else if(Current > CURRENT_MIN) Current--;
                        break;
                    case 1:
                        if(ArcSet > ENCODER_STEP) ArcSet -= ENCODER_STEP;
                        else if(ArcSet) ArcSet--;
                        break;
                    case 2:
                        if(Thrust > ENCODER_STEP) Thrust -= ENCODER_STEP;
                        else if(Thrust) Thrust--;
                        break;
                }
            }
            else
            {
                switch(SetState)
                {
                    default:
                    case 0:
                        if(Current > CURRENT_MIN) Current--;
                        break;
                    case 1:
                        if(ArcSet) ArcSet--;
                        break;
                    case 2:
                        if(Thrust) Thrust--;
                        break;
                    case 3:
                        if(VRD_MODE == 0) VrdEN = !VrdEN;
                        break;
                }
            }
        }
    }

    /* 按键调节后，重新激活显示保持/参数保存定时 */
    KeySpeed = KEY_REPEAT_THRESHOLD;
    Transient = 800;
    TimeSave = 5000;
    HoldState = 5000;
    Standby = 0;
}

/*
 * t0_isr: 定时器 0 中断
 * - 在中断中轮询显示刷新，提高数码管扫描稳定性
 */
void t0_isr() interrupt 1
{
    TR0 = 0;
    RefreshDisplay();
    TR0 = 1;
}

/*
 * t1_isr: 定时器 1 中断
 * - 执行 1ms 系统节拍
 * - 键盘状态处理，休眠倒计时，显示闪烁计时
 * - 仅当 State < 20 时调用 Operation()，进入参数设置页面
 */
void t1_isr() interrupt 3
{
    static unsigned int Second;
    TR1 = 0;

    Key_F = (Key_F << 1) | K2;
    if(KeySpeed) KeySpeed--;

    if(State < 20) { Operation(); }
    if(Second) Second--;
    else
    {
        if(Standby > 1) Standby--;
        Second = 1000;
    }

    if(Time) Time--;
    if(Arcing) Arcing--;
    if(TimeON) TimeON--;
    if(VrdTime > 1) VrdTime--;
    if(Sticking > 1) Sticking--;
    if(TimeSave > 1) TimeSave--;
    if(FlaTime) FlaTime--; else FlaTime = 500;

    TH1 = 0xFE;
    TL1 = 0x0C;
    TR1 = 1;
}

/*
 * lvd_isr: 低压检测/复位中断
 * - 出现低压时立即关闭显示位，作为保护指示
 */
void lvd_isr() interrupt 9
{
    A_C1 = 1;
    A_C2 = 1;
    A_C3 = 1;
}
