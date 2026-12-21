/*
 * lcd.c
 *
 */

    
#include "LCD_display.h"
#include "global.h"
#include <stdio.h>
#include <string.h>

extern I2C_HandleTypeDef hi2c1;
extern int timer_counter[MAX_TIMERS];

/* ---- Tham số  */
#define LCD_TX_TIMEOUT_MS        10
#define LCD_CHARS_PER_TICK       4      /* 4 ký tự ~ 1.8 ms @100 kHz          */
#define LCD_POWERUP_TICKS        6      /* 60 ms sau khi thấy ACK, trước init */
#define LCD_PROBE_RETRY_TICKS    50     /* dò lại mỗi 500 ms                  */
#define LCD_FULL_REFRESH_TICKS   300    /* ép vẽ lại toàn bộ mỗi 3 s          */
#define LCD_FAILS_BEFORE_PROBE   3
#define LCD_PROBES_BEFORE_RESET  4
#define LCD_CELLS                (LCD_COLS * LCD_ROWS)

/* ---- Biến  để debug ------------------------------------------- */
volatile lcd_state_t lcd_state     = LCD_ST_PROBE;
volatile uint8_t     lcd_i2c_ack   = 0;
volatile uint16_t    lcd_i2c_errors = 0;
volatile uint16_t    lcd_task_calls = 0;              /* tăng mỗi lần lcd_task chạy */
volatile uint8_t     lcd_addr7      = LCD_I2C_ADDR_7BIT; /* địa chỉ 7-bit đang dùng (tự dò) */

/* ---- Biến nội bộ -------------------------------------------------------- */
static char    fb[LCD_CELLS];       /* nội dung muốn hiển thị  */
static char    shown[LCD_CELLS];    /* nội dung LCD đang có    */
static uint8_t cursor_pos  = 0xFF;  /* vị trí con trỏ DDRAM (0xFF = chưa biết) */
static uint8_t init_idx    = 0;
static uint8_t wait_ticks  = 0;
static uint8_t fail_cnt    = 0;
static uint8_t probe_fail  = 0;
static uint16_t refresh_ticks = 0;

/* Chuỗi khởi tạo HD44780 chế độ 4-bit. is_nibble=1: chỉ gửi nibble cao. */
typedef struct { uint8_t value; uint8_t is_nibble; } lcd_init_step_t;
static const lcd_init_step_t init_seq[] = {
    {0x30, 1}, {0x30, 1}, {0x30, 1},  /* ép về 8-bit (3 lần)           */
    {0x20, 1},                        /* chuyển sang 4-bit             */
    {0x28, 0},                        /* 4-bit, 2 dòng, font 5x8       */
    {0x08, 0},                        /* tắt hiển thị                  */
    {0x01, 0},                        /* clear                         */
    {0x06, 0},                        /* tự tăng địa chỉ, không shift  */
    {0x0C, 0}                         /* bật hiển thị, tắt con trỏ     */
};
#define INIT_STEPS  (sizeof(init_seq) / sizeof(init_seq[0]))


static uint8_t pack_byte(uint8_t *out, uint8_t value, uint8_t rs)
{
    uint8_t base = LCD_BIT_BL | rs;            /* RW luôn = 0 (chỉ ghi) */
    uint8_t hi = (uint8_t)((value & 0xF0) | base);
    uint8_t lo = (uint8_t)(((value << 4) & 0xF0) | base);
    out[0] = hi | LCD_BIT_EN;
    out[1] = hi;
    out[2] = lo | LCD_BIT_EN;
    out[3] = lo;
    return 4;
}

static HAL_StatusTypeDef lcd_tx(uint8_t *buf, uint16_t len)
{
    HAL_StatusTypeDef r = HAL_I2C_Master_Transmit(&hi2c1, (uint16_t)(lcd_addr7 << 1), buf, len,
                                                  LCD_TX_TIMEOUT_MS);
    if (r == HAL_OK) {
        lcd_i2c_ack = 1;
        fail_cnt = 0;
    } else {
        lcd_i2c_ack = 0;
        lcd_i2c_errors++;
        if (fail_cnt < 255) fail_cnt++;
        if (fail_cnt >= LCD_FAILS_BEFORE_PROBE) {
            lcd_state  = LCD_ST_PROBE;
            wait_ticks = 0;
            probe_fail = 0;
        }
    }
    return r;
}


static void i2c_recover(void)
{
    HAL_I2C_DeInit(&hi2c1);
    HAL_I2C_Init(&hi2c1);
}

static uint8_t ddram_addr(uint8_t pos)
{
    uint8_t row = pos / LCD_COLS;
    uint8_t col = pos % LCD_COLS;
    return (uint8_t)(0x80 | ((row ? 0x40 : 0x00) + col));
}



void lcd_init(void)
{
    memset(fb,    ' ', sizeof(fb));
    memset(shown, 0,   sizeof(shown));   /* 0 != ký tự in được -> buộc vẽ lần đầu */
    cursor_pos    = 0xFF;
    init_idx      = 0;
    wait_ticks    = 0;
    fail_cnt      = 0;
    probe_fail    = 0;
    refresh_ticks = 0;
    lcd_i2c_ack   = 0;
    lcd_state     = LCD_ST_PROBE;
}

uint8_t lcd_is_ready(void)
{
    return (lcd_state == LCD_ST_RUN);
}

void lcd_clear(void)
{
    memset(fb, ' ', sizeof(fb));
}

void lcd_put_line(uint8_t row, const char *str)
{
    if (row >= LCD_ROWS) return;
    char *dst = &fb[row * LCD_COLS];
    uint8_t i = 0;
    while (i < LCD_COLS && str[i] != '\0') {
        char c = str[i];
        dst[i] = (c >= 0x20 && c <= 0x7E) ? c : '?';
        i++;
    }
    while (i < LCD_COLS) dst[i++] = ' ';
}


static void lcd_flush_step(void)
{
    uint8_t buf[LCD_CHARS_PER_TICK * 8];
    uint8_t list[LCD_CHARS_PER_TICK];
    uint8_t n = 0, cnt = 0;
    uint8_t cur = cursor_pos;

    for (uint8_t pos = 0; pos < LCD_CELLS && cnt < LCD_CHARS_PER_TICK; pos++) {
        if (fb[pos] == shown[pos]) continue;

        if (cur != pos) {
            n += pack_byte(&buf[n], ddram_addr(pos), 0);
            cur = pos;
        }
        n += pack_byte(&buf[n], (uint8_t)fb[pos], LCD_BIT_RS);
        list[cnt++] = pos;

        cur++;

        if (cur == LCD_COLS || cur == LCD_CELLS) cur = 0xFF;
    }

    if (cnt == 0) return;
    if (lcd_tx(buf, n) == HAL_OK) {
        for (uint8_t i = 0; i < cnt; i++) shown[list[i]] = fb[list[i]];
        cursor_pos = cur;
    } else {
        cursor_pos = 0xFF;
    }
}


static uint8_t probe_addr(uint8_t a7)
{
    return HAL_I2C_IsDeviceReady(&hi2c1, (uint16_t)(a7 << 1), 1, 5) == HAL_OK;
}

static uint8_t scan_for_lcd(void)
{
    for (uint8_t a = 0x20; a <= 0x3F; a++) {
        if (a == 0x38 || a == lcd_addr7) continue;
        if (probe_addr(a)) { lcd_addr7 = a; return 1; }
    }
    return 0;
}

void lcd_task(void)
{
    lcd_task_calls++;
    if (wait_ticks > 0) { wait_ticks--; return; }

    switch (lcd_state) {

    case LCD_ST_PROBE:
        /* Thử địa chỉ hiện tại, nếu không ACK thì quét 0x20..0x3F (bỏ 0x38 = DHT20) */
        if (probe_addr(lcd_addr7) || scan_for_lcd()) {
            lcd_i2c_ack = 1;
            fail_cnt    = 0;
            probe_fail  = 0;
            init_idx    = 0;
            lcd_state   = LCD_ST_INIT;
            wait_ticks  = LCD_POWERUP_TICKS;
        } else {
            lcd_i2c_ack = 0;
            lcd_i2c_errors++;
            if (++probe_fail >= LCD_PROBES_BEFORE_RESET) {
                probe_fail = 0;
                i2c_recover();
            }
            wait_ticks = LCD_PROBE_RETRY_TICKS;
        }
        break;

    case LCD_ST_INIT: {
        uint8_t buf[4];
        uint8_t len;
        const lcd_init_step_t *s = &init_seq[init_idx];

        if (s->is_nibble) {
            uint8_t d = (uint8_t)((s->value & 0xF0) | LCD_BIT_BL);
            buf[0] = d | LCD_BIT_EN;
            buf[1] = d;
            len = 2;
        } else {
            len = pack_byte(buf, s->value, 0);
        }

        if (lcd_tx(buf, len) == HAL_OK) {
            if (++init_idx >= INIT_STEPS) {
                memset(shown, 0, sizeof(shown));
                cursor_pos    = 0;
                refresh_ticks = 0;
                lcd_state     = LCD_ST_RUN;
            }
        }

        break;
    }

    case LCD_ST_RUN:
        if (++refresh_ticks >= LCD_FULL_REFRESH_TICKS) {
            refresh_ticks = 0;
            memset(shown, 0, sizeof(shown));
        }
        lcd_flush_step();
        break;

    default:
        lcd_state = LCD_ST_PROBE;
        break;
    }
}



static int clamp99(int v) { return (v < 0) ? 0 : (v > 99 ? 99 : v); }

static void fmt_env(char *dst, size_t n)
{
    int t10 = (int)(temperature * 10.0f + (temperature >= 0.0f ? 0.5f : -0.5f));
    int h   = (int)(humidity + 0.5f);
    const char *sg = "";
    if (t10 < 0) { sg = "-"; t10 = -t10; }
    snprintf(dst, n, "T:%s%d.%dC H:%d%%", sg, t10 / 10, t10 % 10, h);
}

void lcd_display_task(void)
{
    static uint8_t splash = 8;      /* 8 x 200 ms = 1.6 s hiện kết quả test ACK */
    char t[40];

    /* --- Kiểm tra nhanh: hiện khi LCD đã init xong và I2C được ACK --- */
    if (splash > 0) {
        if (lcd_state == LCD_ST_RUN) {
            snprintf(t, sizeof t, "LCD I2C: OK");
            lcd_put_line(0, t);
            snprintf(t, sizeof t, "ADDR 0x%02X ACK", lcd_addr7);
            lcd_put_line(1, t);
            splash--;
        }
        return;
    }

    if (status >= AUTO_INIT && status <= AUTO_AMBER1_RED2) {
        const char *ph =
            (status == AUTO_RED1_GREEN2)  ? "R1-G2" :
            (status == AUTO_RED1_AMBER2)  ? "R1-Y2" :
            (status == AUTO_GREEN1_RED2)  ? "G1-R2" :
            (status == AUTO_AMBER1_RED2)  ? "Y1-R2" : "";

        int sec = (timer_counter[0] * TIME_PERIOD + 999) / 1000;
        int amb = time_amber / 1000;
        int t1 = 0, t2 = 0;

        if (status == AUTO_RED1_GREEN2)      { t1 = sec + amb; t2 = sec;       }
        else if (status == AUTO_RED1_AMBER2) { t1 = sec;       t2 = sec;       }
        else if (status == AUTO_GREEN1_RED2) { t1 = sec;       t2 = sec + amb; }
        else if (status == AUTO_AMBER1_RED2) { t1 = sec;       t2 = sec;       }


        snprintf(t, sizeof t, "AUTO   %s", ph);
        lcd_put_line(0, t);
        snprintf(t, sizeof t, "T1:%02d  T2:%02d",
                 clamp99(t1), clamp99(t2));
        lcd_put_line(1, t);

    } else if (status >= MAN_INIT && status <= MAN_AMBER1_RED2) {
        const char *ph =
            (status == MAN_RED1_GREEN2)  ? "R1-G2" :
            (status == MAN_RED1_AMBER2)  ? "R1-Y2" :
            (status == MAN_GREEN1_RED2)  ? "G1-R2" :
            (status == MAN_AMBER1_RED2)  ? "Y1-R2" : "";
        snprintf(t, sizeof t, "MANUAL %s", ph);
        lcd_put_line(0, t);
        fmt_env(t, sizeof t);
        lcd_put_line(1, t);

    } else if (status >= TUNING_INIT && status <= TUNING_GREEN) {
        const char *name =
            (status == TUNING_RED)   ? "RED"   :
            (status == TUNING_AMBER) ? "AMBER" :
            (status == TUNING_GREEN) ? "GREEN" : "";
        snprintf(t, sizeof t, "SETTING %s", name);
        lcd_put_line(0, t);
        snprintf(t, sizeof t, "Value: %02ds", clamp99(temp_time_val / 1000));
        lcd_put_line(1, t);

    } else {
        lcd_put_line(0, "TRAFFIC SYSTEM");
        fmt_env(t, sizeof t);
        lcd_put_line(1, t);
    }
}

uint8_t lcd_i2c_scan(uint8_t *found, uint8_t max_found)
{
    uint8_t n = 0;
    for (uint8_t a = 1; a < 128; a++) {
        if (HAL_I2C_IsDeviceReady(&hi2c1, (uint16_t)(a << 1), 1, 5) == HAL_OK) {
            if (n < max_found) found[n] = a;
            n++;
        }
    }
    return n;
}


