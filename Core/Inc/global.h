/*
 * global.h
 *
 *  Created on: Nov 29, 2026
 *      Author: huyle
 */

#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include "main.h"
#include "stm32f1xx_hal.h"
#include <stdint.h>

#define INIT 0

enum SystemMode {
    MODE_AUTO = 1,
    MODE_MANUAL,
    MODE_TUNING
};

/* fsm_automatic */
enum AutoState {
    AUTO_INIT = 10,
    AUTO_RED1_GREEN2,
    AUTO_RED1_AMBER2,
    AUTO_GREEN1_RED2,
    AUTO_AMBER1_RED2
};

/*fsm_manual */
enum ManualState {
    MAN_INIT = 20,
    MAN_RED1_GREEN2,
    MAN_RED1_AMBER2,
    MAN_GREEN1_RED2,
    MAN_AMBER1_RED2
};

/* fsm_setting  */
enum TuningState {
    TUNING_INIT = 30,
    TUNING_RED,
    TUNING_AMBER,
    TUNING_GREEN
};

extern int status;
extern int mode;

/* timer uint milisecond for three leds */
extern int time_red;
extern int time_amber;
extern int time_green;

/* variable temporaily store value */
extern int temp_time_val;

extern float temperature;
extern float humidity;

extern int remain_time_1;
extern int remain_time_2;

void setting_default(void);
void incremental_time_val(void);

#include "timer.h"
#include "traffic_light.h"
#include "fsm_automatic.h"
#include "fsm_manual.h"
#include "fsm_setting.h"
#include "LCD_display.h"
#include "button.h"
#include "DHT20.h"
#include "scheduler.h"

#endif /* INC_GLOBAL_H_ */
