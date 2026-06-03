#include "adc.h"
#include "hw.h"
#include "globals.h"
#include "config.h"
#include "control.h"

/*
 * adc.c
 * ADC 初始化与采样处理模块
 * 负责多个通道的数据采集、滤波、以及焊接状态机驱动
 */

void adc_init()
{
    /* ADC 采样配置 */
    ADCFG2 = 0x00;
    ADTRG = 0x30;
    ADCFG = 0xAE;
    ADCON = 0x39;
    EIE1 |= 0x80;
    ADGO = 1;
}

/*
 * adc_isr: ADC 转换完成中断服务程序
 * - 累计 SAMPLING 次采样，实现去抖滤波
 * - 自动切换 ADC 通道进行电压、电流、温度等测量
 * - 根据当前工作状态执行 TIG/MMA 过程控制
 */
void adc_isr() interrupt 13
{
    #define SAMPLING 63
    static unsigned char idata count1, count2;
    static unsigned char idata Pointer = 0;
    static unsigned long xdata Data_sum = 0x0000;
    unsigned int Temp;
    static unsigned char idata x;

    if(ADIF) ADIF = 0;

    Temp = ADRH;
    Temp = Temp << 8;
    Temp |= ADRL;
    Data_sum += Temp;

    if(Pointer++ >= SAMPLING)
    {
        Temp = ADCON & 0xF0;
        ADCON &= 0x0F;

        switch(Temp)
        {
            case 0xB0:
                /* 输出电压采样阶段 */
                Voltage = (Data_sum >> 6);
                if(x == 0) { ADCON |= 0x30; x = 1; }
                else if(x == 1) { ADCON |= 0x60; x = 2; }
                else if(x == 2) { ADCON |= 0xC0; x = 0; }

                /* 根据当前状态驱动焊机工作流程 */
                switch(State)
                {
                    case 6:
                        Q1B = 0;
                        _Current = ARC_PREP_CURRENT;
                        _ArcSet = 0;
                        _Thrust = 0;
                        if(Voltage < VOLTAGE_UNDER_THRESHOLD)
                        {
                            Sticking = 0;
                            Time = 3;
                            State++;
                        }
                        if((Standby == 0) && (STANDBY_PROTECTION_ENABLE == 1)) { Standby = STANDBY_TIMEOUT_S; }
                        else if((Standby == 1) && (STANDBY_PROTECTION_ENABLE == 1)) { State = 30; }
                        if(!TigEN) State = 1;
                        break;

                    case 7:
                        _Current = ARC_PREP_CURRENT;
                        if(Voltage > VOLTAGE_UNDER_THRESHOLD + 250)
                        {
                            if(Time == 0)
                            {
                                _Current = ARC_START_CURRENT;
                                State++;
                                Time = 60;
                            }
                        }
                        else
                        {
                            if(Sticking == 0) Sticking = TIG_ARC_PROTECT_MS;
                            else if(Sticking == 1) State = 50;
                        }
                        break;

                    case 8:
                        _Current = ARC_START_CURRENT;
                        Sticking = 0;
                        if(Time == 0)
                        {
                            _Current = Current;
                            State++;
                            count1 = 0;
                            count2 = 0;
                        }
                        else if((Voltage < VOLTAGE_UNDER_THRESHOLD) || (Voltage > VOLTAGE_OVER_THRESHOLD)) State = 6;
                        break;

                    case 9:
                        Q1B = 0;
                        _Current = Current;
                        if(Voltage < VOLT_PROTECT_THRESHOLD)
                        {
                            if(Sticking == 0) Sticking = TIG_ARC_PROTECT_MS;
                            else if(Sticking == 1) State = 50;
                        }
                        else
                        {
                            if(Voltage > VOLTAGE_OVER_THRESHOLD) { ++count1; } else { Sticking = 0; count1 = 0; }
                            if(Voltage < VOLTAGE_UNDER_THRESHOLD) { ++count2; } else { Sticking = 0; count2 = 0; }
                            if((count1 > 3) || (count2 > 3)) { State++; Time = 20; }
                        }
                        if(StartingUp == 0) { kaiji++; StartingUp = 1; TimeSave = 255; }
                        Standby = 0;
                        break;

                    case 10:
                        Q1B = 1;
                        if(Time == 0) State = 6;
                        break;

                    case 1:
                        PWMD0 = 255;
                        Standby = 0;
                        Sticking = 0;
                        if(TigEN) State = 6;
                        else State = 2;
                        break;

                    case 2:
                        Q1B = 1;
                        _Current = Current;
                        if((VrdEN == 0) || (Voltage < VRD_ACTIVATE_THRESHOLD))
                        {
                            Q1B = 0;
                            Arcing = ARC_HOLD_MS;
                            _ArcSet = ArcSet;
                            Time = 75;
                            VrdTime = 0;
                            Sticking = 0;
                            State++;
                        }
                        if((Standby == 0) && (STANDBY_PROTECTION_ENABLE == 1)) Standby = STANDBY_TIMEOUT_S;
                        else if((Standby == 1) && (STANDBY_PROTECTION_ENABLE == 1)) State = 30;
                        if(TigEN) State = 1;
                        else if(OFF_ON == 0) State = 31;
                        break;

                    case 3:
                        if(Time == 0) State++;
                        break;

                    case 4:
                        Q1B = 0;
                        _Current = Current;
                        if(Arcing == 0) { _ArcSet = 0; Arcing = 0; }
                        if(Voltage > VOLT_RUN_HIGH_THRESHOLD)
                        {
                            Arcing = ARC_HOLD_MS;
                            _ArcSet = ArcSet;
                            _Thrust = 0;
                            Sticking = 0;
                            if((VrdTime == 0) && (VrdEN == 1)) { VrdTime = VRD_COOLDOWN_MS; }
                            else if((VrdTime == 1) && (VrdEN == 1)) { State = 2; }
                            if((Standby == 0) && (STANDBY_PROTECTION_ENABLE == 1)) { Standby = STANDBY_TIMEOUT_S; }
                            else if((Standby == 1) && (STANDBY_PROTECTION_ENABLE == 1)) { State = 30; }
                            if(TigEN) State = 1;
                            else if(OFF_ON == 0) State = 31;
                        }
                        else if(Voltage < VOLT_PROTECT_THRESHOLD)
                        {
                            if(Sticking == 0) Sticking = UNDERVOLTAGE_HOLD_MS;
                            if(Sticking == 1) State = 50;
                            VrdTime = 0;
                            Standby = 0;
                        }
                        else if(Voltage < VOLT_RUN_LOW_THRESHOLD)
                        {
                            _Thrust = Thrust + 1;
                            Sticking = 0;
                            VrdTime = 0;
                            Standby = 0;
                        }
                        else if(Voltage > VOLT_RUN_MED_THRESHOLD)
                        {
                            _Thrust = 0;
                            Sticking = 0;
                            VrdTime = 0;
                            Standby = 0;
                        }
                        else
                        {
                            if(StartingUp == 0) { kaiji++; StartingUp = 1; TimeSave = 255; }
                            Sticking = 0;
                            VrdTime = 0;
                            Standby = 0;
                        }
                        break;
                }
                break;

            case 0x30:
                /* 输入电源电压采样 (110V/220V 判别) */
                Imean = (Data_sum >> 6);
                if(Imean > AC_VOLTAGE_MAX_THRESHOLD) { Change = 1; }
                if(Imean < AC_VOLTAGE_MIN_THRESHOLD) { Change = 0; }
                ADCON = (ADCON & 0x0F) | 0xB0;
                break;

            case 0x60:
                /* 内部电源电压采样 */
                Power = (Data_sum >> 10);
                ADCON = (ADCON & 0x0F) | 0xB0;
                break;

            case 0xC0:
            default:
                /* 温度传感器采样与温度换算 */
                if(Data_sum > TEMP_SENSOR_ADC_HIGH) { TEMPE = 188; }
                else if(Data_sum > 200000) { TEMPE = 0; }
                else if(Data_sum < TEMP_SENSOR_ADC_LOW) { TEMPE = 187; }
                else { TEMPE = (200000 - Data_sum) >> 10; }
                ADCON = (ADCON & 0x0F) | 0xB0;
                break;
        }

        Pointer = 0;
        Data_sum = 0x0000;
    }
    ADGO = 1;
    ADEN = 1;
    ADFM = 1;
}
