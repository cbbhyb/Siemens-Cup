#ifndef __CONFIG_H
#define __CONFIG_H

#include "HeaderFiles.h"

/* Flash 地址分配 4KB*/  
#define FLASH_ADDR_DEVICE_ID    0x000000
#define FLASH_ADDR_RATIO        0x001000
#define FLASH_ADDR_PERIOD       0x002000
#define FLASH_ADDR_BOOT_COUNT   0x003000

void Config_Init(void);           // 上电时从Flash读取ratio和period
void Config_SaveToFlash(void);    // config save命令：ratio写入Flash
void Config_ReadFromFlash(void);  // config read命令：从Flash读ratio并打印
void Config_SetRatio(char *input);  // 解析并设置ratio
void Config_SetLimit(char *input);  // 解析并设置limit

#endif
