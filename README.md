# BTL_VXL_VDK_CO3009 – Hệ thống đèn giao thông trên XNUCLEO-F103RB

## 1. Thông tin nhóm và vai trò

| Thành viên | Họ tên | MSSV | Vai trò |
| :--- | :--- | :--- | :--- |
| **A** | `Nguyễn Ngọc Anh Khoa` | `2411640` | Phần mềm và tài liệu: cấu hình dự án, scheduler, software timer, 3 máy trạng thái, README, báo cáo. |
| **B** | `Lê Anh Huy` | `2411184` | Giữ mạch XNUCLEO-F103RB: kiểm thử phần cứng, driver thiết bị (nút nhấn, đèn giao thông, DHT20, LCD), tích hợp `main.c`, kiểm thử tổng thể, demo. |

## 2. Phân công theo bước

| Bước | Nội dung | Commit | Người làm |
| :--- | :--- | :--- | :--- |
| **B1–B2** | Repo, README, tạo dự án, cấu hình `.ioc`, bảng tra chân | C1 – C3 | A |
| **B3** | Kiểm thử phần cứng (LED, đèn, nút nhấn, I2C) | C4 – C7 | B |
| **B4** | `global` + scheduler O(1); kiểm thử scheduler trên mạch | C8 – C10 | A (C8, C9), B (C10) |
| **B5** | `software_timer`; `button`, `traffic_light`, `DHT20`, `LCD`; demo module | C11 – C16 | A (C11), B (C12–C16) |
| **B6** | Sơ đồ FSM, 3 máy trạng thái; tích hợp `main.c`, sửa lỗi | C17 – C22 | A (C17–C20), B (C21, C22) |
| **B7** | Kiểm thử tổng thể, README hoàn chỉnh, merge `main`, tag nộp bài | C23 – C25 | B (C23, C25), A (C24) |

## 3. Quy ước chung

### Quy ước Git
- **Nhánh:** `main` (bản nộp), `dev` (tích hợp), `feature/<ten>` (mỗi phần việc).
- Mỗi bước mở Pull Request từ `feature/<ten>` vào `dev`; thành viên còn lại review rồi merge.
- **Thông điệp commit:** `<loại>(<phạm vi>): <mô tả>`, trong đó `<loại>` là `feat`, `fix`, `test`, `docs`, `refactor`, `chore`.
- Mỗi commit phải build thành công trong STM32CubeIDE (`Project -> Build`, 0 error).

### Quy tắc kiến trúc và đặt tên
- Mỗi module gồm một cặp file `.h` / `.c` tương ứng trong `Core/Inc/` và `Core/Src/`.
- Chỉ `main.c` và các module driver phần cứng được phép gọi hàm `HAL_*`.
- Các file máy trạng thái (`fsm_*.c`) **không** gọi trực tiếp `HAL_GPIO_*`, `HAL_I2C_*`.
- Không sử dụng `HAL_Delay()` trong vòng lặp chính `while(1)` từ C10 trở đi.

## 4. Tiến độ thực hiện (B1 – B7)

- [ ] **Bước 1–2:** Tạo repo, README, khởi tạo dự án NUCLEO-F103RB, bảng tra chân D3–D10
- [ ] **Bước 3:** Kiểm thử phần cứng (LED PA5, tổ hợp đèn, mức logic nút nhấn, quét I2C)
- [ ] **Bước 4:** Hiện thực và kiểm thử Scheduler O(1) trên mạch
- [ ] **Bước 5:** Hiện thực Software Timer, các driver (Button, Traffic Light, DHT20, LCD) và demo module
- [ ] **Bước 6:** Thiết kế sơ đồ FSM, hiện thực 3 máy trạng thái, tích hợp `main.c` và sửa lỗi
- [ ] **Bước 7:** Kiểm thử tổng thể, hoàn chỉnh README, merge `main` và gắn tag `v1.0-final`
