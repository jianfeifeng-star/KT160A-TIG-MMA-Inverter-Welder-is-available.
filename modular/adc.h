#ifndef MODULE_ADC_H
#define MODULE_ADC_H

/*
 * ADC 采样模块接口
 * adc_init 用于开启 ADC 并启用中断转换
 */
void adc_init(void);               // 初始化 ADC 硬件并启动中断采样

#endif // MODULE_ADC_H
