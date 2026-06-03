#ifndef MODULE_CONFIG_H
#define MODULE_CONFIG_H

/*
 * config.h
 * 运行模式与参数配置宏定义
 *
 * 本文件将所有参数门限、功能开关和定时器常量集中管理，
 * 便于移植到新硬件平台时只调整这一层。
 */

/* 推力控制模式设置 */
#define FOCUS_MODE                 2   // 0=界面控制推力 1=默认叠加推力 2=强制关闭推力
#define MAXFOC                     99  // 推力最大可调值
#define DEFFOC                     40  // FOCUS_MODE=1 时默认推力值
#define FOCNO                      FOCUS_MODE // 兼容旧常量名

/* 热起弧控制模式设置 */
#define HOT_START_MODE             1   // 0=界面控制热起弧 1=默认热起弧 2=强制关闭热起弧
#define MAXHOT                     99  // 热起弧最大可调值
#define DEFHOT                     60  // HOT_START_MODE=1 时默认热起弧值
#define HOTNO                      HOT_START_MODE // 兼容旧常量名

/* VRD / TIG 功能开关 */
#define VRD_MODE                   0   // 0=用户可控 1=强制开启 2=强制关闭(可查看) 3=强制关闭(不可查看)
#define TIG_ENABLE                 1   // 1=允许 TIG 功能 0=屏蔽 TIG 功能
#define VRDNO                      VRD_MODE // 兼容旧常量名
#define TIGNO                      TIG_ENABLE // 兼容旧常量名

/* TIG 相关阈值：AC 电压单位 0.01V，电流单位 1A */
#define VOLTAGE_OVER_THRESHOLD     4000 // 25V 过压阈值
#define VOLTAGE_UNDER_THRESHOLD    600  // 8V 欠压阈值
#define ARC_PREP_CURRENT           65   // 起弧前扫弧电流
#define ARC_START_CURRENT          70   // 起弧电流
#define TIG_ARC_PROTECT_MS         2000 // TIG 起弧保护时间，单位 ms
#define U25V                       VOLTAGE_OVER_THRESHOLD // 兼容旧常量名
#define U08V                       VOLTAGE_UNDER_THRESHOLD // 兼容旧常量名
#define SCRAPE                     ARC_PREP_CURRENT // 兼容旧常量名
#define ARCING                     ARC_START_CURRENT // 兼容旧常量名
#define TIME4                      TIG_ARC_PROTECT_MS // 兼容旧常量名

/* 按键/旋钮调节速度参数 */
#define KEY_REPEAT_THRESHOLD       80   // 快速调节阈值，按键抖动保持计数
#define ENCODER_STEP               3    // 旋钮调整步进值
#define QUICKKEY                   KEY_REPEAT_THRESHOLD // 兼容旧常量名
#define WIDTHKEY                   ENCODER_STEP // 兼容旧常量名

/* 输出电流显示范围 */
#define CURRENT_MAX_220V           160 // 220V 模式最大显示值
#define CURRENT_MAX_110V           120 // 110V 模式最大显示值
#define CURRENT_MIN                20  // 最小显示值
#define MAXVALUE220V               CURRENT_MAX_220V // 兼容旧常量名
#define MAXVALUE110V               CURRENT_MAX_110V // 兼容旧常量名
#define MINVALUE                   CURRENT_MIN // 兼容旧常量名

/* 自检与保护门限 */
#define STARTUP_CURRENT_DEFAULT    10      // 启动时默认工作电流
#define VOLTAGE_REFERENCE          155     // 供电电压正常值参考
#define TEMP_OVER_THRESHOLD        99      // 温度过高门限
#define TEMP_RECOVER_THRESHOLD     60      // 温度恢复门限
#define TEMP_SENSOR_ADC_HIGH       260249  // 温度传感器 ADC 高端截断
#define TEMP_SENSOR_ADC_LOW        10000   // 温度传感器 ADC 低端截断
#define LIMIT                      STARTUP_CURRENT_DEFAULT // 兼容旧常量名
#define POWER                      VOLTAGE_REFERENCE // 兼容旧常量名
#define THERMOC                   TEMP_OVER_THRESHOLD // 兼容旧常量名
#define THERMIN                   TEMP_RECOVER_THRESHOLD // 兼容旧常量名
#define THERMOC_SNAP              TEMP_SENSOR_ADC_HIGH // 兼容旧常量名
#define THERMOC_DIRE              TEMP_SENSOR_ADC_LOW // 兼容旧常量名

/* 电源电压判别门限 */
#define AC_VOLTAGE_MIN_THRESHOLD   2000 // 110V 判断阈值
#define AC_VOLTAGE_MAX_THRESHOLD   3000 // 220V 判断阈值
#define AC110V                    AC_VOLTAGE_MIN_THRESHOLD // 兼容旧常量名
#define AC220V                    AC_VOLTAGE_MAX_THRESHOLD // 兼容旧常量名

/* 休眠/待机功能 */
#define STANDBY_PROTECTION_ENABLE  1    // 1=启用休眠保护 0=禁用
#define STANDBY_TIMEOUT_S          1800 // 休眠倒计时，单位 s
#define GUARD2EN                   STANDBY_PROTECTION_ENABLE // 兼容旧常量名
#define STANDBY                   STANDBY_TIMEOUT_S // 兼容旧常量名

/* 焊接状态判断电压 */
#define VOLT_RUN_HIGH_THRESHOLD    3800 // 38V 运行判断
#define VOLT_RUN_MED_THRESHOLD     2000 // 20V 运行判断
#define VOLT_RUN_LOW_THRESHOLD     1400 // 14V 运行判断
#define VOLT_PROTECT_THRESHOLD     1000 // 5V 欠压保护判断
#define VRD_ACTIVATE_THRESHOLD     800  // 13V VRD 判断
#define U38V                      VOLT_RUN_HIGH_THRESHOLD // 兼容旧常量名
#define U20V                      VOLT_RUN_MED_THRESHOLD // 兼容旧常量名
#define U14V                      VOLT_RUN_LOW_THRESHOLD // 兼容旧常量名
#define U05V                      VOLT_PROTECT_THRESHOLD // 兼容旧常量名
#define U13V                      VRD_ACTIVATE_THRESHOLD // 兼容旧常量名

/* 系统延时常量，单位 ms */
#define VRD_COOLDOWN_MS            990
#define UNDERVOLTAGE_HOLD_MS       1000
#define ARC_HOLD_MS                300
#define TIME3                      VRD_COOLDOWN_MS // 兼容旧常量名
#define TIME2                      UNDERVOLTAGE_HOLD_MS // 兼容旧常量名
#define TIME1                      ARC_HOLD_MS // 兼容旧常量名

#endif // MODULE_CONFIG_H
