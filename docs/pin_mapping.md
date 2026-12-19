# Bảng tra chân kết nối (NUCLEO-F103RB)

Bảng ánh xạ giữa hàng chân Arduino (D3–D10), chân STM32F103RB, User Label trong `BTL_VXL.ioc` và thiết bị ngoại vi:

| Chân Arduino | Chân STM32 | User Label | Thiết bị | Chế độ |
| :--- | :--- | :--- | :--- | :--- |
| D3 | PB3 | `TL1_A` | Đèn giao thông 1 – bit A | Output Push-Pull |
| D4 | PB5 | `TL1_B` | Đèn giao thông 1 – bit B | Output Push-Pull |
| D5 | PB4 | `TL2_A` | Đèn giao thông 2 – bit A | Output Push-Pull |
| D6 | PB10 | `TL2_B` | Đèn giao thông 2 – bit B | Output Push-Pull |
| D7 | PA8 | `BTN_0` | Nút nhấn 0 | Input |
| D8 | PA9 | `BTN_1` | Nút nhấn 1 | Input |
| D9 | PC7 | `BTN_2` | Nút nhấn 2 | Input |
| D10 | PB6 | `BTN_3` | Nút nhấn 3 | Input |
| – | PB8 / PB9 | `I2C1 SCL / SDA` | DHT20 + LCD (khe I2C) | I2C |
| – | PA5 / PC13 | `LED / B1` | LED và nút USER trên mạch | Output / Input |

## Ghi chú cấu hình trong STM32CubeIDE (`BTL_VXL.ioc`)
- **Board:** NUCLEO-F103RB
- **SYS -> Debug:** Serial Wire
- **TIM2:** Prescaler = `7999`, Counter Period (ARR) = `9` (clock 8 MHz -> chu kỳ ngắt 10 ms), bật NVIC TIM2 global interrupt.
- **I2C1:** Standard Mode, 100 kHz, 7-bit addressing.
