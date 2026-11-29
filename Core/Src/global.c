/*
 * global.c
 *
 *  Created on: Nov 29, 2026
 *      Author: huyle
 */

#include "global.h"

int status = INIT;
int mode = MODE_AUTO;

int time_red = 5000;
int time_amber = 2000;
int time_green = 3000;
int temp_time_val = 0;

float temperature = 0.0f;
float humidity = 0.0f;

void setting_default(void) {
    time_red = 5000;
    time_amber = 2000;
    time_green = 3000;
}

void incremental_time_val(void) {
    temp_time_val += 1000;
    if (temp_time_val > 99000) {
        temp_time_val = 1000;
    }
}
