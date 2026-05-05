/************************************************************
 * 版权：2025CIMC Copyright。 
 * 文件：usart0.c
 * 作者: Lingyu Meng
 * 平台: 2025CIMC IHD-V04
 * 版本: Lingyu Meng     2025/3/10     V0.01    original
************************************************************/


/************************* 头文件 *************************/

#include "USART0.h"

/************************* 宏定义 *************************/

/************************ 变量定义 ************************/

uint8_t data_recv = 0;  // 数据
volatile uint8_t  rx_buf[RX_BUF_SIZE] = {0};
volatile uint16_t usart_rx_cnt = 0;
volatile uint8_t  rx_len = 0;
volatile uint8_t  rx_flag = 0;
/************************ 函数定义 ************************/

int fputc(int ch, FILE *f)
{
    usart_data_transmit(USART0, (uint8_t)ch);
    while(RESET == usart_flag_get(USART0, USART_FLAG_TBE));
    return ch;
}

/************************************************************ 
 * Function :       USART0_Config
 * Comment  :       用于初始化usart0 相关配置
 * Parameter:       null
 * Return   :       null
 * Author   :       Lingyu Meng
 * Date     :       2025-03-10 V0.1 original
************************************************************/
void USART0_Config(void)
{
    rcu_periph_clock_enable(RCU_GPIOA);    // 使能GPIO时钟
    rcu_periph_clock_enable(RCU_USART0);   // 使能串口时钟
	
	gpio_af_set(GPIOA, GPIO_AF_7, GPIO_PIN_9 | GPIO_PIN_10);				//配置端口复用
	
	gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_9);  		//端口类型配置为复用
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_9);  

	gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_10);
gpio_output_options_set(GPIOA, GPIO_OTYPE_OD, GPIO_OSPEED_50MHZ, GPIO_PIN_10);


    usart_deinit(USART0);    						// 串口复位
    usart_word_length_set(USART0, USART_WL_8BIT);   // 字长为8位
    usart_stop_bit_set(USART0, USART_STB_1BIT);     // 停止位1位
    usart_parity_config(USART0, USART_PM_NONE);		// 无校验
    usart_baudrate_set(USART0, 115200U);     		// 波特率115200
    usart_receive_config(USART0, USART_RECEIVE_ENABLE);     // 接收使能
	usart_transmit_config(USART0, USART_TRANSMIT_ENABLE);   // 发送使能
	usart_hardware_flow_rts_config(USART0, USART_RTS_DISABLE);
    usart_hardware_flow_cts_config(USART0, USART_CTS_DISABLE);
    usart_enable(USART0);          							// 串口使能
		

}


/************************************************************ 
 * Function :       USART0_SendData
 * Comment  :       用usart0发送数据
 * Parameter:       数据指针，数据长度
 * Return   :       null
 * Author   :       Lingyu Meng
 * Date     :       2025-03-14 V0.2 original
************************************************************/
void USART0_SendData(uint16_t *buf,uint16_t len)
 {
     uint16_t t;
     for(t=0;t<len;t++)      
     {           
         while(usart_flag_get(USART0, USART_FLAG_TC) == RESET);  
         usart_data_transmit(USART0,buf[t]);
     }     
     while(usart_flag_get(USART0, USART_FLAG_TC) == RESET);          
}

/************************************************************ 
 * Function :       USART0_IRQHandler
 * Comment  :       串口中断服务函数，用来接收串口数据
 * Parameter:       null
 * Return   :       null
 * Author   :       Lingyu Meng
 * Date     :       2025-03-14 V0.2 original
************************************************************/
void USART0_IRQHandler(void)
{
    // 判断接收寄存器非空中断（有数据到来）
    if(RESET != usart_interrupt_flag_get(USART0, USART_INT_FLAG_RBNE))
    {			
        data_recv = usart_data_receive(USART0);    // 读取串口数据
        usart_interrupt_flag_clear(USART0, USART_INT_FLAG_RBNE); // 清除中断标志
		
        // 检测字符串结束符：回车 \r 或 换行 \n
        if( data_recv == '\r' || data_recv == '\n')
        {
					if(usart_rx_cnt > 0)
					{
            rx_buf[usart_rx_cnt] = '\0';  // 添加字符串结束符
            rx_len = usart_rx_cnt;        // 记录有效数据长度
            rx_flag = 1;                  // 置位接收完成标志
            usart_rx_cnt = 0;             // 重置计数器，准备下一次接收							
					}

        }
        else
        {
            // 缓冲区未满，存储数据
            if(usart_rx_cnt < RX_BUF_SIZE - 1)
            {
                rx_buf[usart_rx_cnt++] = data_recv;
            }
            else
            {
                // 缓冲区溢出，重置接收
                usart_rx_cnt = 0;
            }
        }
    }    
}

/************************************************************ 
 * Function :       process_data
 * Comment  :       数据为 ‘a’的时候点亮LED2
					数据为'b'的时候关断LED2
					其他数据则直接串口打印出来
 * Parameter:       char型的数据，只支持单字符
 * Return   :       null
 * Author   :       Lingyu Meng
 * Date     :       2025-03-14 V0.2 original
************************************************************/
void process_data(uint8_t data)
{
			if(data_recv == 'a')
		{
			printf("=============system selftest============\n\r");
				if(FLASH_Check())
					printf("flash...............ok\n\r");
				else
					printf("flash...............error\n\r");
				if(SD_Check())
					printf("TF card...............ok\n\r");
				else
					printf("TF card...............error\n\r");
				printf("flash_ID:0x%X\n\r",flash_id);
//				rtc_show_serial_time();
				printf("=============system selftest============");
				
		}
//	if (data == 'a')
//	{
//		LED2_ON();
//	}
//	else if(data == 'b')
//	{
//		LED2_OFF();
//	}
//	else
//	{
//		usart_data_transmit(USART0, data_recv);    //  发送数据 
//	}

}
