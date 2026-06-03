#include "display.h"
#include "hw.h"

/*
 * display.c
 * 显示控制模块
 * 负责 3 位数码管数据转换、扫描刷新、闪烁灯控制与段选输出
 */

unsigned char idata DisData[3] = {255,255,255};
unsigned char idata DisLamp = 0x00;
unsigned char idata FlaLamp = 0x00;
unsigned int  idata FlaTime = 0;

/*
 * calculation: 将三位数值拆分为 3 个十进制数字
 * - Temp: 要显示的数值
 * - p: 输出缓冲区，长度至少 3
 * - x: 当为 2 时，第一个数码管保持空白
 */
void calculation(unsigned int Temp, unsigned char *p, unsigned int x)
{
    if(x == 2) { p[0] = 255; }
    else { p[0] = Temp / 100; }
    Temp = Temp % 100;
    p[1] = Temp / 10;
    Temp = Temp % 10;
    p[2] = Temp;
}

void calculation1(unsigned int Temp, unsigned char *p)
{
    p[0] = Temp / 100;
    Temp = Temp % 100;
    p[1] = Temp / 10;
    Temp = Temp % 10;
    p[2] = Temp;
}

void display_set_digits(unsigned char d0, unsigned char d1, unsigned char d2)
{
    DisData[0] = d0;
    DisData[1] = d1;
    DisData[2] = d2;
}

void display_show_value(unsigned int value, unsigned int blankLeading)
{
    calculation(value, DisData, blankLeading);
}

void display_clear(void)
{
    DisData[0] = 255;
    DisData[1] = 255;
    DisData[2] = 255;
}

/*
 * RefreshDisplay: 数码管动态扫描刷新
 * - 逐位点亮数码管 3 位和附加指示灯
 * - 使用定时器延迟实现稳定的显示周期
 */
void RefreshDisplay(void)
{
    static unsigned char DisPointer = 0;
    switch(DisPointer)
    {
        case 0:
            SegmentCode(DisData[0],0);
            A_C1 = 0;
            DisPointer++;
            break;
        case 1:
            A_C1 = 1;
            TH0 = 0xFB; TL0 = 0x1E;
            DisPointer++;
            break;
        case 2:
            SegmentCode(DisData[1],0);
            A_C2 = 0;
            DisPointer++;
            break;
        case 3:
            A_C2 = 1;
            TH0 = 0xFB; TL0 = 0x1E;
            DisPointer++;
            break;
        case 4:
            SegmentCode(DisData[2],0);
            A_C3 = 0;
            DisPointer++;
            break;
        case 5:
            A_C3 = 1;
            TH0 = 0xFB; TL0 = 0x1E;
            DisPointer++;
            break;
        case 6:
            if(FlaLamp & 0x01) { if(FlaTime > 250) PIN_C = 1; else PIN_C = 0; }
            else { if((DisLamp & 0x01)) PIN_C = 1; else PIN_C = 0; }
            if(FlaLamp & 0x02) { if(FlaTime > 250) PIN_B = 1; else PIN_B = 0; }
            else { if((DisLamp & 0x02)) PIN_B = 1; else PIN_B = 0; }
            if(FlaLamp & 0x04) { if(FlaTime > 250) PIN_F = 1; else PIN_F = 0; }
            else { if((DisLamp & 0x04)) PIN_F = 1; else PIN_F = 0; }
            if(FlaLamp & 0x08) { if(FlaTime > 250) PIN_D = 1; else PIN_D = 0; }
            else { if((DisLamp & 0x08)) PIN_D = 1; else PIN_D = 0; }
            if(FlaLamp & 0x10) { if(FlaTime > 250) PIN_E = 1; else PIN_E = 0; }
            else { if((DisLamp & 0x10)) PIN_E = 1; else PIN_E = 0; }
            if(FlaLamp & 0x20) { if(FlaTime > 250) PIN_G = 1; else PIN_G = 0; }
            else { if((DisLamp & 0x20)) PIN_G = 1; else PIN_G = 0; }
            if(FlaLamp & 0x40) { if(FlaTime > 250) PIN_A = 1; else PIN_A = 0; }
            else { if((DisLamp & 0x40)) PIN_A = 1; else PIN_A = 0; }
            if(FlaLamp & 0x80) { if(FlaTime > 250) PIN_Dp = 1; else PIN_Dp = 0; }
            else { if((DisLamp & 0x80)) PIN_Dp = 1; else PIN_Dp = 0; }
            TH0 = 0xFE; TL0 = 0xD4;
            A_C4 = 0;
            DisPointer++;
            break;
        default:
        case 7:
            A_C4 = 1;
            TH0 = 0xFB; TL0 = 0x1E;
            DisPointer = 0;
            break;
    }
}

void SegmentCode(unsigned char Segment, unsigned char spot)
{
    /* 选择小数点状态 */
    if(spot) PIN_Dp = 1; else PIN_Dp = 0;
    switch(Segment)
    {
        case 0:
            PIN_A=1;PIN_B=1;PIN_C=1;PIN_D=1;PIN_E=1;PIN_F=1;PIN_G=0;
            TH0=0xFE;TL0=0xF2;
            break;
        case 1:
            PIN_A=0;PIN_B=1;PIN_C=1;PIN_D=0;PIN_E=0;PIN_F=0;PIN_G=0;
            TH0=0xFF;TL0=0x6A;
            break;
        case 2:
            PIN_A=1;PIN_B=1;PIN_C=0;PIN_D=1;PIN_E=1;PIN_F=0;PIN_G=1;
            TH0=0xFF;TL0=0x10;
            break;
        case 3:
            PIN_A=1;PIN_B=1;PIN_C=1;PIN_D=1;PIN_E=0;PIN_F=0;PIN_G=1;
            TH0=0xFF;TL0=0x10;
            break;
        case 4:
            PIN_A=0;PIN_B=1;PIN_C=1;PIN_D=0;PIN_E=0;PIN_F=1;PIN_G=1;
            TH0=0xFF;TL0=0x2E;
            break;
        case 5:
            PIN_A=1;PIN_B=0;PIN_C=1;PIN_D=1;PIN_E=0;PIN_F=1;PIN_G=1;
            TH0=0xFF;TL0=0x10;
            break;
        case 6:
            PIN_A=1;PIN_B=0;PIN_C=1;PIN_D=1;PIN_E=1;PIN_F=1;PIN_G=1;
            TH0=0xFE;TL0=0xF2;
            break;
        case 7:
            PIN_A=1;PIN_B=1;PIN_C=1;PIN_D=0;PIN_E=0;PIN_F=0;PIN_G=0;
            TH0=0xFF;TL0=0x4C;
            break;
        case 8:
            PIN_A=1;PIN_B=1;PIN_C=1;PIN_D=1;PIN_E=1;PIN_F=1;PIN_G=1;
            TH0=0xFE;TL0=0xD4;
            break;
        case 9:
            PIN_A=1;PIN_B=1;PIN_C=1;PIN_D=1;PIN_E=0;PIN_F=1;PIN_G=1;
            TH0=0xFE;TL0=0xF2;
            break;
        case 10:
            PIN_A=1;PIN_B=0;PIN_C=0;PIN_D=1;PIN_E=1;PIN_F=1;PIN_G=1;
            TH0=0xFF;TL0=0x10;
            break;
        case 11:
            PIN_A=0;PIN_B=0;PIN_C=0;PIN_D=0;PIN_E=0;PIN_F=0;PIN_G=1;
            TH0=0xFF;TL0=0x88;
            break;
        case 12:
            PIN_A=0;PIN_B=1;PIN_C=1;PIN_D=0;PIN_E=1;PIN_F=1;PIN_G=1;
            TH0=0xFF;TL0=0x10;
            break;
        case 13:
            PIN_A=0;PIN_B=0;PIN_C=0;PIN_D=1;PIN_E=1;PIN_F=1;PIN_G=0;
            TH0=0xFF;TL0=0x4C;
            break;
        case 14:
            PIN_A=0;PIN_B=1;PIN_C=1;PIN_D=1;PIN_E=1;PIN_F=1;PIN_G=0;
            TH0=0xFF;TL0=0x10;
            break;
        case 15:
            PIN_A=1;PIN_B=0;PIN_C=0;PIN_D=1;PIN_E=1;PIN_F=1;PIN_G=0;
            TH0=0xFF;TL0=0x2E;
            break;
        case 16:
            PIN_A=1;PIN_B=0;PIN_C=0;PIN_D=0;PIN_E=0;PIN_F=0;PIN_G=0;
            TH0=0xFF;TL0=0x88;
            break;
        case 17:
            PIN_A=1;PIN_B=1;PIN_C=0;PIN_D=0;PIN_E=0;PIN_F=0;PIN_G=0;
            TH0=0xFF;TL0=0x6A;
            break;
        case 18:
            PIN_A=1;PIN_B=1;PIN_C=1;PIN_D=0;PIN_E=0;PIN_F=0;PIN_G=0;
            TH0=0xFF;TL0=0x4C;
            break;
        case 19:
            PIN_A=1;PIN_B=1;PIN_C=1;PIN_D=1;PIN_E=0;PIN_F=0;PIN_G=0;
            TH0=0xFF;TL0=0x2E;
            break;
        case 20:
            PIN_A=1;PIN_B=0;PIN_C=0;PIN_D=1;PIN_E=0;PIN_F=0;PIN_G=0;
            TH0=0xFF;TL0=0x6A;
            break;
        case 21:
            PIN_A=1;PIN_B=0;PIN_C=0;PIN_D=1;PIN_E=1;PIN_F=0;PIN_G=0;
            TH0=0xFF;TL0=0x4C;
            break;
        case 22:
            PIN_A=1;PIN_B=0;PIN_C=0;PIN_D=0;PIN_E=1;PIN_F=1;PIN_G=1;
            TH0=0xFF;TL0=0x2E;
            break;
        case 23:
            PIN_A=1;PIN_B=1;PIN_C=1;PIN_D=0;PIN_E=1;PIN_F=1;PIN_G=0;
            TH0=0xFF;TL0=0x10;
            break;
        case 24:
            PIN_A=0;PIN_B=0;PIN_C=1;PIN_D=1;PIN_E=1;PIN_F=0;PIN_G=1;
            TH0=0xFF;TL0=0x2E;
            break;
        case 25:
            PIN_A=0;PIN_B=0;PIN_C=0;PIN_D=1;PIN_E=0;PIN_F=0;PIN_G=0;
            TH0=0xFF;TL0=0x88;
            break;
        case 26:
            PIN_A=0;PIN_B=0;PIN_C=0;PIN_D=0;PIN_E=0;PIN_F=0;PIN_G=0;PIN_Dp=1;
            TH0=0xFF;TL0=0x88;
            break;
        case 30: // 仅点亮 a 段
            PIN_A=1;PIN_B=0;PIN_C=0;PIN_D=0;PIN_E=0;PIN_F=0;PIN_G=0;
            TH0=0xFE;TL0=0xD4;
            break;
        case 31: // 点亮 a b 段
            PIN_A=1;PIN_B=1;PIN_C=0;PIN_D=0;PIN_E=0;PIN_F=0;PIN_G=0;
            TH0=0xFE;TL0=0xD4;
            break;
        case 32: // 点亮 a b c 段
            PIN_A=1;PIN_B=1;PIN_C=1;PIN_D=0;PIN_E=0;PIN_F=0;PIN_G=0;
            TH0=0xFE;TL0=0xD4;
            break;
        case 33: // 点亮 a b c d 段
            PIN_A=1;PIN_B=1;PIN_C=1;PIN_D=1;PIN_E=0;PIN_F=0;PIN_G=0;
            TH0=0xFE;TL0=0xD4;
            break;
        case 34: // 点亮 a b c d e 段
            PIN_A=1;PIN_B=1;PIN_C=1;PIN_D=1;PIN_E=1;PIN_F=0;PIN_G=0;
            TH0=0xFE;TL0=0xD4;
            break;
        case 35: // 点亮 a b c d e f 段
            PIN_A=1;PIN_B=1;PIN_C=1;PIN_D=1;PIN_E=1;PIN_F=1;PIN_G=0;
            TH0=0xFE;TL0=0xD4;
            break;
        case 36: // 完整 8
            PIN_A=1;PIN_B=1;PIN_C=1;PIN_D=1;PIN_E=1;PIN_F=1;PIN_G=1;
            TH0=0xFE;TL0=0xD4;
            break;
        default:
            PIN_A=0;PIN_B=0;PIN_C=0;PIN_D=0;PIN_E=0;PIN_F=0;PIN_G=0;
            TH0=0xFF;TL0=0x88;
            break;
    }
}
