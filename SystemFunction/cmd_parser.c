#include "cmd_parser.h"
#include <string.h>

app_data_t g_app = {0};
static cmd_state_t cmd_state = CMD_STATE_IDLE;
static void rx_clear(void)
{
		rx_len = 0;
		rx_flag = 0;
}

void Cmd_Process(void)
{
		float ratio_1;
		float limit_1;
		if(rx_flag != 1) return; 
		volatile uint8_t * cmd_1 = rx_buf;
		char *cmd = (char *)cmd_1;
		if(cmd_state != CMD_STATE_IDLE)
		{
				switch(cmd_state)
				{
						case CMD_STATE_WAIT_RTC:
								rtc_serial_setup();		
								break;
						case CMD_STATE_WAIT_RATIO:
								ratio_1 = atof((char *)rx_buf);
								if(ratio_1 > 100)
								{
										printf("ratio invalid");
										SD_Log_Printf("ratio invalid");
								}
									
								else
								{
										printf("ratio modified success\r\n");
										SD_Log_Printf("ratio modified success\r\n");
										g_app.ratio = ratio_1;
//										g_app.ratio = (float)( (rx_buf[0] & 0x0F) * 10 + (rx_buf[1] & 0x0F) );
										printf("Ratio = %.1f\r\n",g_app.ratio);
										SD_Log_Printf("Ratio = %.1f\r\n",g_app.ratio);
								}		
								break;

						case CMD_STATE_WAIT_LIMIT:
								limit_1 = atof((char *)rx_buf);
								if(limit_1 > 500)
								{
										SD_Log_Printf("limit invalid");
										printf("limit invalid");
								}
									
								else
								{
									SD_Log_Printf("limit modified success\r\n");
										printf("limit modified success\r\n");
										g_app.limit = limit_1;
										//g_app.limit = (float)( (rx_buf[0] & 0x0F)*100 + (rx_buf[1] & 0x0F)*10 + (rx_buf[2] & 0x0F) );
										printf("Limit = %.1f\r\n",g_app.limit);
										SD_Log_Printf("Limit = %.1f\r\n",g_app.limit);
								}
								break;

						default:
								break;
				}
				cmd_state = CMD_STATE_IDLE; 
				rx_clear();
				return;
		}

		if(strcmp(cmd, "test") == 0)
		{
			SD_Log_Printf("test\r\n");
			SD_Log_Printf("=============system selftest============\n\r");
			printf("=============system selftest============\n\r");
				if(FLASH_Check())
				{
					printf("flash...............ok\n\r");
					SD_Log_Printf("flash...............ok\n\r");
				}
				else
				{
						SD_Log_Printf("flash...............error\n\r");
						printf("flash...............error\n\r");
				}
					
				if(SD_Check())
				{
						printf("TF card...............ok\n\r");
					SD_Log_Printf("TF card...............ok\n\r");
				}
					
				else
				{
						printf("TF card...............error\n\r");
					SD_Log_Printf("TF card...............error\n\r");
				}
					
				printf("flash_ID:0x%X\n\r",flash_id);
				SD_Log_Printf("flash_ID:0x%X\n\r",flash_id);
				printf("%d\r\n",g_app.boot_count);
				rtc_show_serial_time();
				printf("=============system selftest============\n\r");
				SD_Log_Printf("=============system selftest============\n\r");
				
		}
		else if(strcmp(cmd, "RTC now") == 0)
		{
			SD_Log_Printf("RTC now\r\n");
				rtc_show_serial_time();
		}
		else if(strcmp(cmd, "RTC Config") == 0)
		{
			 SD_Log_Printf("RTC Config\r\n");
			printf("Input Datetime(xx-xx-xx xx-xx-xx):\r\n");
			 SD_Log_Printf("Input Datetime(xx-xx-xx xx-xx-xx):\r\n");
				cmd_state = CMD_STATE_WAIT_RTC;
		}
		else if(strcmp(cmd, "start") == 0)
		{
			SD_Log_Printf("start\r\n");
				g_app.start_state = 1;
			printf("Periodic Sampling : 5s\r\n");
			SD_Log_Printf("Periodic Sampling : 5s\r\n");
				SoftTimer_Init(&adc_rtc,5000);
		}
		else if(strcmp(cmd, "stop") == 0 )
		{
				g_app.start_state = 0;
				OLED_Clear();
			SD_Log_Printf("stop\r\n");
				printf("Periodic Sampling STOP\r\n");
			SD_Log_Printf("Periodic Sampling STOP\r\n");
		}
		else if(strcmp(cmd, "ratio") == 0)
		{		
				SD_Log_Printf("ratio\r\n");
				printf("Ratio = %.1f\r\n",g_app.ratio);
				SD_Log_Printf("Ratio = %.1f\r\n",g_app.ratio);
				printf("Input Value(0--100):\r\n");
				SD_Log_Printf("Input Value(0--100):\r\n");
				cmd_state = CMD_STATE_WAIT_RATIO;
		}
		else if(strcmp(cmd, "limit") == 0)
		{
			SD_Log_Printf("limit\r\n");
			SD_Log_Printf("limit = %.1f\r\n",g_app.limit);
			SD_Log_Printf("Input Value(0--500):\r\n");
				printf("limit = %.1f\r\n",g_app.limit);
				printf("Input Value(0--500):\r\n");
				cmd_state = CMD_STATE_WAIT_LIMIT;
		}
		else if(strcmp(cmd, "conf") == 0)
		{
				From_SD_To_Serial();	
		}
		else if(strcmp(cmd, "config save") == 0)
		{
			SD_Log_Printf("config save\r\n");
			SD_Log_Printf("Ratio = %.1f\r\n",g_app.ratio);
			SD_Log_Printf("Limit = %.2f\r\n",g_app.limit);
				printf("Ratio = %.1f\r\n",g_app.ratio);
				printf("Limit = %.2f\r\n",g_app.limit);
			g_app.config_stste = 1;
			From_Mcu_To_Flash();
		}
		else if(strcmp(cmd, "config read") == 0)
		{
			g_app.config_stste = 0;
			From_Mcu_To_Flash();
		}
		else if(strcmp(cmd, "hide") == 0)
		{
			SD_Log_Printf("hide\r\n");
				g_app.hide_mode = 1;
		}
		else if(strcmp(cmd, "unhide") == 0)
		{
			SD_Log_Printf("unhide\r\n");
				g_app.hide_mode = 0;
		}
		else
		{
				printf("unknown cmd: [%s]\r\n", cmd);
		}

		rx_clear();  
}

