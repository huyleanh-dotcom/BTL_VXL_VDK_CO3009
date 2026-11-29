/*
 * traffic_light.c
 *
 *  Created on: Nov 29, 2026
 *      Author: huyle
 */

/*
 * traffic_light.c
 *
 *  Created on: 3 thg 11, 2026
 *      Author: huyle
 */

#include "traffic_light.h"

#define MAX_PINS 2

static GPIO_TypeDef *const TL1_PORTS[MAX_PINS] = {TL1_A_GPIO_Port, TL1_B_GPIO_Port};
static const uint16_t TL1_PINS[MAX_PINS]        = {TL1_A_Pin,       TL1_B_Pin};

static GPIO_TypeDef *const TL2_PORTS[MAX_PINS] = {TL2_A_GPIO_Port, TL2_B_GPIO_Port};
static const uint16_t TL2_PINS[MAX_PINS]        = {TL2_A_Pin,       TL2_B_Pin};

/* Hàm nội bộ xuất tổ hợp 2-bit (A, B) ra từng tuyến đèn */
static void set_tl1_bits(GPIO_PinState bit_a, GPIO_PinState bit_b) {
    HAL_GPIO_WritePin(TL1_PORTS[0], TL1_PINS[0], bit_a);
    HAL_GPIO_WritePin(TL1_PORTS[1], TL1_PINS[1], bit_b);
}

static void set_tl2_bits(GPIO_PinState bit_a, GPIO_PinState bit_b) {
    HAL_GPIO_WritePin(TL2_PORTS[0], TL2_PINS[0], bit_a);
    HAL_GPIO_WritePin(TL2_PORTS[1], TL2_PINS[1], bit_b);
}

/*
 * Hiện tại đang quy ước: (0,0)=Tắt | (0,1)=Xanh | (1,0)=Vàng | (1,1)=Đỏ // assumption sai thì sửa lại sau
 */
void turnOffAllLEDs(void) {
    set_tl1_bits(GPIO_PIN_RESET, GPIO_PIN_RESET);
    set_tl2_bits(GPIO_PIN_RESET, GPIO_PIN_RESET);
}

void setTrafficRed1(void) {
    set_tl1_bits(GPIO_PIN_SET, GPIO_PIN_SET);
}

void setTrafficYellow1(void) {
    set_tl1_bits(GPIO_PIN_SET, GPIO_PIN_RESET);
}

void setTrafficGreen1(void) {
    set_tl1_bits(GPIO_PIN_RESET, GPIO_PIN_SET);
}

void setTrafficRed2(void) {
    set_tl2_bits(GPIO_PIN_SET, GPIO_PIN_SET);
}

void setTrafficYellow2(void) {
    set_tl2_bits(GPIO_PIN_SET, GPIO_PIN_RESET);
}

void setTrafficGreen2(void) {
    set_tl2_bits(GPIO_PIN_RESET, GPIO_PIN_SET);
}

/* Các hàm nhấp nháy dùng cờ trạng thái thay cho HAL_GPIO_TogglePin */
static uint8_t toggle_flag = 0;

void toggleRedLEDs(void) {
    toggle_flag = !toggle_flag;
    if (toggle_flag) {
        setTrafficRed1();
        setTrafficRed2();
    } else {
        turnOffAllLEDs();
    }
}

void toggleYellowLEDs(void) {
    toggle_flag = !toggle_flag;
    if (toggle_flag) {
        setTrafficYellow1();
        setTrafficYellow2();
    } else {
        turnOffAllLEDs();
    }
}

void toggleGreenLEDs(void) {
    toggle_flag = !toggle_flag;
    if (toggle_flag) {
        setTrafficGreen1();
        setTrafficGreen2();
    } else {
        turnOffAllLEDs();
    }
}
