/************************************************************
 * 版权：2025CIMC Copyright。 
 * 文件：RTC.h
 * 作者: Qiao Qin @ GigaDevice
 * 平台: 2025CIMC IHD-V04
 * 版本: Qiao Qin     2025/4/20     V0.01    original
************************************************************/

#ifndef __RTC_H
#define __RTC_H
#include "HeaderFiles.h"
#define BKP_VALUE    0x32F0
extern rtc_parameter_struct   rtc_initpara;
extern SoftTimer rtc;
void RTC_Init(void);	// RTC初始化
void rtc_setup(void);	// RTC时钟设置
void rtc_show_time(void);	// RTC时间
void rtc_show_alarm(void);	// RTC闹钟
uint8_t usart_input_threshold(uint32_t value);  // 用作输入值有效校验
void rtc_pre_config(void);
void RTC_show(void);
void rtc_show_serial_time(void);
uint8_t str2uint8(char *buf, uint8_t start_idx, uint8_t len);
void rtc_serial_setup(void);
uint32_t rtc_to_unix_timestamp_manual(rtc_parameter_struct *rtc);
static int is_leap_year(uint16_t year);
extern uint32_t timestamp;
#endif
