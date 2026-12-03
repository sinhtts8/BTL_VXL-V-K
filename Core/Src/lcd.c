#include "lcd.h"
#include "main.h"
#include <stdio.h>
#include <string.h>

extern I2C_HandleTypeDef hi2c1;

#define LCD_BACKLIGHT   0x08
#define LCD_EN          0x04
#define LCD_RS          0x01

static uint8_t lcd_addr_7bit = LCD_I2C_ADDR;
static uint8_t lcd_ready     = 0;
static char    lcd_cache[2][17];

static void lcd_write_nibble(uint8_t nibble, uint8_t rs) {
    if (!lcd_ready) return;
    uint8_t data = (nibble & 0xF0) | LCD_BACKLIGHT | (rs ? LCD_RS : 0x00);
    uint8_t seq[2] = { (uint8_t)(data | LCD_EN), data };
    HAL_I2C_Master_Transmit(&hi2c1, (uint16_t)(lcd_addr_7bit << 1), seq, 2, 10);
}

static void lcd_send_byte(uint8_t byte, uint8_t rs) {
    lcd_write_nibble(byte & 0xF0, rs);
    lcd_write_nibble((byte << 4) & 0xF0, rs);
}

static void lcd_send_cmd(uint8_t cmd) {
    lcd_send_byte(cmd, 0);
}

static void lcd_send_data(uint8_t data) {
    lcd_send_byte(data, 1);
}

void lcd_init(void) {
    lcd_ready = 0;
    memset(lcd_cache, ' ', sizeof(lcd_cache));
    lcd_cache[0][16] = '\0';
    lcd_cache[1][16] = '\0';

    /* Tu dong do dia chi LCD pho bien (0x27, 0x21 OhStem/BKIT, 0x3F) */
    const uint8_t candidates[4] = { LCD_I2C_ADDR, 0x21, 0x27, 0x3F };
    for (uint8_t i = 0; i < 4; i++) {
        if (HAL_I2C_IsDeviceReady(&hi2c1, (uint16_t)(candidates[i] << 1), 2, 10) == HAL_OK) {
            lcd_addr_7bit = candidates[i];
            lcd_ready     = 1;
            break;
        }
    }
    if (!lcd_ready) {
        return;
    }

    /* Chi goi 1 lan trong main() truoc khi vao Scheduler */
    HAL_Delay(50);
    lcd_write_nibble(0x30, 0);
    HAL_Delay(5);
    lcd_write_nibble(0x30, 0);
    HAL_Delay(1);
    lcd_write_nibble(0x30, 0);
    lcd_write_nibble(0x20, 0);   /* Chuyen sang che do 4-bit */

    lcd_send_cmd(0x28);          /* 4-bit, 2 dong, font 5x8 */
    lcd_send_cmd(0x0C);          /* Bật hien thi, tat con tro */
    lcd_send_cmd(0x06);          /* Tu dong dich con tro sang phai */
    lcd_clear();
}

void lcd_clear(void) {
    if (!lcd_ready) return;
    lcd_send_cmd(0x01);
    HAL_Delay(2);
    memset(lcd_cache, ' ', sizeof(lcd_cache));
    lcd_cache[0][16] = '\0';
    lcd_cache[1][16] = '\0';
}

void lcd_set_cursor(uint8_t row, uint8_t col) {
    if (!lcd_ready) return;
    uint8_t row_offsets[2] = {0x00, 0x40};
    if (row > 1) row = 1;
    if (col > 15) col = 15;
    lcd_send_cmd(0x80 | (row_offsets[row] + col));
}

void lcd_print_str(const char *str) {
    if (!lcd_ready || str == 0) return;
    while (*str) {
        lcd_send_data((uint8_t)(*str++));
    }
}

void lcd_print_line(uint8_t row, const char *str) {
    if (!lcd_ready || row > 1 || str == 0) return;
    char line_buf[17];
    snprintf(line_buf, sizeof(line_buf), "%-16.16s", str);

    if (strncmp(lcd_cache[row], line_buf, 16) == 0) {
        return;
    }
    memcpy(lcd_cache[row], line_buf, 17);
    lcd_set_cursor(row, 0);
    lcd_print_str(line_buf);
}
