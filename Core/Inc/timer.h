/*
 * timer.h
 *
 *  Created on: Nov 29, 2026
 *      Author: huyle
 */

#ifndef INC_TIMER_H_
#define INC_TIMER_H_
#include "global.h"
#define MAX_TIMERS 10
#define TIME_PERIOD 10
#define TIMER_SCAN    0     // quét LED 7 đoạn, 10ms
#define TIMER_BLINK   1     // nháy 2Hz, 250ms
#define TIMER_SECOND  2     // đếm 1 giây của đèn giao thông
#define TIMER_REPEAT  3
extern int timer_flag[MAX_TIMERS];

void setTimer(int index, int duration);
void timerRun(void);


#endif /* INC_TIMER_H_ */
