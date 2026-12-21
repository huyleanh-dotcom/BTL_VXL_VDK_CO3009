/*
 * DHT20.c
 *
 *  Created on: Nov 29, 2026
 *      Author: huyle
 */

#include "DHT20.h"
#include "global.h"

extern I2C_HandleTypeDef hi2c1;

static uint8_t dht20_step = 0; // 0: Gửi lệnh kích đo or  1: Đọc dữ liệu

void dht20_init(void) {
    uint8_t status_byte = 0;
    uint8_t cmd_status = 0x71;

    HAL_Delay(100);
    HAL_I2C_Master_Transmit(&hi2c1, DHT20_I2C_ADDR, &cmd_status, 1, 10);
    HAL_I2C_Master_Receive(&hi2c1, DHT20_I2C_ADDR, &status_byte, 1, 10);

    /* Kiểm tra bit[3] của thanh ghi trạng thái; nếu chưa hiệu chuẩn (0x18) thì reset thanh ghi */
    if ((status_byte & 0x18) != 0x18) {
        uint8_t reset_cmd1[3] = {0x1B, 0x00, 0x00};
        uint8_t reset_cmd2[3] = {0x1C, 0x00, 0x00};
        uint8_t reset_cmd3[3] = {0x1E, 0x00, 0x00};
        HAL_I2C_Master_Transmit(&hi2c1, DHT20_I2C_ADDR, reset_cmd1, 3, 10);
        HAL_I2C_Master_Transmit(&hi2c1, DHT20_I2C_ADDR, reset_cmd2, 3, 10);
        HAL_I2C_Master_Transmit(&hi2c1, DHT20_I2C_ADDR, reset_cmd3, 3, 10);
        HAL_Delay(10);
    }
    dht20_step = 0;
}

void dht20_read_task(void) {
    if (dht20_step == 0) {
        /* Bước 1: Gửi lệnh kích hoạt phép đo */
        uint8_t trigger_cmd[3] = {0xAC, 0x33, 0x00};
        if (HAL_I2C_Master_Transmit(&hi2c1, DHT20_I2C_ADDR, trigger_cmd, 3, 10) == HAL_OK) {
            dht20_step = 1;
        }
    } else {
        /* đủ >80ms: Đọc 7 byte dữ liệu */
        uint8_t rx_buf[7] = {0};
        if (HAL_I2C_Master_Receive(&hi2c1, DHT20_I2C_ADDR, rx_buf, 7, 10) == HAL_OK) {
            /* Bit[7] của byte trạng thái rx_buf[0] == 0 là cảm biến đã đo xong */
            if ((rx_buf[0] & 0x80) == 0) {
                uint32_t raw_humi = ((uint32_t)rx_buf[1] << 12) |
                                    ((uint32_t)rx_buf[2] << 4)  |
                                    ((uint32_t)rx_buf[3] >> 4);

                uint32_t raw_temp = (((uint32_t)rx_buf[3] & 0x0F) << 16) |
                                    ((uint32_t)rx_buf[4] << 8)  |
                                    ((uint32_t)rx_buf[5]);

                /* Công thức chuyển đổi */
                humidity    = ((float)raw_humi / 1048576.0f) * 100.0f;
                temperature = ((float)raw_temp / 1048576.0f) * 200.0f - 50.0f;
            }
        }
        dht20_step = 0;
    }
}
