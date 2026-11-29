/*
 * timer.c
 *
 *  Created on: Nov 29, 2026
 *      Author: huyle
 */


#include "timer.h"

int timer_counter[MAX_TIMERS];
int timer_flag[MAX_TIMERS];

void setTimer(int index, int duration) {
    if (index < 0 || index >= MAX_TIMERS) return;
    timer_counter[index] = duration / TIME_PERIOD;
    timer_flag[index] = 0;
}
void timerRun(void) {
    for (int i = 0; i < MAX_TIMERS; i++) {
        if (timer_counter[i] > 0) {
            timer_counter[i]--;
            if (timer_counter[i] <= 0) {
                timer_flag[i] = 1;
            }
        }
    }
}

int counter = 10 ;
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM2) {
    	SCH_Update();

    }

}
