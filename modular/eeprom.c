#include "eeprom.h"
#include "globals.h"
#include "config.h"
#include "../inc/Rb57F095A.h"
#include "hw.h"

/*
 * eeprom.c
 * EEPROM 参数存储模块
 * 负责从 EEPROM 读取保存的配置参数，并在运行时写回改变的参数
 */

/*
 * load_parameters: 从 EEPROM 读取关键参数
 * - Current、Thrust、ArcSet、VrdEN、TigEN、kaiji
 * - 读取时做范围验证，防止异常 EEPROM 数据影响运行
 */
void load_parameters(void)
{
    EEADR = 11;
    EECON = 0x80;
    EECMD = 0x01;
    Temp6 = EEDAT;
    Temp6 = Temp6 << 8;
    EEADR = 10;
    EECON = 0x80;
    EECMD = 0x01;
    Temp6 |= EEDAT;

    EEADR = 9;
    EECON = 0x80;
    EECMD = 0x01;
    Temp5 = EEDAT;

    EEADR = 8;
    EECON = 0x80;
    EECMD = 0x01;
    Temp4 = EEDAT;

    EEADR = 7;
    EECON = 0x80;
    EECMD = 0x01;
    Temp3 = EEDAT;
    Temp3 = Temp3 << 8;
    EEADR = 6;
    EECON = 0x80;
    EECMD = 0x01;
    Temp3 |= EEDAT;

    EEADR = 5;
    EECON = 0x80;
    EECMD = 0x01;
    Temp2 = EEDAT;
    Temp2 = Temp2 << 8;
    EEADR = 4;
    EECON = 0x80;
    EECMD = 0x01;
    Temp2 |= EEDAT;

    EEADR = 3;
    EECON = 0x80;
    EECMD = 0x01;
    Temp1 = EEDAT;
    Temp1 = Temp1 << 8;
    EEADR = 2;
    EECON = 0x80;
    EECMD = 0x01;
    Temp1 |= EEDAT;

    if(Change)
    {
        if((Temp1 > CURRENT_MAX_220V) || (Temp1 < CURRENT_MIN)) { Current = CURRENT_MIN; }
        else { Current = Temp1; }
    }
    else
    {
        if((Temp1 > CURRENT_MAX_110V) || (Temp1 < CURRENT_MIN)) { Current = CURRENT_MIN; }
        else { Current = Temp1; }
    }
    if(Temp2 > MAXFOC) { Thrust = 0; }
    else Thrust = Temp2;
    if(Temp3 > MAXHOT) { ArcSet = 0; }
    else ArcSet = Temp3;
    if(Temp4) { VrdEN = 1; Temp4 = 1; }
    else { VrdEN = 0; }
    if(VRD_MODE == 1) VrdEN = 1;
    if((VRD_MODE == 2) || (VRD_MODE == 3)) VrdEN = 0;
    #if (TIG_ENABLE == 1)
        if(Temp5) { TigEN = 1; Temp5 = 1; }
        else { TigEN = 0; }
    #else
        TigEN = 0;
    #endif
    kaiji = Temp6;
}

static void write_eeprom_byte(unsigned char addr, unsigned char value)
{
    /* 写一个字节到 EEPROM 指定地址 */
    EEADR = addr;
    EEDAT = value;
    EECON = 0x80;
    EECMD = 0x02;
}

/*
 * save_parameters: 将发生变化的设置参数写入 EEPROM
 * - 仅在参数值改变时写入，减少 EEPROM 擦写次数
 * - 保存 Current、Thrust、ArcSet、VrdEN、TigEN、kaiji
 */
void save_parameters(void)
{
    if(Current != Temp1)
    {
        Temp1 = Current;
        write_eeprom_byte(2, (unsigned char)Temp1);
        Temp1 = Temp1 >> 8;
        write_eeprom_byte(3, (unsigned char)Temp1);
    }
    if(Thrust != Temp2)
    {
        Temp2 = Thrust;
        write_eeprom_byte(4, (unsigned char)Temp2);
        Temp2 = Temp2 >> 8;
        write_eeprom_byte(5, (unsigned char)Temp2);
    }
    if(ArcSet != Temp3)
    {
        Temp3 = ArcSet;
        write_eeprom_byte(6, (unsigned char)Temp3);
        Temp3 = Temp3 >> 8;
        write_eeprom_byte(7, (unsigned char)Temp3);
    }
    if(VrdEN != Temp4)
    {
        Temp4 = VrdEN;
        write_eeprom_byte(8, (unsigned char)Temp4);
    }
    if(TigEN != Temp5)
    {
        Temp5 = TigEN;
        write_eeprom_byte(9, (unsigned char)Temp5);
    }
    if(kaiji != Temp6)
    {
        Temp6 = kaiji;
        write_eeprom_byte(10, (unsigned char)Temp6);
        Temp6 = Temp6 >> 8;
        write_eeprom_byte(11, (unsigned char)Temp6);
    }
}
