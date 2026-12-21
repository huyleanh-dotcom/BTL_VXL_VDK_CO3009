/*
 * fsm_setting.c
 *
 *  Created on: Nov 29, 2026
 *      Author: huyle
 */

#include "fsm_setting.h"

#define TUNING_TIMEOUT 15000 // Tự động thoát về Auto nếu không thao tác sau 15s
#define BLINK_PERIOD   250   // Nhấp nháy đèn đang chỉnh mỗi 250ms (2Hz)
#define AUTO_INC_STEP  500   // Tốc độ tăng tự động khi nhấn giữ nút 1s

static int auto_inc_started = 0;

/* Hàm nội bộ xử lý tăng/giảm giá trị tạm (đơn vị ms: 1000ms -> 99000ms) */
static void handle_adjust_buttons(void) {
    /* Nút 1 (BTN_1 - PA9): Tăng thời gian thêm 1s (1000ms) */
    if (is_button_pressed(1)) {
        temp_time_val += 1000;
        if (temp_time_val > 99000) temp_time_val = 1000;
        setTimer(2, TUNING_TIMEOUT);
        auto_inc_started = 0;
    }

    /* Nhấn giữ Nút 1 quá 1s: Tự động tăng mỗi 500ms */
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

    /* Nút 2 (BTN_2 - PC7): Giảm thời gian đi 1s (1000ms) */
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
        temp_time_val = time_red; // Nạp thời gian Đỏ hiện tại vào biến tạm
        auto_inc_started = 0;
        turnOffAllLEDs();
        setTimer(2, TUNING_TIMEOUT);
        setTimer(4, BLINK_PERIOD);
        break;

    /* 1. CHỈNH THỜI GIAN ĐÈN ĐỎ */
    case TUNING_RED:
        if (timer_flag[4] == 1) {
            toggleRedLEDs();
            setTimer(4, BLINK_PERIOD);
        }

        if (timer_flag[2] == 1 || is_button_pressed_1s(0)) {
            status = AUTO_INIT;
            break;
        }

        /* Nút 0 (BTN_0 - PA8): Chuyển sang chỉnh đèn Vàng (không lưu thay đổi chưa xác nhận) */
        if (is_button_pressed(0)) {
            status = TUNING_AMBER;
            temp_time_val = time_amber;
            turnOffAllLEDs();
            setTimer(2, TUNING_TIMEOUT);
            break;
        }

        handle_adjust_buttons();

        /* Nút 3 (BTN_3 - PB6): Xác nhận lưu thời gian Đỏ & chuyển sang chỉnh đèn Vàng */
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

    /* 2. CHỈNH THỜI GIAN ĐÈN VÀNG */
    case TUNING_AMBER:
        if (timer_flag[4] == 1) {
            toggleYellowLEDs();
            setTimer(4, BLINK_PERIOD);
        }

        if (timer_flag[2] == 1 || is_button_pressed_1s(0)) {
            status = AUTO_INIT;
            break;
        }

        /* Nút 0 (BTN_0 - PA8): Chuyển sang chỉnh đèn Xanh */
        if (is_button_pressed(0)) {
            status = TUNING_GREEN;
            temp_time_val = time_green;
            turnOffAllLEDs();
            setTimer(2, TUNING_TIMEOUT);
            break;
        }

        handle_adjust_buttons();

        /* Nút 3 (BTN_3 - PB6): Xác nhận lưu thời gian Vàng & chuyển sang chỉnh đèn Xanh */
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

    /* 3. CHỈNH THỜI GIAN ĐÈN XANH */
    case TUNING_GREEN:
        if (timer_flag[4] == 1) {
            toggleGreenLEDs();
            setTimer(4, BLINK_PERIOD);
        }

        if (timer_flag[2] == 1 || is_button_pressed_1s(0)) {
            status = AUTO_INIT;
            break;
        }

        /* Nút 0 (BTN_0 - PA8): Thoát chế độ Tuning, quay về chạy Tự động với thời gian mới */
        if (is_button_pressed(0)) {
            status = AUTO_INIT;
            break;
        }

        handle_adjust_buttons();

        /* Nút 3 (BTN_3 - PB6): Xác nhận lưu thời gian Xanh (Đỏ <= 99s) & quay về Tự động */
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
