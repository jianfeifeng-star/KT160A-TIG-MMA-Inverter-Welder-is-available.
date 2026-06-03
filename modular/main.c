#include "hw.h"
#include "globals.h"
#include "io.h"
#include "adc.h"
#include "display.h"
#include "control.h"
#include "eeprom.h"

/*
 * main.c
 * 模块化程序入口文件
 * 负责系统级初始化、参数加载、主循环执行、以及参数保存
 */
void main()
{
    /*
     * 系统级引脚与时钟初始化
     * IOMUXC0: 复用控制寄存器，关闭复用以保证默认 GPIO 功能
     * SPKEY: 解除时钟门控保护
     * CKDS: 调整 MCLK 时钟分频，选择 8MHz 运行
     * EA: 关总中断，初始化完成后再打开
     */
    IOMUXC0 = 0x00;
    SPKEY = 0x36;
    CKDS |= 0x02;
    EA = 0;

    /* 硬件及模块初始化 */
    io_init();      // 端口、电源及 ADC 模拟输入初始化
    t0_init();      // 定时器 T0/T1 初始化，用于显示扫描与系统时钟
    adc_init();     // ADC 初始化并启动 ADC 中断采样
    pwm_init();     // PWM 输出配置与使能
    exint_init();   // 外部中断配置（编码器/按键输入）
    bor_lvd_init(); // 欠压复位和低电压检测初始化

    /* 读取并加载 EEPROM 中保存的用户参数 */
    load_parameters();

    /* 初始化运行状态 */
    OFF_ON = 1;     // 系统上电开启
    BootAnimMode = 1; // 0=原始开机动画，1=段亮新动画
    State = 20;     // 进入开机自检/启动显示流程
    Standby = 0;    // 休眠计时复位
    VrdTime = 0;    // VRD 冷静计时复位
    Arcing = 0;     // 热起弧计时复位
    Sticking = 0;   // 粘弧计时复位

    /* 主循环：使能中断，执行主状态机，并保存参数 */
    while(1)
    {
        EA = 1;        // 允许中断处理
        function();    // 运行低速状态机与显示、输出逻辑
        if(TimeSave == 1) // 参数修改后 1s 到期触发保存
        {
            TimeSave = 0;
            save_parameters();
        }
    }
}
