#ifndef MODULE_EEPROM_H
#define MODULE_EEPROM_H

/*
 * EEPROM 参数存储接口
 * 负责从 EEPROM 加载配置，并在运行时保存修改后的参数
 */
void load_parameters(void); // 读取 EEPROM 中保存的配置参数
void save_parameters(void); // 将修改后的参数写回 EEPROM

#endif // MODULE_EEPROM_H
