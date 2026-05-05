#ifndef __CMD_PARSER_H
#define __CMD_PARSER_H

#include "HeaderFiles.h"

typedef enum {
		CMD_STATE_IDLE,          
		CMD_STATE_WAIT_RTC,      
		CMD_STATE_WAIT_RATIO,    
		CMD_STATE_WAIT_LIMIT,    
} cmd_state_t;


typedef struct {
		float    ratio;              
		float    limit;                 
		uint32_t boot_count;  //上电次数                
		uint8_t  hide_mode;      //隐藏    
	
		float    voltage;        //当前电压       
		uint8_t  over_limit;     //超限     
	
		uint8_t  overlimit_file_count;    //超限的条数
	
		uint8_t start_state;
		uint8_t config_stste;
		uint8_t file_is_open;
		BYTE filebuffer[128];
} app_data_t;

extern app_data_t g_app;

void Cmd_Process(void);
#endif
