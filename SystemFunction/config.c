#include "config.h"
#include <stdlib.h>

/**
 * 上电初始化：从SPI Flash读取ratio和period到g_app
 * limit不存Flash，每次上电默认为0
 */
void Config_Init(void)
{
		uint8_t buf[4];

		/* 读取ratio */
		spi_flash_buffer_read(buf, FLASH_ADDR_RATIO, 4);
		float ratio = *(float *)buf;
		/* Flash擦除后全0xFF，读出来是NaN，判断一下给默认值 */
		if(ratio < 0 || ratio > 100)
				g_app.ratio = 1.0f;   // 默认变比
		else
				g_app.ratio = ratio;

		/* 读取采样周期 */
		spi_flash_buffer_read(buf, FLASH_ADDR_PERIOD, 1);
		uint8_t period = buf[0];
		if(period == 5 || period == 10 || period == 15)
				g_app.sample_period = period;
		else
				g_app.sample_period = 5;  // 默认5秒

		/* limit只在RAM，上电默认0 */
		g_app.limit = 0;

		printf("Config loaded: ratio=%.2f, period=%d, limit=%.2f\r\n",
					 g_app.ratio, g_app.sample_period, g_app.limit);
}

/**
 * "config save" 命令：将ratio写入SPI Flash
 * 注意：写之前要先擦除扇区
 */
void Config_SaveToFlash(void)
{
		uint8_t buf[4];

		/* 写ratio */
		spi_flash_sector_erase(FLASH_ADDR_RATIO);
		*(float *)buf = g_app.ratio;
		spi_flash_buffer_write(buf, FLASH_ADDR_RATIO, 4);

		/* 写采样周期 */
		spi_flash_sector_erase(FLASH_ADDR_PERIOD);
		buf[0] = g_app.sample_period;
		spi_flash_buffer_write(buf, FLASH_ADDR_PERIOD, 1);

		printf("Config saved: ratio=%.2f, period=%d\r\n",
					 g_app.ratio, g_app.sample_period);
}

/**
 * "config read" 命令：从SPI Flash读取ratio并打印
 */
void Config_ReadFromFlash(void)
{
		uint8_t buf[4];

		spi_flash_buffer_read(buf, FLASH_ADDR_RATIO, 4);
		float ratio = *(float *)buf;

		spi_flash_buffer_read(buf, FLASH_ADDR_PERIOD, 1);
		uint8_t period = buf[0];

		printf("Flash data: ratio=%.2f, period=%d\r\n", ratio, period);
		printf("RAM data: limit=%.2f\r\n", g_app.limit);
}

/**
 * "ratio" 两步命令的第二步：解析用户输入并设置ratio
 * 验证范围 0~100，超范围返回 invalid
 */
void Config_SetRatio(char *input)
{
		float val = (float)atof(input);
		if(val < 0 || val > 100)
		{
				printf("invalid\r\n");
				return;
		}
		g_app.ratio = val;
		printf("ratio set to %.2f\r\n", g_app.ratio);
}

/**
 * "limit" 两步命令的第二步：解析用户输入并设置limit
 * 验证范围 0~500，超范围返回 invalid
 * 注意：limit只存RAM，不写Flash
 */
void Config_SetLimit(char *input)
{
		float val = (float)atof(input);
		if(val < 0 || val > 500)
		{
				printf("invalid\r\n");
				return;
		}
		g_app.limit = val;
		printf("limit set to %.2f\r\n", g_app.limit);
}

