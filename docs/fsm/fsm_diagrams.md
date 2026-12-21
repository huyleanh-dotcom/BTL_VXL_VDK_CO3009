# Sơ đồ Máy trạng thái (FSM) – Hệ thống Đèn Giao Thông CO3009

> **Hướng dẫn xuất PNG cho báo cáo (nếu cần):** Dán từng khối Mermaid bên dưới vào [mermaid.live](https://mermaid.live) hoặc draw.io rồi xuất ra 4 file `mode_switch.png`, `fsm_automatic.png`, `fsm_manual.png`, `fsm_setting.png` đặt cùng thư mục `docs/fsm/`.

## 1. Sơ đồ chuyển chế độ (`mode_switch`)

```mermaid
stateDiagram-v2
    [*] --> AUTO : Bật nguồn (INIT -> AUTO_INIT)

    AUTO --> MANUAL : BTN_0
    AUTO --> TUNING : BTN_1

    MANUAL --> AUTO : BTN_0 hoặc hết 10s (Timer 1)
    MANUAL --> TUNING : BTN_1

    TUNING --> AUTO : Giữ BTN_0 >= 1s hoặc hết 15s (Timer 2)\nhoặc BTN_0 / BTN_3 hợp lệ tại TUNING_GREEN
```

## 2. Máy trạng thái Tự động (`fsm_automatic`)

```mermaid
stateDiagram-v2
    [*] --> AUTO_INIT : INIT / AUTO_INIT
    AUTO_INIT --> AUTO_RED1_GREEN2 : mode = MODE_AUTO\nsetTimer(0, time_green)

    AUTO_RED1_GREEN2 --> AUTO_RED1_AMBER2 : timer_flag[0] == 1\nsetTimer(0, time_amber)
    AUTO_RED1_AMBER2 --> AUTO_GREEN1_RED2 : timer_flag[0] == 1\nsetTimer(0, time_green)
    AUTO_GREEN1_RED2 --> AUTO_AMBER1_RED2 : timer_flag[0] == 1\nsetTimer(0, time_amber)
    AUTO_AMBER1_RED2 --> AUTO_RED1_GREEN2 : timer_flag[0] == 1\nsetTimer(0, time_green)
```

*(Từ cả 4 trạng thái chính: nhấn `BTN_0` → `MAN_INIT`; nhấn `BTN_1` → `TUNING_INIT`.)*

## 3. Máy trạng thái Bằng tay (`fsm_manual`)

```mermaid
stateDiagram-v2
    [*] --> MAN_INIT
    MAN_INIT --> MAN_RED1_GREEN2 : mode = MODE_MANUAL\nsetTimer(1, 10s), bật R1-G2

    MAN_RED1_GREEN2 --> MAN_RED1_AMBER2 : BTN_2 / reset Timer 1 (10s)
    MAN_RED1_AMBER2 --> MAN_GREEN1_RED2 : BTN_2 / reset Timer 1 (10s)
    MAN_GREEN1_RED2 --> MAN_AMBER1_RED2 : BTN_2 / reset Timer 1 (10s)
    MAN_AMBER1_RED2 --> MAN_RED1_GREEN2 : BTN_2 / reset Timer 1 (10s)
```

*(Từ cả 4 trạng thái chính: nhấn `BTN_0` hoặc hết 10 s `timer_flag[1]` → `AUTO_INIT`; nhấn `BTN_1` → `TUNING_INIT`.)*

## 4. Máy trạng thái Chỉnh thời gian (`fsm_setting`)

```mermaid
stateDiagram-v2
    [*] --> TUNING_INIT
    TUNING_INIT --> TUNING_RED : mode = MODE_TUNING, temp = time_red\nsetTimer(2, 15s), setTimer(4, 250ms)

    TUNING_RED --> TUNING_AMBER : BTN_0 (không lưu)\nhoặc BTN_3 hợp lệ (temp > amber)
    TUNING_AMBER --> TUNING_GREEN : BTN_0 (không lưu)\nhoặc BTN_3 hợp lệ (temp < red)
    TUNING_GREEN --> [*] : BTN_0 (không lưu)\nhoặc BTN_3 hợp lệ (temp + amber <= 99s) -> AUTO_INIT

    TUNING_RED --> [*] : Giữ BTN_0 >= 1s / hết 15s -> AUTO_INIT
    TUNING_AMBER --> [*] : Giữ BTN_0 >= 1s / hết 15s -> AUTO_INIT
    TUNING_GREEN --> [*] : Giữ BTN_0 >= 1s / hết 15s -> AUTO_INIT
```

*(Tại cả 3 trạng thái `TUNING_*`: nháy đèn 2 Hz bằng Timer 4 `250 ms`; `BTN_1` tăng +1s (giữ ≥1s tự tăng mỗi `500 ms` bằng Timer 3); `BTN_2` giảm -1s; giữ `BTN_0` ≥1s (`is_button_pressed_1s(0)`) hoặc hết 15 s (`timer_flag[2]`) → thoát ngay về `AUTO_INIT`; nếu nhấn `BTN_3` với giá trị không hợp lệ thì không lưu và giữ nguyên trạng thái hiện tại để chỉnh lại.)*
