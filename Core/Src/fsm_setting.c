/*
 * fsm_setting.c
 *
 *  Created on: Nov 29, 2026
 *      Author: huyle
 */

#include "fsm_setting.h"

#define TUNING_TIMEOUT 15000
#define BLINK_PERIOD   250
#define AUTO_INC_STEP  500

static int auto_inc_started = 0;

static void handle_adjust_buttons(void) {
    if (is_button_pressed(1)) {
        temp_time_val += 1000;
        if (temp_time_val > 99000) temp_time_val = 1000;
        setTimer(2, TUNING_TIMEOUT);
        auto_inc_started = 0;
    }

    if (is_button_pressed_1s(1)) {
        if (auto_inc_started == 0) {
            auto_inc_started = 1;
            setTimer(3, AUTO_INC_STEP);
        }
        if (timer_flag[3] == 1) {
            temp_time_val += 1000;
            if (temp_time_val > 99000) temp_time_val = 1000;
            setTimer(3, AUTO_INC_STEP);
            setTimer(2, TUNING_TIMEOUT);
        }
    } else {
        auto_inc_started = 0;
    }

    if (is_button_pressed(2)) {
        temp_time_val -= 1000;
        if (temp_time_val < 1000) temp_time_val = 99000;
        setTimer(2, TUNING_TIMEOUT);
        auto_inc_started = 0;
    }
}

void fsm_setting_run(void) {
    switch (status) {
    case TUNING_INIT:
        status = TUNING_RED;
        mode = MODE_TUNING;
        temp_time_val = time_red;
        auto_inc_started = 0;
        turnOffAllLEDs();
        setTimer(2, TUNING_TIMEOUT);
        setTimer(4, BLINK_PERIOD);
        break;

    case TUNING_RED:
        if (timer_flag[4] == 1) {
            toggleRedLEDs();
            setTimer(4, BLINK_PERIOD);
        }

        if (timer_flag[2] == 1 || is_button_pressed_1s(0)) {
            status = AUTO_INIT;
            break;
        }

        if (is_button_pressed(0)) {
            status = TUNING_AMBER;
            temp_time_val = time_amber;
            turnOffAllLEDs();
            setTimer(2, TUNING_TIMEOUT);
            break;
        }

        handle_adjust_buttons();

        if (is_button_pressed(3)) {
            if (temp_time_val > time_amber) { // Ràng buộc hợp lệ: Đỏ phải lớn hơn Vàng
                time_red = temp_time_val;
                time_green = time_red - time_amber;
                status = TUNING_AMBER;
                temp_time_val = time_amber;
                turnOffAllLEDs();
            }
            setTimer(2, TUNING_TIMEOUT);
            break;
        }
        break;

    case TUNING_AMBER:
        if (timer_flag[4] == 1) {
            toggleYellowLEDs();
            setTimer(4, BLINK_PERIOD);
        }

        if (timer_flag[2] == 1 || is_button_pressed_1s(0)) {
            status = AUTO_INIT;
            break;
        }

        if (is_button_pressed(0)) {
            status = TUNING_GREEN;
            temp_time_val = time_green;
            turnOffAllLEDs();
            setTimer(2, TUNING_TIMEOUT);
            break;
        }

        handle_adjust_buttons();

        if (is_button_pressed(3)) {
            if (temp_time_val < time_red) { // Ràng buộc hợp lệ: Vàng phải nhỏ hơn Đỏ
                time_amber = temp_time_val;
                time_green = time_red - time_amber;
                status = TUNING_GREEN;
                temp_time_val = time_green;
                turnOffAllLEDs();
            }
            setTimer(2, TUNING_TIMEOUT);
            break;
        }
        break;

    case TUNING_GREEN:
        if (timer_flag[4] == 1) {
            toggleGreenLEDs();
            setTimer(4, BLINK_PERIOD);
        }

        if (timer_flag[2] == 1 || is_button_pressed_1s(0)) {
            status = AUTO_INIT;
            break;
        }

        if (is_button_pressed(0)) {
            status = AUTO_INIT;
            break;
        }

        handle_adjust_buttons();

        if (is_button_pressed(3)) {
            if (temp_time_val + time_amber <= 99000) {
                time_green = temp_time_val;
                time_red = time_green + time_amber; // Đảm bảo không bao giờ 2 tuyến cùng Xanh
                status = AUTO_INIT;
                break;
            }
            setTimer(2, TUNING_TIMEOUT);
        }
        break;

    default:
        break;
    }
}
