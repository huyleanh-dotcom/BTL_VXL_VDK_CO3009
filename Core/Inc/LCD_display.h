/*
 * LCD_display.h
 *
 *  Created on: Nov 29, 2026
 *      Author: huyle
 */

#ifndef INC_LCD_H_
#define INC_LCD_H_

#include "main.h"
#include <stdint.h>

#define LCD_I2C_ADDR_7BIT   0x21
#define LCD_I2C_ADDR        (LCD_I2C_ADDR_7BIT << 1)

#define LCD_BIT_RS  0x01
#define LCD_BIT_RW  0x02
#define LCD_BIT_EN  0x04
#define LCD_BIT_BL  0x08

#define LCD_COLS    16
#define LCD_ROWS    2

typedef enum {
    LCD_ST_PROBE = 0,
    LCD_ST_INIT  = 1,
    LCD_ST_RUN   = 2
} lcd_state_t;

extern volatile lcd_state_t lcd_state;
extern volatile uint8_t     lcd_i2c_ack;
extern volatile uint16_t    lcd_i2c_errors;
extern volatile uint16_t    lcd_task_calls;
extern volatile uint8_t     lcd_addr7;

void    lcd_init(void);
void    lcd_task(void);
void    lcd_display_task(void);
void    lcd_clear(void);
void    lcd_put_line(uint8_t row, const char *str);
uint8_t lcd_is_ready(void);

uint8_t lcd_i2c_scan(uint8_t *found, uint8_t max_found);

#endif