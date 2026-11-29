/*
 * lcd.h
 *
 *  Created on: Nov 29, 2026
 *      Author: huyle
 */

#ifndef INC_LCD_H_
#define INC_LCD_H_

#include "main.h"

/*
 * Địa chỉ I2C 7-bit của LCD  0x27 hoặc 0x3F).
 * Dịch trái 1 bit (0x27 << 1 = 0x4E) theo hàm HAL_I2C_Master_Transmit.
 * Cập nhật lại giá trị này sau khi chạy I2C scan
 */
#define LCD_I2C_ADDR (0x27 << 1)

void lcd_init(void);
void lcd_clear(void);
void lcd_goto_xy(uint8_t row, uint8_t col);
void lcd_send_string(char *str);

void lcd_display_task(void);

#endif /* INC_LCD_H_ */
