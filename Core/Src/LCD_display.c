/*
 * lcd.c
 *
 *  Created on: Nov 29, 2026
 *      Author: huyle
 */

#include "LCD_display.h"
#include "global.h"
#include <stdio.h>

extern I2C_HandleTypeDef hi2c1;

/* LCD I2C */
#define LCD_RS 0x01
#define LCD_EN 0x04
#define LCD_BL 0x08
static void lcd_write_nibble(uint8_t nibble, uint8_t rs) {
    uint8_t data = (nibble & 0xF0) | rs | LCD_BL;
    uint8_t seq[2] = { data | LCD_EN, data };
    HAL_I2C_Master_Transmit(&hi2c1, LCD_I2C_ADDR, seq, 2, 10);
}

static void lcd_send_cmd(uint8_t cmd) {
    lcd_write_nibble(cmd & 0xF0, 0);
    lcd_write_nibble((cmd << 4) & 0xF0, 0);
}

static void lcd_send_data(uint8_t data) {
    lcd_write_nibble(data & 0xF0, LCD_RS);
    lcd_write_nibble((data << 4) & 0xF0, LCD_RS);
}

void lcd_init(void) {
    HAL_Delay(50);
    lcd_write_nibble(0x30, 0); HAL_Delay(5);
    lcd_write_nibble(0x30, 0); HAL_Delay(1);
    lcd_write_nibble(0x30, 0); HAL_Delay(1);
    lcd_write_nibble(0x20, 0); // Chuyển sang chế độ giao tiếp 4-bit

    lcd_send_cmd(0x28); // 2 dòng, font 5x8
    lcd_send_cmd(0x0C); // Bật hiển thị, tắt con trỏ
    lcd_send_cmd(0x06); // Tự động dịch con trỏ sang phải
    lcd_clear();
}

void lcd_clear(void) {
    lcd_send_cmd(0x01);
    HAL_Delay(2);
}

void lcd_goto_xy(uint8_t row, uint8_t col) {
    uint8_t addr = (row == 0) ? (0x80 + col) : (0xC0 + col);
    lcd_send_cmd(addr);
}

void lcd_send_string(char *str) {
    while (*str) {
        lcd_send_data((uint8_t)(*str++));
    }
}

/*
 * Task hiển thị giao diện 16x2 (Nên add vào Scheduler với chu kỳ 200ms - 500ms)
 * Dòng 1: Chế độ hoạt động & thông số thời gian đèn
 * Dòng 2: Nhiệt độ & Độ ẩm từ cảm biến DHT20
 */
void lcd_display_task(void) {
    char line1[17];
    char line2[17];

    /* Dòng 1: Hiển thị trạng thái chế độ hiện tại */
    if (status >= AUTO_INIT && status <= AUTO_AMBER1_RED2) {
        snprintf(line1, sizeof(line1), "AUTO  R:%02d G:%02d ", time_red / 1000, time_green / 1000);
    } else if (status >= MAN_INIT && status <= MAN_AMBER1_RED2) {
        snprintf(line1, sizeof(line1), "MANUAL MODE     ");
    } else if (status == TUNING_RED) {
        snprintf(line1, sizeof(line1), "SET RED:   %02ds  ", temp_time_val / 1000);
    } else if (status == TUNING_AMBER) {
        snprintf(line1, sizeof(line1), "SET AMBER: %02ds  ", temp_time_val / 1000);
    } else if (status == TUNING_GREEN) {
        snprintf(line1, sizeof(line1), "SET GREEN: %02ds  ", temp_time_val / 1000);
    } else {
        snprintf(line1, sizeof(line1), "TRAFFIC SYSTEM  ");
    }

    /* Dòng 2: Hiển thị Nhiệt độ (T) và Độ ẩm (H) từ DHT20 */
    snprintf(line2, sizeof(line2), "T:%.1fC  H:%.1f%% ", temperature, humidity);

    lcd_goto_xy(0, 0);
    lcd_send_string(line1);
    lcd_goto_xy(1, 0);
    lcd_send_string(line2);
}
