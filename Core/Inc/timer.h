/*
 * timer.h
 *
 *  Created on: Nov 29, 2026
 *      Author: huyle
 */

#ifndef INC_TIMER_H_
#define INC_TIMER_H_
#include "global.h"
#define MAX_TIMERS  10
#define TIME_PERIOD 10

/*
 * Chỉ số software timer:
 *  0: Auto mode (thời gian chuyển pha)
 *  1: Manual mode timeout (10 s)
 *  2: Tuning mode timeout (15 s)
 *  3: Tự tăng khi nhấn giữ BTN_1 (500 ms)
 *  4: Nháy đèn 2 Hz trong chế độ Tuning (250 ms)
 */
extern int timer_flag[MAX_TIMERS];

void setTimer(int index, int duration);
void timerRun(void);


#endif /* INC_TIMER_H_ */
