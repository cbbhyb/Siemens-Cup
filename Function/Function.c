/************************************************************
 * 版权：2025CIMC Copyright。 
 * 文件：Function.c
 * 作者: Lingyu Meng
 * 平台: 2025CIMC IHD-V04
 * 版本: Lingyu Meng     2025/2/16     V0.01    original
************************************************************/


/************************* 头文件 *************************/

#include "Function.h"

/************************* 宏定义 *************************/

/************************ 变量定义 ************************/

uint16_t i = 0;

/************************ 函数定义 ************************/
void nvic_config(void);


/************************************************************ 
 * Function :       System_Init
 * Comment  :       用于初始化MCU
 * Parameter:       null
 * Return   :       null
 * Author   :       Lingyu Meng
 * Date     :       2025-02-30 V0.1 original
************************************************************/

void System_Init(void)
{
	systick_config();     // 时钟配置
	LED_Init();
  KEY_Init();
  USART0_Config();
	nvic_irq_enable(USART0_IRQn, 0, 0);
	usart_interrupt_enable(USART0, USART_INT_RBNE);
//	printf("before OLED\r\n");
	OLED_Init();
//	printf("before ADC\r\n"); 
	ADC_port_init();
//	printf("before RTC\r\n");
	RTC_Init();	
	//printf("before SPI\r\n");
  spi_flash_init();
	Boot_Count_Init();
	SD_Check();
	nvic_config();		//配置中断控制器
	printf("====system init====\n\r");
	flash_id = spi_flash_read_id();
	printf("Device_ID:2025-CIMC-0x%X\n\r",flash_id);
	printf("====system ready====\n\r");
	//printf("init done\r\n");
}
/************************************************************ 
 * Function :       Init_LED_Stat
 * Comment  :       系统初始化时用LED显示状态
 * Parameter:       null
 * Return   :       null
 * Author   :       Lingyu Meng
 * Date     :       2025-03-10 V0.1 original
************************************************************/


/************************************************************ 
 * Function :       UsrFunction
 * Comment  :       用户程序功能: LED1闪烁
 * Parameter:       null
 * Return   :       null
 * Author   :       Lingyu Meng
 * Date     :       2025-02-30 V0.1 original
************************************************************/

void UsrFunction(void)
{
	while(1)
	{
		KEY_Scan_main();
		KEY_main();
		Cmd_Process();
		LED1_Blink();
		ADC_RE();
		RTC_show();
		ADC_RTC_Arise();

	}
}

void nvic_config(void)
{
    nvic_priority_group_set(NVIC_PRIGROUP_PRE1_SUB3);	// 设置中断优先级分组
    nvic_irq_enable(SDIO_IRQn,0,0);					// 使能SDIO中断，优先级为0
}

/****************************End*****************************/

