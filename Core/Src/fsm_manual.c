/*
 * fsm_manual.c
 *
 *  Created on: Nov 29, 2026
 *      Author: huyle
 */

#include "fsm_manual.h"

#define MANUAL_TIMEOUT 10000

void fsm_manual_run(void) {
    switch (status) {
    case MAN_INIT:
        status = MAN_RED1_GREEN2;
        mode = MODE_MANUAL;
        setTimer(1, MANUAL_TIMEOUT);
        setTrafficRed1();
        setTrafficGreen2();
        break;

    case MAN_RED1_GREEN2:
        setTrafficRed1();
        setTrafficGreen2();

        if (timer_flag[1] == 1 || is_button_pressed(0)) {
            status = AUTO_INIT;
            break;
        }
        if (is_button_pressed(1)) {
            status = TUNING_INIT;
            break;
        }
        if (is_button_pressed(2)) {
            status = MAN_RED1_AMBER2;
            setTimer(1, MANUAL_TIMEOUT);
        }
        break;

    case MAN_RED1_AMBER2:
        setTrafficRed1();
        setTrafficYellow2();

        if (timer_flag[1] == 1 || is_button_pressed(0)) {
            status = AUTO_INIT;
            break;
        }
        if (is_button_pressed(1)) {
            status = TUNING_INIT;
            break;
        }
        if (is_button_pressed(2)) {
            status = MAN_GREEN1_RED2;
            setTimer(1, MANUAL_TIMEOUT);
        }
        break;

    case MAN_GREEN1_RED2:
        setTrafficGreen1();
        setTrafficRed2();

        if (timer_flag[1] == 1 || is_button_pressed(0)) {
            status = AUTO_INIT;
            break;
        }
        if (is_button_pressed(1)) {
            status = TUNING_INIT;
            break;
        }
        if (is_button_pressed(2)) {
            status = MAN_AMBER1_RED2;
            setTimer(1, MANUAL_TIMEOUT);
        }
        break;

    case MAN_AMBER1_RED2:
        setTrafficYellow1();
        setTrafficRed2();

        if (timer_flag[1] == 1 || is_button_pressed(0)) {
            status = AUTO_INIT;
            break;
        }
        if (is_button_pressed(1)) {
            status = TUNING_INIT;
            break;
        }
        if (is_button_pressed(2)) {
            status = MAN_RED1_GREEN2;
            setTimer(1, MANUAL_TIMEOUT);
        }
        break;

    default:
        break;
    }
}


