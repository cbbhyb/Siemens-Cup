#ifndef __SOFT_TIMER_H__
#define __SOFT_TIMER_H__

#include "HeaderFiles.h"

typedef struct {
		uint32_t last_tick;   // 上次触发的时间戳
		uint32_t interval;    // 触发间隔 (ms)
} SoftTimer;

// 检查是否到时间了，到了返回1并自动重置时间戳
static inline uint8_t SoftTimer_Check(SoftTimer *t)
{
		if (uwTick - t->last_tick >= t->interval) {
				t->last_tick = uwTick;
				return 1;
		}
		return 0;
}

// 初始化
static inline void SoftTimer_Init(SoftTimer *t, uint32_t interval_ms)
{
		t->interval = interval_ms;
		t->last_tick = uwTick;
}

#endif