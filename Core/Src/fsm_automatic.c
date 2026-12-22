/*
 * fsm_automatic.c
 *
 */

#include "fsm_automatic.h"

void fsm_automatic_run(void) {
    switch (status) {
    case INIT:
    case AUTO_INIT:
        mode = MODE_AUTO;
        status = AUTO_RED1_GREEN2;
        setTimer(0, time_green);
        break;

    case AUTO_RED1_GREEN2:
        setTrafficRed1();
        setTrafficGreen2();

        if (is_button_pressed(0)) {
            status = MAN_INIT;
            break;
        }
        if (is_button_pressed(1)) {
            status = TUNING_INIT;
            break;
        }

        if (timer_flag[0] == 1) {
            status = AUTO_RED1_AMBER2;
            setTimer(0, time_amber);
        }
        break;

    case AUTO_RED1_AMBER2:
        setTrafficRed1();
        setTrafficYellow2();

        if (is_button_pressed(0)) {
            status = MAN_INIT;
            break;
        }
        if (is_button_pressed(1)) {
            status = TUNING_INIT;
            break;
        }

        if (timer_flag[0] == 1) {
            status = AUTO_GREEN1_RED2;
            setTimer(0, time_green);
        }
        break;

    case AUTO_GREEN1_RED2:
        setTrafficGreen1();
        setTrafficRed2();

        if (is_button_pressed(0)) {
            status = MAN_INIT;
            break;
        }
        if (is_button_pressed(1)) {
            status = TUNING_INIT;
            break;
        }

        if (timer_flag[0] == 1) {
            status = AUTO_AMBER1_RED2;
            setTimer(0, time_amber);
        }
        break;

    case AUTO_AMBER1_RED2:
        setTrafficYellow1();
        setTrafficRed2();

        if (is_button_pressed(0)) {
            status = MAN_INIT;
            break;
        }
        if (is_button_pressed(1)) {
            status = TUNING_INIT;
            break;
        }

        if (timer_flag[0] == 1) {
            status = AUTO_RED1_GREEN2;
            setTimer(0, time_green);
        }
        break;

    default:
        break;
    }
}
