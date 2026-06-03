#include "control.h"
#include "globals.h"
#include "display.h"
#include "config.h"
#include "hw.h"

/*
 * control.c
 * 主控制模块
 * 负责焊机运行逻辑、PWM 输出、电源模式判断、状态机切换、显示信息更新
 */

static unsigned char sBootPhase = 0;         // 开机新动画阶段：0=A、1=B、2=C、3=完成
static unsigned char sBootStep = 0;          // 当前开机动画段位索引
static unsigned char sBootSequenceIndex = 0; // 开机启动序列索引

/* 内部静态函数声明：将 control.c 的核心逻辑拆分为独立功能块 */
static void update_pwm_output(void);          // 计算并写入主 PWM 输出值
static void reset_startup_state(void);        // 初始化开机进入状态的全局变量
static void handle_state_20(void);            // 开机动画与自检显示逻辑
static void handle_state_21(void);            // 开机启动提示序列逻辑
static void apply_runtime_protection(void);   // 运行期间保护条件检查与状态跳转
static void refresh_display_indicators(void); // 根据运行模式和状态更新指示灯
static void boot_animation_step(void);        // 逐位点亮 8 段的开机动画实现

static const unsigned char code startupPatterns[11][3] =
{
    {16, 255, 255},
    {16, 16, 255},
    {16, 16, 16},
    {16, 16, 17},
    {16, 16, 18},
    {16, 16, 19},
    {16, 20, 19},
    {20, 20, 19},
    {21, 20, 19},
    {15, 20, 19},
    {255, 255, 255}
};

/*
 * update_pwm_output: 根据当前设置和保护状态计算 PWM 输出值
 * - 处理推力、热起弧等模式叠加
 * - 根据电压模式选择对应 PWM 查表
 */
static void update_pwm_output(void)
{
    unsigned int Output = _Current;

    if(FOCUS_MODE == 0) Output += (_Thrust >> 1);
    else if((FOCUS_MODE == 1) && (_Thrust > 0)) Output += DEFFOC;
    if(HOT_START_MODE == 0) Output += _ArcSet;
    else if((HOT_START_MODE == 1) && (Arcing > 0)) Output += DEFHOT;

    if(Change)
    {
        if(Output > CURRENT_MAX_220V) { PWMD1 = ditab[CURRENT_MAX_220V - CURRENT_MIN]; }
        else { PWMD1 = ditab[Output - CURRENT_MIN]; }
    }
    else
    {
        if(Output > CURRENT_MAX_110V) { PWMD1 = ditab[CURRENT_MAX_220V - CURRENT_MIN]; }
        else { PWMD1 = ditab[Output - CURRENT_MIN]; }
        if(Current > CURRENT_MAX_110V) Current = CURRENT_MAX_110V;
    }
}

/*
 * reset_startup_state: 进入开机/自检流程时的状态复位
 * - 复位保护计时器、开关标志和开机动画索引
 */
static void reset_startup_state(void)
{
    OFF_ON = 1;
    State = 20;
    Standby = 0;
    VrdTime = 0;
    Arcing = 0;
    Sticking = 0;
    _Current = STARTUP_CURRENT_DEFAULT;
    sBootPhase = 0;
    sBootStep = 0;
    sBootSequenceIndex = 0;
}

/*
 * boot_animation_step: 新开机动画子流程
 * - 逐位点亮 8 的 a/b/c/d/e/f/g 段
 * - 顺序完成第 1 位、第 2 位、第 3 位后进入下一状态
 */
static void boot_animation_step(void)
{
    const unsigned char code bootSegment[7] = {30,31,32,33,34,35,36};

    switch(sBootPhase)
    {
        case 0:
            display_set_digits(bootSegment[sBootStep], 255, 255);
            Time = 120;
            if(sBootStep < 6) { sBootStep++; }
            else { sBootPhase = 1; sBootStep = 0; }
            break;
        case 1:
            display_set_digits(8, bootSegment[sBootStep], 255);
            Time = 120;
            if(sBootStep < 6) { sBootStep++; }
            else { sBootPhase = 2; sBootStep = 0; }
            break;
        case 2:
            display_set_digits(8, 8, bootSegment[sBootStep]);
            if(sBootStep < 6)
            {
                Time = 120;
                sBootStep++;
            }
            else
            {
                display_set_digits(8, 8, 8);
                sBootPhase = 3;
                Time = 100;
            }
            break;
        case 3:
            display_set_digits(8, 8, 8);
            if(Time == 0) { State++; }
            break;
        default:
            display_clear();
            break;
    }
}

/*
 * handle_state_20: 开机动画与自检显示处理
 * - BootAnimMode = 0: 原始 Logo 滚动动画
 * - BootAnimMode = 1: 新段亮动画逐位显示
 */
static void handle_state_20(void)
{
    if(Time != 0) { return; }

    OFF_ON = 1;
    Standby = 0;
    VrdTime = 0;
    Arcing = 0;
    Sticking = 0;
    DisLamp = 0xFF;

    if(BootAnimMode == 0)
    {
        unsigned char first = (sBootSequenceIndex < 13) ? LogoData[sBootSequenceIndex] : 255;
        unsigned char second = (sBootSequenceIndex + 1 < 13) ? LogoData[sBootSequenceIndex + 1] : 255;
        unsigned char third = (sBootSequenceIndex + 2 < 13) ? LogoData[sBootSequenceIndex + 2] : 255;

        display_set_digits(first, second, third);
        Time = 80;
        if(++sBootSequenceIndex > 11)
        {
            State++;
            sBootSequenceIndex = 0;
            PWMD0 = 5;
        }
    }
    else
    {
        boot_animation_step();
    }
}

/*
 * handle_state_21: 开机提示序列显示
 * - 用固定停留序列展示开机过程
 * - 期间逐步提高 PWMD0，表现加热启动节奏
 */
static void handle_state_21(void)
{
    if(Time != 0) { return; }

    if(sBootSequenceIndex == 0 && Standby == 0) { Q1B = 0; }
    if(sBootSequenceIndex == 2) { Q1B = 1; }

    display_set_digits(startupPatterns[sBootSequenceIndex][0],
                       startupPatterns[sBootSequenceIndex][1],
                       startupPatterns[sBootSequenceIndex][2]);
    Time = 50;
    ++sBootSequenceIndex;
    PWMD0 += 5;
    if(sBootSequenceIndex > 10)
    {
        State++;
        DisLamp = 0x00;
        sBootSequenceIndex = 0;
    }
}

/*
 * apply_runtime_protection: 运行时保护检查
 * - 仅在主机运行前阶段 (State < 20) 检查电源、电温与故障状态
 * - 若条件异常则直接跳转至保护错误状态
 */
static void apply_runtime_protection(void)
{
    if(State < 20)
    {
        if((Power > VOLTAGE_REFERENCE + 20) || (Power < VOLTAGE_REFERENCE - 30)) { State = 47; }
        else if(TEMPE >= 187) { State = 45; }
        else if(curve[TEMPE] > TEMP_OVER_THRESHOLD) { State = 43; }
    }
}

/*
 * refresh_display_indicators: 更新显示灯状态位
 * - 根据开机、110V/220V 模式、错误、TIG 和 VRD 状态设置指示灯
 */
static void refresh_display_indicators(void)
{
    if(OFF_ON == 0) { DisLamp = 0; return; }

    if(Change) { DisLamp |= 0x80; DisLamp &= 0xBF; }
    else { DisLamp |= 0x40; DisLamp &= 0x7F; }

    if(L_Error) DisLamp |= 0x08; else DisLamp &= 0xF7;

    if(TigEN)
    {
        DisLamp |= 0x20;
        DisLamp &= 0xE8;
    }
    else
    {
        if(VrdEN) DisLamp |= 0x01; else DisLamp &= 0xFE;
        if((Thrust) && (FOCUS_MODE == 0)) DisLamp |= 0x02; else DisLamp &= 0xFD;
        if((ArcSet) && (HOT_START_MODE == 0)) DisLamp |= 0x04; else DisLamp &= 0xFB;
        DisLamp |= 0x10;
        DisLamp &= 0xDF;
    }
}

/*
 * function: 主状态机入口
 * - 负责整个设备运行流程的调度
 * - 通过 State 切换进入自检、启动、运行、保护等不同阶段
 */
void function(void)
{
    update_pwm_output();

    switch(State)
    {
        default:
            break;
        case 0:
            reset_startup_state();
            break;
        case 50:
            /* 侦测到电弧消失，进入等待恢复状态 */
            Q1B = 1;
            if(Voltage > VOLT_PROTECT_THRESHOLD)
            {
                Q1B = 0;
                Time = 75;
                VrdTime = 0;
                Sticking = 0;
                State = 1;
            }
            if(Time == 0)
            {
                display_set_digits(25, 15, 20);
                Time = 500;
                State++;
            }
            break;
        case 51:
            Q1B = 1;
            if(Voltage > VOLT_PROTECT_THRESHOLD)
            {
                Q1B = 0;
                Time = 75;
                VrdTime = 0;
                Sticking = 0;
                State = 1;
            }
            if(Time == 0)
            {
                display_clear();
                Time = 500;
                State--;
            }
            break;
        case 20:
            /* 开机动画：原始动画或段亮新动画选择 */
            handle_state_20();
            break;
        case 21:
            handle_state_21();
            break;
        case 22:
            if(Time == 0)
            {
                if(TEMPE >= 187) { State = 45; }
                else
                {
                    calculation1(curve[TEMPE], DisData);
                    DisData[0] = 15;
                    Time = 500;
                    State++;
                    PWMD0 = 70;
                }
            }
            break;
        case 23:
            if(Time == 0)
            {
                if((Power > VOLTAGE_REFERENCE + 20) || (Power < VOLTAGE_REFERENCE - 30)) { State = 47; }
                else
                {
                    calculation1((Power / 10), DisData);
                    DisData[0] = 14;
                    Time = 540;
                    State++;
                    PWMD0 = 100;
                }
            }
            break;
        case 24:
            if(Time == 0)
            {
                if((Voltage < VOLT_PROTECT_THRESHOLD) && (Standby == 0)) { State = 41; }
                else
                {
                    calculation1(kaiji, DisData);
                    Time = 500;
                    State++;
                    PWMD0 = 110;
                }
            }
            break;
        case 25:
            if(Time == 0)
            {
                State = 1;
                PWMD0 = 250;
            }
            break;
        case 30:
            /* 保护态：输入电压异常或安全门未关闭 */
            PWMD0 = 0;
            Q1B = 1;
            if((Voltage < VRD_ACTIVATE_THRESHOLD) || (STANDBY_PROTECTION_ENABLE == 0) || (Key_F == 0x00)) { State = 21; }
            display_set_digits(11, 11, 11);
            break;
        case 31:
            PWMD0 = 0;
            Q1B = 1;
            if((TimeON == 0) && (Key_F == 0x00)) { State = 20; OFF_ON = 1; }
            if(Time == 0)
            {
                display_set_digits(255, 26, 255);
                Time = 500;
                State++;
            }
            break;
        case 32:
            PWMD0 = 0;
            Q1B = 1;
            if((TimeON == 0) && (Key_F == 0x00)) { State = 20; OFF_ON = 1; }
            if(Time == 0)
            {
                display_clear();
                Time = 500;
                State--;
            }
            break;
        case 41:
            /* 低电压故障 -> 显示错误代码并停止输出 */
            if(Time == 0)
            {
                PWMD0 = 0;
                Q1B = 1;
                Time = 500;
                State++;
                display_set_digits(10, 0, 1);
                L_Error = 1;
            }
            break;
        case 42:
            if(Time == 0)
            {
                Time = 500;
                State--;
                display_clear();
            }
            break;
        case 43:
            if(Time == 0)
            {
                Q1B = 1;
                Time = 500;
                State++;
                display_set_digits(10, 0, 2);
                L_Error = 1;
                if(curve[TEMPE] < TEMP_RECOVER_THRESHOLD) { State = 2; L_Error = 0; }
            }
            break;
        case 44:
            if(Time == 0)
            {
                Time = 500;
                State--;
                calculation1(curve[TEMPE], DisData);
                DisData[0] = 15;
            }
            break;
        case 45:
            if(Time == 0)
            {
                Q1B = 1;
                Time = 500;
                State++;
                display_set_digits(10, 0, 3);
                /* Debug: also show raw TEMPE numeric to help trace E03 source */
                calculation(TEMPE, DisData, 3);
                L_Error = 1;
            }
            break;
        case 46:
            if(Time == 0)
            {
                Time = 500;
                State--;
                display_clear();
            }
            break;
        case 47:
            if(Time == 0)
            {
                PWMD0 = 0;
                Q1B = 1;
                Time = 500;
                State++;
                display_set_digits(10, 0, 4);
                L_Error = 1;
            }
            break;
        case 48:
            if(Time == 0)
            {
                Time = 500;
                State--;
                calculation1((Power / 10), DisData);
                DisData[0] = 14;
            }
            break;
    }

    apply_runtime_protection();
    refresh_display_indicators();
}

/*
 * Operation: 按键与设置界面处理函数
 * - 检测功能键长按/短按，切换显示设置项
 * - 处理 TIG/MMA 功能开关、VRD 模式开关、显示闪烁状态
 */
void Operation(void)
{
    if(HoldState) { HoldState--; } else { SetState = 0; }
    if(Key_F == 0xF0)
    {
        if(TigEN) SetState = 0;
        else
        {
            switch(SetState)
            {
                default:
                case 0:
                    if(HOT_START_MODE == 0) SetState = 1;
                    else if(FOCUS_MODE == 0) SetState = 2;
                    else if(VRD_MODE != 3) SetState = 3;
                    break;
                case 1:
                    if(FOCUS_MODE == 0) SetState = 2;
                    else if(VRD_MODE != 3) SetState = 3;
                    else SetState = 0;
                    break;
                case 2:
                    if(VRD_MODE != 3) SetState = 3;
                    else SetState = 0;
                    break;
                case 3:
                    SetState = 0;
                    break;
            }
        }
        TimeSave = 5000;
        HoldState = 5000;
        Standby = 0;
    }
    else if(Key_F == 0x00)
    {
        if(++Key_FSpeed > 1200)
        {
            Key_FSpeed = 0;
            #if (TIG_ENABLE == 1)
                TigEN = !TigEN;
                OFF_ON = 1;
            #else
                TigEN = 0;
                OFF_ON = 0;
                TimeON = 2000;
            #endif
        }
        else if(Key_FSpeed == 300) { SetState = 0; }
    }
    else Key_FSpeed = 0;

    switch(SetState)
    {
        default:
        case 0:
            FlaLamp = 0;
            calculation(Current, DisData, 3);
            SetState = 0;
            break;
        case 1:
            FlaLamp = 4;
            calculation(ArcSet, DisData, 2);
            break;
        case 2:
            FlaLamp = 2;
            calculation(Thrust, DisData, 2);
            break;
        case 3:
            FlaLamp = 1;
            if(VrdEN) { DisData[0] = 255; DisData[1] = 0; DisData[2] = 23; }
            else { DisData[0] = 0; DisData[1] = 22; DisData[2] = 22; }
            break;
    }
}
