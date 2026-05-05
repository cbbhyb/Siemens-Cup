/************************************************************
 * 版权：2025CIMC Copyright。 
 * 文件：key.h
 * 作者: Lingyu Meng
 * 平台: 2025CIMC IHD-V04
 * 版本: Lingyu Meng     2025/2/16     V0.01    original
************************************************************/
#ifndef __KEY_H
#define __KEY_H

/************************* 头文件 *************************/

#include "HeaderFiles.h"

/************************* 宏定义 *************************/

// KEY引脚定义
#define KEY1_PIN        GPIO_PIN_3
#define KEY2_PIN        GPIO_PIN_4
#define KEY3_PIN        GPIO_PIN_5
#define KEY4_PIN        GPIO_PIN_6

// KEY端口定义
#define KEY_PORT        GPIOE
#define KEY_CLK         RCU_GPIOE
 
/************************ 变量定义 ************************/
typedef enum {
		KEY_NONE = 0,
		KEY_PRESSED, 
		KEY_LONGPRESS,
} KeyEvent;

typedef struct {
		uint32_t 			gpio_periph;
		uint32_t      pin;
		uint8_t       filter_cnt; 
		FlagStatus       stable;       // 消抖后的稳定状态 (0=按下, 1=松开)
		FlagStatus       last_stable; 
		uint32_t       press_tick;
		uint8_t       long_press;
} Key;

/************************ 函数定义 ************************/

void KEY_Init(void);									//按键初始化
uint8_t KEY_Stat(uint32_t port, uint16_t pin);		//按键状态扫描
void EXTI_PIN_Init(void);
KeyEvent KEY_Get_event(int id);
KeyEvent KEY_Scan(Key *key);
void KEY_Scan_main(void);
void KEY_Process_init(Key *key,uint32_t Key_PORT,uint32_t pin);
extern KeyEvent evt[4];
void KEY_main(void);
#endif


/****************************End*****************************/

