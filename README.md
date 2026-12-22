# BTL_VXL_VDK_CO3009 – Hệ thống Đèn Giao Thông trên XNUCLEO-F103RB

Hệ thống điều khiển đèn giao thông 2 tuyến chạy trên vi điều khiển **STM32F103RB (NUCLEO-F103RB)** sử dụng **Cooperative Scheduler O(1)** (delta queue, tick 10 ms từ TIM2), hỗ trợ 3 chế độ vận hành (`AUTO`, `MANUAL`, `TUNING`), đọc cảm biến nhiệt độ/độ ẩm **DHT20** (non-blocking) và hiển thị lên **LCD 16x2 I2C (PCF8574)**.

---

## 1. Thông tin nhóm & Phân công

| Thành viên | Họ tên | MSSV | Vai trò |
| :--- | :--- | :--- | :--- |
| **A** | `Nguyễn Ngọc Anh Khoa` | `2411640` | Cấu hình dự án, Scheduler O(1), Software Timer, 3 máy trạng thái FSM, sơ đồ, README, báo cáo. |
| **B** | `Lê Anh Huy` | `2411184` | Giữ mạch XNUCLEO-F103RB, kiểm thử phần cứng, driver thiết bị (Button, Traffic Light, DHT20, LCD), tích hợp `main.c`, kiểm thử tổng thể, demo. |

---

## 2. Tính năng & Chức năng nút nhấn theo chế độ

### 3 chế độ hoạt động
1. **AUTO (Tự động):** Điều tiết 2 tuyến tuần hoàn theo chu kỳ `Đỏ = Xanh + Vàng` (mặc định: Đỏ `5 s`, Vàng `2 s`, Xanh `3 s`), đảm bảo không bao giờ 2 tuyến cùng sáng Xanh.
2. **MANUAL (Bằng tay):** Chuyển pha thủ công theo đúng trình tự an toàn (đi qua pha Vàng). Tự động quay về `AUTO` nếu không thao tác sau **10 s**.
3. **TUNING (Chỉnh thời gian):** Tạm ngừng điều tiết; đèn màu đang chỉnh nhấp nháy **2 Hz** trên cả 2 tuyến. Hỗ trợ kiểm tra ràng buộc `Đỏ = Xanh + Vàng` và `1 s ≤ thời gian ≤ 99 s`. Tự động quay về `AUTO` nếu không thao tác sau **15 s**.

### Bảng chức năng 4 nút nhấn

| Nút | Chân | Trong `AUTO` | Trong `MANUAL` | Trong `TUNING` |
| :--- | :---: | :--- | :--- | :--- |
| **BTN_0** | PA8 (D7) | Chuyển sang `MANUAL` | Quay về `AUTO` | Bỏ qua (không lưu), chuyển màu kế tiếp (`RED -> AMBER -> GREEN -> AUTO`) |
| **BTN_1** | PA9 (D8) | Chuyển sang `TUNING` | Chuyển sang `TUNING` | Tăng `+1 s` (nhấn giữ ≥ 1 s: tự tăng mỗi `500 ms`, vòng `1..99 s`) |
| **BTN_2** | PC7 (D9) | – | Đổi sang pha đèn kế tiếp & reset timeout 10 s | Giảm `-1 s` (vòng `99..1 s`) |
| **BTN_3** | PB6 (D10) | – | – | Lưu giá trị (nếu hợp lệ) & tự chuyển bước kế tiếp (`RED -> AMBER -> GREEN -> AUTO`) |

---

## 3. Cấu trúc thư mục

```text
BTL_VXL_VDK_CO3009/
├── BTL_VXL.ioc                  # Cấu hình STM32CubeMX (NUCLEO-F103RB, SWD, TIM2 10ms, I2C1)
├── Core/
│   ├── Inc/ & Src/
│   │   ├── main.c               # Khởi tạo ngoại vi, đăng ký 8 task vào Scheduler, TIM2 callback
│   │   ├── global.h/.c          # Enum trạng thái, biến toàn cục (status, time_*, temp/humi)
│   │   ├── scheduler.h/.c       # Cooperative Scheduler O(1) (delta queue, free list, one-shot)
│   │   ├── timer.h/.c           # 10 Software Timer chạy bằng task 10 ms
│   │   ├── button.h/.c          # Đọc 4 nút nhấn mỗi 10 ms, chống dội, phát hiện nhấn giữ 1 s
│   │   ├── traffic_light.h/.c   # Driver xuất 2-bit điều khiển đèn 2 tuyến + nháy 2 Hz
│   │   ├── DHT20.h/.c           # Driver cảm biến nhiệt độ/độ ẩm DHT20 (I2C1, non-blocking)
│   │   ├── LCD_display.h/.c     # Driver LCD 16x2 I2C PCF8574 (4-bit) & task cập nhật 200 ms
│   │   ├── fsm_automatic.h/.c   # Máy trạng thái chế độ AUTO (không gọi HAL trực tiếp)
│   │   ├── fsm_manual.h/.c      # Máy trạng thái chế độ MANUAL (không gọi HAL trực tiếp)
│   │   └── fsm_setting.h/.c     # Máy trạng thái chế độ TUNING (không gọi HAL trực tiếp)
│   └── Startup/
├── Drivers/                     # STM32F1xx HAL & CMSIS
└── docs/
    ├── pin_mapping.md           # Bảng tra chân Arduino D3–D10, I2C1, LED/B1
    ├── fsm/fsm_diagrams.md      # 4 sơ đồ FSM (mode_switch, automatic, manual, setting)
    └── test/                    # Log kiểm thử phần cứng, scheduler, module và tổng thể
```

---

## 4. Hướng dẫn Build & Nạp chương trình

### Yêu cầu
- **STM32CubeIDE** (đã cài gói STM32F1).
- Board **XNUCLEO-F103RB** + cáp USB nạp ST-LINK.

### Các bước Build
1. Mở STM32CubeIDE → `File` → `Import` → `Existing Projects into Workspace` → chọn thư mục `BTL_VXL_VDK_CO3009`.
2. Kiểm tra bật hỗ trợ in số thực cho LCD: `Project Properties` → `C/C++ Build` → `Settings` → `MCU Settings` → tích **"Use float with printf from newlib-nano"**.
3. Nhấn `Project` → `Build Project` (`Ctrl + B`), đảm bảo **0 error**.

### Các bước Nạp (Flash)
1. Kết nối board XNUCLEO-F103RB qua cổng USB ST-LINK.
2. Lưu ý cấu hình trong `.ioc`: `SYS -> Debug = Serial Wire` (tránh khóa cổng nạp SWD).
3. Nhấn **Run** (`F11` hoặc biểu tượng Run) để nạp firmware xuống mạch.

---

## 5. Tài liệu liên quan
- Bảng tra chân kết nối: [docs/pin_mapping.md](docs/pin_mapping.md)
- Sơ đồ máy trạng thái (FSM): [docs/fsm/fsm_diagrams.md](docs/fsm/fsm_diagrams.md)
- Nhật ký kiểm thử tổng thể: [docs/test/system_test.md](docs/test/system_test.md)

---

## 6. Tiến độ thực hiện (B1 – B7)

- [x] **Bước 1–2:** Tạo repo, README, khởi tạo dự án NUCLEO-F103RB, bảng tra chân D3–D10
- [x] **Bước 3:** Kiểm thử phần cứng (LED PA5, tổ hợp đèn, mức logic nút nhấn, quét I2C)
- [x] **Bước 4:** Hiện thực và kiểm thử Scheduler O(1) trên mạch
- [x] **Bước 5:** Hiện thực Software Timer, các driver (Button, Traffic Light, DHT20, LCD) và demo module
- [x] **Bước 6:** Thiết kế sơ đồ FSM, hiện thực 3 máy trạng thái, tích hợp `main.c` và kiểm thử biên
- [x] **Bước 7:** Kiểm thử ổn định tổng thể, hoàn chỉnh README, merge `main` và gắn tag `v1.0-final`
