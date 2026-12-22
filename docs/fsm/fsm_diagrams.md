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

    TUNING --> AUTO : Giữ BTN_0 >= 1s hoặc hết 15s (Timer 2)<br/>hoặc BTN_0 / BTN_3 hợp lệ tại TUNING_GREEN
```

## 2. Máy trạng thái Tự động (`fsm_automatic`)

```mermaid
stateDiagram-v2
    [*] --> AUTO_INIT
    AUTO_INIT --> AUTO_RED1_GREEN2

    AUTO_RED1_GREEN2 --> AUTO_RED1_AMBER2 : timer_flag[0] == 1
    AUTO_RED1_AMBER2 --> AUTO_GREEN1_RED2 : timer_flag[0] == 1
    AUTO_GREEN1_RED2 --> AUTO_AMBER1_RED2 : timer_flag[0] == 1
    AUTO_AMBER1_RED2 --> AUTO_RED1_GREEN2 : timer_flag[0] == 1
```

*(Từ 4 trạng thái chính: `BTN_0` → `MAN_INIT`; `BTN_1` → `TUNING_INIT`.)*

## 3. Máy trạng thái Bằng tay (`fsm_manual`)

```mermaid
stateDiagram-v2
    [*] --> MAN_INIT
    MAN_INIT --> MAN_RED1_GREEN2

    MAN_RED1_GREEN2 --> MAN_RED1_AMBER2 : BTN_2
    MAN_RED1_AMBER2 --> MAN_GREEN1_RED2 : BTN_2
    MAN_GREEN1_RED2 --> MAN_AMBER1_RED2 : BTN_2
    MAN_AMBER1_RED2 --> MAN_RED1_GREEN2 : BTN_2
```

*(Từ 4 trạng thái chính: `BTN_0` hoặc `timer_flag[1] == 1` (10 s) → `AUTO_INIT`; `BTN_1` → `TUNING_INIT`.)*

## 4. Máy trạng thái Chỉnh thời gian (`fsm_setting`)

```mermaid
stateDiagram-v2
    [*] --> TUNING_INIT
    TUNING_INIT --> TUNING_RED

    TUNING_RED --> TUNING_AMBER : BTN_0 (bỏ qua)<br/>BTN_3 hợp lệ (Đỏ > Vàng)
    TUNING_AMBER --> TUNING_GREEN : BTN_0 (bỏ qua)<br/>BTN_3 hợp lệ (Vàng < Đỏ)
    TUNING_GREEN --> AUTO_INIT : BTN_0 / BTN_3 hợp lệ (Xanh + Vàng <= 99s)<br/>hoặc giữ BTN_0 >= 1s / timer_flag[2] == 1

    TUNING_RED --> AUTO_INIT : Giữ BTN_0 >= 1s / timer_flag[2] == 1
    TUNING_AMBER --> AUTO_INIT : Giữ BTN_0 >= 1s / timer_flag[2] == 1
    AUTO_INIT --> [*]
```

*(Trong 3 trạng thái chỉnh: `BTN_1` tăng `+1 s` (giữ ≥ 1 s tự tăng qua `timer_flag[3] == 1`), `BTN_2` giảm `-1 s`, nháy đèn 2 Hz qua `timer_flag[4] == 1`; nhấn `BTN_3` không hợp lệ thì giữ nguyên trạng thái.)*
