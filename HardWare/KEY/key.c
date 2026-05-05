/************************************************************
 * 版权：2025CIMC Copyright。 
 * 文件：key.c
 * 作者: Lingyu Meng
 * 平台: 2025CIMC IHD-V04
 * 版本: Lingyu Meng     2025/2/16     V0.01    original
************************************************************/

/************************* 头文件 *************************/

#include "key.h" 

#define KEY_STEP_MS  10     
 

static SoftTimer  key_timer;
KeyEvent evt[4];
static Key key1,key2,key3,key4;
#define DEBOUNCE_COUNT 4
/************************ 全局变量定义 ************************/


/************************************************************ 
 * Function :       KEY_Init
 * Comment  :       用于初始化LED端口
 * Parameter:       null
 * Return   :       null
 * Author   :       Lingyu Meng
 * Date     :       2025-02-30 V0.1 original
************************************************************/

void KEY_Init(void)
{
	
    rcu_periph_clock_enable(KEY_CLK);								// 初始化KEY总线时钟
    
    gpio_mode_set(KEY_PORT, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP,
                 KEY1_PIN | KEY2_PIN | KEY3_PIN | KEY4_PIN);		//配置GPIO模式为输入
		SoftTimer_Init(&key_timer,KEY_STEP_MS);
		KEY_Process_init(&key1,KEY_PORT,KEY1_PIN);
		KEY_Process_init(&key2,KEY_PORT,KEY2_PIN);
		KEY_Process_init(&key3,KEY_PORT,KEY3_PIN);
		KEY_Process_init(&key4,KEY_PORT,KEY4_PIN);
	
}

void KEY_Process_init(Key *key,uint32_t Key_PORT,uint32_t pin)
{
		key->gpio_periph = Key_PORT;
		key->pin = pin;
		key->filter_cnt = 0;
		key->press_tick = 0;
		key->stable = 1;
		key->last_stable = 1;
		key->long_press = 0;
}

void KEY_Scan_main(void)
{
		if(SoftTimer_Check(&key_timer))
		{
				evt[0] = KEY_Scan(&key1);
				evt[1] = KEY_Scan(&key2);
				evt[2] = KEY_Scan(&key3);
				evt[3] = KEY_Scan(&key4);
		}
}

KeyEvent KEY_Get_event(int id)
{
	KeyEvent e;
	e = evt[id-1];
	evt[id-1] = KEY_NONE;
		return e;
}
KeyEvent KEY_Scan(Key *key)
{
		KeyEvent event = KEY_NONE;
		FlagStatus raw = gpio_input_bit_get(key->gpio_periph, key->pin); 
		
		if (raw != key->stable) {  //不仅要判断是按下的状态还是松开的状态还有长按的状态
				key->filter_cnt++;
				if (key->filter_cnt >= DEBOUNCE_COUNT) {
						key->filter_cnt = 0;
						key->last_stable =key->stable;
						key->stable = raw;	
				if(key->stable == 0 && key->last_stable == 1)
				{      //刚刚按下的那刻
						key->press_tick = uwTick;
						key->long_press = 0;
				}
				else if(key->stable == 1 && key->last_stable == 0)
				{
						if(!key->long_press)
							event = KEY_PRESSED;
				}
			}
		}
		else
		{
			key->filter_cnt = 0;
		}
		
		if(key->long_press == 0 && key->stable == 0)
		{
				if(uwTick - key->press_tick >= 500)
				{
						key->long_press = 1;
						event = KEY_LONGPRESS;
				}				
		}

	
		return event;

}
void KEY_main(void)
{
				if(KEY_Get_event(1))
		{
			if(g_app.start_state == 1)
			{
				OLED_Clear();
				printf("Periodic Sampling STOP\r\n");
				SD_Log_Printf("Periodic Sampling STOP\r\n");
				SD_Log_Printf("KEY_1_PRESSED\r\n");
				g_app.start_state = 0;
			}	
			else
			{
				printf("Periodic Sampling : 5s\r\n");
				SD_Log_Printf("KEY_1_PRESSED\r\n");
				SD_Log_Printf("Periodic Sampling : 5s\r\n");
				SoftTimer_Init(&adc_rtc,5000);
				g_app.start_state = 1;
			}				
		}
		if(KEY_Get_event(2))
		{
			g_app.start_state = 1;
			SD_Log_Printf("KEY_2_PRESSED\r\n");
			SD_Log_Printf("Periodic Sampling : 10s\r\n");
			printf("Periodic Sampling : 10s\r\n");
			SoftTimer_Init(&adc_rtc,10000);
			SoftTimer_Init(&rtc,10000);
			SoftTimer_Init(&adc,10000);
		}
		if(KEY_Get_event(3))
		{
			g_app.start_state = 1;
			SD_Log_Printf("KEY_3_PRESSED\r\n");
			SD_Log_Printf("Periodic Sampling : 15s\r\n");
			printf("Periodic Sampling : 15s\r\n");
			SoftTimer_Init(&adc_rtc,15000);
			SoftTimer_Init(&rtc,15000);
			SoftTimer_Init(&adc,15000);
		}
}

/************************************************************ 
 * Function :       KEY_Stat
 * Comment  :       用于读取按键状态
 * Parameter:       按键端口和引脚
 * Return   :       按键状态：1为按键按下，0为按键未按下
 * Author   :       Lingyu Meng
 * Date     :       2025-02-30 V0.1 original
************************************************************/
uint8_t KEY_Stat(uint32_t port, uint16_t pin)
{
    if(gpio_input_bit_get(port, pin) == RESET)					
    {
        delay_1ms(20);											
        if(gpio_input_bit_get(port, pin) == RESET)				
        {
            //while(gpio_input_bit_get(port, pin) == RESET);		
            return 1;											
        }
    }
    return 0;
}
/****************************End*****************************/


/************************************************************ 
 * Function :       EXTI_PIN_Init
 * Comment  :       ???????
 * Parameter:       null
 * Return   :       null
 * Author   :       Lingyu Meng
 * Date     :       2025-03-30 V0.1 original
************************************************************/

void EXTI_PIN_Init(void)
{
	rcu_periph_clock_enable(RCU_SYSCFG);								//??SYSCFG??
	
	syscfg_exti_line_config(EXTI_SOURCE_GPIOE, EXTI_SOURCE_PIN2);		//??PE2??????
	
	exti_init(EXTI_2, EXTI_INTERRUPT, EXTI_TRIG_FALLING);				//??????????
	
	nvic_irq_enable(EXTI2_IRQn,2,2);									//??????? EXTI2; ?????
	
	exti_interrupt_flag_clear(EXTI_2);									// ???????


}

/************************************************************ 
 * Function :       EXTI2_IRQHandler
 * Comment  :       EXTI2???????,?????LED2??
 * Parameter:       null
 * Return   :       null
 * Author   :       Lingyu Meng
 * Date     :       2025-03-30 V0.1 original
************************************************************/
void EXTI2_IRQHandler(void)
{
	if(RESET != exti_interrupt_flag_get(EXTI_2))
	{
		gpio_bit_toggle(GPIOA,GPIO_PIN_5);   // ??????
		
		exti_interrupt_flag_clear(EXTI_2);	 // ???????
	
	}

}
