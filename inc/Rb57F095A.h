 /*
*********************************************************
* 文件名: Rb57F095A.h
* 描述: Rb57F095A MCU 外设寄存器与位定义
*      本头文件用于映射芯片特殊功能寄存器、IO 端口、定时器、中断和 PWM 等硬件资源
* 作者: ZhangYong
* 时间: 2018.6.8
* 版本: V0.1.0
*********************************************************
*/

#ifndef _RB57F095A_H
#define _RB57F095A_H

//#define assembly

#ifndef assembly
typedef volatile unsigned char xdata vxu8;
#endif

/****************************
*sys
*****************************/
sfr PCON   = 0x87;
sfr RSTFLG = 0xEF;	 
sfr SP     = 0x81;
sfr DPL    = 0x82;
sfr DPH    = 0x83;
sfr DPSEL  = 0x84;
sfr RIADRH = 0x85;
sfr PSW    = 0xD0;
sfr ACC    = 0xE0;							  
sfr B      = 0xF0;
#ifdef assembly
  PDCFG     EQU    0FF02H
#else
  #define PDCFG   (*(vxu8 *)0xFF02)
#endif

/****************************
*INTC
*****************************/
sfr IE       = 0xA8;
sfr IP       = 0xB8;
sfr EIE1     = 0xE6;
sfr EIE2     = 0xF6;
sfr EIP1     = 0xE7;
sfr EIP2     = 0xF7;
sfr INTCON0 = 0xE4;
sfr INTCON1 = 0xE5;

sbit EA  = IE^7;
sbit ET2 = IE^5;
sbit ES  = IE^4;
sbit ET1 = IE^3;
sbit EX1 = IE^2;
sbit ET0 = IE^1;
sbit EX0 = IE^0;

sbit PS  = IP^4;
sbit PT1 = IP^3;
sbit PX1 = IP^2;
sbit PT0 = IP^1;
sbit PX0 = IP^0;
/****************************
*CKMU
*****************************/
sfr CKEN   = 0xB1;
sfr LCRYCFG	=	0XA9;
sfr CKSS   = 0xB2;
sfr CKDS   = 0xB4;
sfr IHRCTD   = 0xB3;
sfr IHRCTD1  = 0XB6;
sfr SPKEY  = 0xB7;

#ifdef assembly
  PCGCFG0    EQU    0FF20H
  CKOCFG    EQU    0FF3FH
#else
  #define PCGCFG0  (*(vxu8 *)0xFF20)
  #define CKOCFG  (*(vxu8 *)0xFF3F)
#endif

/****************************
*PMU
*****************************/
sfr  LVDCON = 0xED;
sfr  BORCON = 0xEE;
sfr  VBGTD  = 0xD1;

/****************************
*IO PORT
*****************************/
sfr P0  =  0x80; 
sfr P1  =  0x90;
sfr P2	=  0XA0;
sfr P3  =  0xB0;

sfr P0DPL  =  0xA4;
sfr P1DPL  =  0xA5;
sfr P2DPL  =  0xA6;
sfr P3DPL  =  0xA7;
sfr P1DPH  =  0xF2;
sfr P2DPH  =  0XF3;
sfr P3DPH  =  0xF4;

#ifdef assembly
  P0AMEN   EQU    0FF30H
	P1AMEN   EQU    0FF31H
	P2AMEN   EQU    0FF32H
	P3AMEN   EQU    0FF33H
  
  P0SL		EQU		0FF38H
  P1SL     EQU    0FF39H
  P2SL     EQU    0FF3AH
  P3SL     EQU    0FF3BH
  
  IOMUXC0 EQU    0FF48H
  IOMUXC1 EQU    0FF49H
  IOMUXC2 EQU    0FF4AH
  IOMUXC3 EQU    0FF4BH
#else
  #define P0AMEN  (*(vxu8 *)0xFF30)
  #define P1AMEN  (*(vxu8 *)0xFF31)
  #define P2AMEN  (*(vxu8 *)0xFF32)
	#define P3AMEN  (*(vxu8 *)0xFF33)
	
	#define P0SL    (*(vxu8 *)0xFF38)
	#define P1SL    (*(vxu8 *)0xFF39)
	#define P2SL    (*(vxu8 *)0xFF3A)
	#define P3SL    (*(vxu8 *)0xFF3B)
	
  #define IOMUXC0 (*(vxu8 *)0xFF48)
  #define IOMUXC1 (*(vxu8 *)0xFF49)
  #define IOMUXC2 (*(vxu8 *)0xFF4A)
  #define IOMUXC3 (*(vxu8 *)0xFF4B)
#endif

sbit P00 = P0^0;
sbit P01 = P0^1;
sbit P02 = P0^2;
sbit P03 = P0^3;

sbit P10 = P1^0;
sbit P11 = P1^1;
sbit P12 = P1^2;
sbit P13 = P1^3;
sbit P14 = P1^4;
sbit P15 = P1^5;
sbit P16 = P1^6;

sbit P23 = P2^3;
sbit P24 = P2^4;
sbit P25 = P2^5;

sbit P30 = P3^0;
sbit P31 = P3^1;
sbit P32 = P3^2;
sbit P33 = P3^3;
sbit P34 = P3^4;
sbit P35 = P3^5;
sbit P36 = P3^6;
sbit P37 = P3^7;


/****************************
*wdt
*****************************/
sfr  WDTEN0  =  0xFD;
sfr  WDTEN1  =  0xFE;
sfr  WDTCON  =  0xFF;

/****************************
*T0/T1
*****************************/
sfr TCON = 0x88;
sfr TMOD = 0x89;
sfr TL0  = 0x8A;
sfr TL1  = 0x8B;
sfr TH0  = 0x8C;
sfr TH1  = 0x8D;
#ifdef assembly
  TIMPRS    EQU    0FF1BH
  TIMOEN    EQU    0FF1EH
#else
  #define TIMPRS  (*(vxu8 *)0xFF1B)
  #define TIMOEN   (*(vxu8*)0xFF1E)
#endif


sbit TF1 = TCON^7;
sbit TR1 = TCON^6;
sbit TF0 = TCON^5;
sbit TR0 = TCON^4;
sbit IE1 = TCON^3;
sbit IT1 = TCON^2;
sbit IE0 = TCON^1;
sbit IT0 = TCON^0;

/****************************
*UART
*****************************/
sfr SCON = 0x98;
sfr SBUF = 0x99;
sfr BRCON = 0x8E;
sfr BRTIM = 0x8F;

sbit SM0 = SCON^7;
sbit SM1 = SCON^6;
sbit SM2 = SCON^5;
sbit REN = SCON^4;
sbit TB8 = SCON^3;
sbit RB8 = SCON^2;
sbit TI  = SCON^1;
sbit RI  = SCON^0;


/****************************
*I2C
*****************************/
sfr I2CCON = 0XC0;
sfr I2CDAT = 0XC1;
sfr I2CADR = 0XC2;
sfr I2CSTA = 0XC3;

sbit  CR0        = I2CCON^0;
sbit  CR1        = I2CCON^1;
sbit  ACK        = I2CCON^2;
sbit  I2CINTF    = I2CCON^3;
sbit  STO   = I2CCON^4;
sbit  STA   = I2CCON^5;
sbit  I2CEN = I2CCON^6;
sbit  CR2   = I2CCON^7;


/****************************
*keyin
*****************************/
sfr KINFLG = 0xAF;

#ifdef assembly
  KINEN0    EQU    0FF28H
  KINPS0    EQU    0FF29H
  KINEN2    EQU    0FF2CH
  KINPS2    EQU    0FF2DH
#else
  #define KINEN0  (*(vxu8 *)0xFF28) 
  #define KINPS0  (*(vxu8 *)0xFF29)
  #define KINEN2  (*(vxu8 *)0xFF2C) 
  #define KINPS2  (*(vxu8 *)0xFF2D)
#endif


/****************************
*WT
*****************************/
sfr WTCON = 0xC9;

#ifdef assembly
  WTCNT    EQU    0FF0BH
#else
  #define WTCNT  (*(vxu8 *)0xFF0B)
#endif


/****************************
*adc
*****************************/
sfr ADCON = 0xE8;
sfr ADRL  = 0xE9;
sfr ADRH  = 0xEA;

sbit ADCHS3 = ADCON^7;
sbit ADCHS2 = ADCON^6;
sbit ADCHS1 = ADCON^5;
sbit ADCHS0 = ADCON^4;
sbit ADEN = ADCON^3;
sbit ADGO = ADCON^2;
sbit EOC  = ADCON^2;
sbit ADIF = ADCON^1;
sbit ADFM = ADCON^0;

#ifdef assembly
  ADCFG    EQU    0FF3EH
  ADCFG2    EQU    0FF36H
  ADTRG    EQU    0FF4EH

#else
  #define ADCFG  (*(vxu8 *)0xFF3E)
  #define ADCFG2  (*(vxu8 *)0xFF36)
  #define ADTRG  (*(vxu8 *)0xFF4E)
 
#endif


/****************************
*RAM
*****************************/
sfr FLSCON = 0XC7;

/****************************
*EEPROM
*****************************/
sfr EECMD = 0XD4;
sfr EECON = 0XD5;
sfr EEADR = 0XD6;
sfr EEDAT = 0XD7;

/****************************
*PWM
*****************************/

sfr PWMP = 0X93;
sfr PWMD1 = 0X94;
sfr PWMD0 = 0X95;

#ifdef assembly
  PWMCON EQU 0FF80H
  PWMCFG EQU 0FF81H
  PWMPSC EQU 0FF86H

#else
  #define PWMCON  (*(vxu8 *)0xFF80)
  #define PWMCFG  (*(vxu8 *)0xFF81)
  #define PWMPSC  (*(vxu8 *)0xFF86)
 
#endif

#endif