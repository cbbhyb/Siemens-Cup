/************************************************************
 * 版权：2025CIMC Copyright。 
 * 文件：adc.c
 * 作者: Lingyu Meng
 * 平台: 2025CIMC IHD-V04
 * 版本: Lingyu Meng     2025/03/07      V0.01    original
************************************************************/

/************************* 头文件 *************************/

#include "ADC.h"

/************************* 宏定义 *************************/
SoftTimer adc;
SoftTimer adc_rtc;
#define ADC_STEP_MS 100
/************************ 变量定义 ************************/

/************************ 函数定义 ************************/

/************************************************************ 
 * Function :       ADC_Init
 * Comment  :       用于初始化ADC（不使用dma）
 * Parameter:       null
 * Return   :       null
 * Author   :       Lingyu Meng
 * Date     :       2025-02-30 V0.1 original
************************************************************/

void ADC_port_init(void)
{
	rcu_periph_clock_enable(RCU_GPIOC);   // GPIOC时钟使能
	rcu_periph_clock_enable(RCU_ADC0);    // 使能ADC时钟
	
	gpio_mode_set(GPIOC, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_0);   // 配置PC0为模拟输入
	
	adc_clock_config(ADC_ADCCK_PCLK2_DIV8);   // adc时钟配置
	
	ADC_Init();  // ADC配置
	
	adc_software_trigger_enable(ADC0, ADC_ROUTINE_CHANNEL); //  规则采样软件触发
}

/************************************************************ 
 * Function :       ADC_Init
 * Comment  :       用于初始化ADC（不使用dma）
 * Parameter:       null
 * Return   :       null
 * Author   :       Lingyu Meng
 * Date     :       2025-02-30 V0.1 original
************************************************************/

void ADC_Init(void)
{
    adc_deinit();    // 复位ADC
	
    adc_special_function_config(ADC0, ADC_CONTINUOUS_MODE, ENABLE);    	// 使能连续转换模式
    adc_data_alignment_config(ADC0, ADC_DATAALIGN_RIGHT);   			// 数据右对齐 
    adc_channel_length_config(ADC0, ADC_ROUTINE_CHANNEL, 1);  			// 通道配置，规则组

    adc_routine_channel_config(ADC0, 0, ADC_CHANNEL_10, ADC_SAMPLETIME_56);   // 对规则组进行配置

    adc_external_trigger_source_config(ADC0, ADC_ROUTINE_CHANNEL, ADC_EXTTRIG_INSERTED_T0_CH3);   // ADC 触发配置，利用定时器触发
    adc_external_trigger_config(ADC0, ADC_ROUTINE_CHANNEL, ENABLE);   							  // 启用触发
	
    adc_enable(ADC0);   		// 使能ADC接口
	
//    delay_1ms(1);  				// 等待1ms

    adc_calibration_enable(ADC0);    // ADC校准和复位ADC校准
	SoftTimer_Init(&adc,ADC_STEP_MS);

}

int adc_value;  
float Vol_Value;  
unsigned char data[]=" ";

float ADC_Get(void)
{
		if(SET == adc_flag_get(ADC0,ADC_FLAG_EOC))
		{
				adc_value = ADC_RDATA(ADC0);  // 读取ADC数据
				Vol_Value = adc_value*3.3/4095;  //  转换成电压值
		}
		return Vol_Value;
}
float show;
uint16_t int_part;
uint16_t frac_part;
void ADC_RTC_Arise(void)
{
		if(g_app.start_state == 0)
		{
				Mcu_To_SD();
		}
		if(g_app.start_state)
		{
			g_app.voltage =ADC_Get();
			show =g_app.voltage * g_app.ratio;
			int_part = (uint16_t)show; // 整数
			float frac = show - (float)int_part; // 小数
			frac_part = (uint16_t)(frac * 65536.0f + 0.5f);
						
			if(show > 20.0)
			{
					g_app.over_limit = 1;
					gpio_bit_set(GPIOA, GPIO_PIN_5); 
			}
			else
			{
					g_app.over_limit = 0;		
					gpio_bit_reset(GPIOA, GPIO_PIN_5);
			}
			
			if(g_app.hide_mode == 0)
			{
					if(SoftTimer_Check(&adc_rtc))
				{
						rtc_current_time_get(&rtc_initpara);
						printf("20%0.2x-%0.2x-%0.2x", \
							 rtc_initpara.year, rtc_initpara.month, rtc_initpara.date);
						
				printf("  %0.2x:%0.2x:%0.2x ", \
							 rtc_initpara.hour, rtc_initpara.minute, rtc_initpara.second);
				
						if(g_app.over_limit)
								printf("ch0 = %.1fV  OverLimit (20.00) !\r\n",show);
						else
							printf("ch0 = %.1fV\r\n",show);
						
						snprintf(g_app.filebuffer, sizeof(g_app.filebuffer), 
						 "20%02x-%02x-%02x %02x:%02x:%02x ch0 = %.1fV \r\n",
						 rtc_initpara.year, rtc_initpara.month, rtc_initpara.date,
						 rtc_initpara.hour, rtc_initpara.minute, rtc_initpara.second,
						 show);
						Mcu_To_SD();
				}
			}
			else
			{
					if(g_app.over_limit)
					{
							if(SoftTimer_Check(&adc_rtc))
							{
								rtc_current_time_get(&rtc_initpara);
								printf("%08X%04X%04X*\r\n", rtc_to_unix_timestamp_manual(&rtc_initpara), int_part, frac_part);
								Mcu_To_SD();
							}
					}
						
					else
					{
							if(SoftTimer_Check(&adc_rtc))
							{
									rtc_current_time_get(&rtc_initpara);
								printf("%08X%04X%04X\r\n", rtc_to_unix_timestamp_manual(&rtc_initpara), int_part, frac_part);
								Mcu_To_SD();
							}
					}						
			}
			
						
		}
		else
		{  
				return;
		}
			
}
void ADC_RE(void)
{
	if(g_app.start_state)
	{
				if(SoftTimer_Check(&adc))
		{
					Vol_Value = ADC_Get();
				sprintf(data,"Vol=%.2f V",Vol_Value);
					OLED_ShowString(0,18,data,16);
			OLED_Refresh();
		}
	}
	else
	{
		return;
	}
		
}
/****************************End*****************************/

