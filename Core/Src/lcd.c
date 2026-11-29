#include "lcd.h"
#include "main.h"
#include <stdio.h>

extern I2C_HandleTypeDef hi2c1;

#define LCD_BACKLIGHT   0x08
#define LCD_EN          0x04
#define LCD_RS          0x01

static void lcd_write_nibble(uint8_t nibble, uint8_t rs) {
    uint8_t data = (nibble & 0xF0) | LCD_BACKLIGHT | (rs ? LCD_RS : 0x00);
    uint8_t seq[2] = { (uint8_t)(data | LCD_EN), data };
    HAL_I2C_Master_Transmit(&hi2c1, (LCD_I2C_ADDR << 1), seq, 2, 10);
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
    // Chỉ gọi 1 lần trong main() trước khi vào Scheduler
    HAL_Delay(50);
    lcd_write_nibble(0x30, 0);
    HAL_Delay(5);
    lcd_write_nibble(0x30, 0);
    HAL_Delay(1);
    lcd_write_nibble(0x30, 0);
    lcd_write_nibble(0x20, 0);   // Chuyển sang chế độ 4-bit

    lcd_send_cmd(0x28);          // 4-bit, 2 dòng, font 5x8
    lcd_send_cmd(0x0C);          // Bật hiển thị, tắt con trỏ
    lcd_send_cmd(0x06);          // Tự động dịch con trỏ sang phải
    lcd_clear();
}

void lcd_clear(void) {
    lcd_send_cmd(0x01);
    HAL_Delay(2);
}

void lcd_set_cursor(uint8_t row, uint8_t col) {
    uint8_t row_offsets[2] = {0x00, 0x40};
    if (row > 1) row = 1;
    if (col > 15) col = 15;
    lcd_send_cmd(0x80 | (row_offsets[row] + col));
}

void lcd_print_str(const char *str) {
    while (*str) {
        lcd_send_data((uint8_t)(*str++));
    }
}

void lcd_print_line(uint8_t row, const char *str) {
    char line_buf[17];
    snprintf(line_buf, sizeof(line_buf), "%-16.16s", str);
    lcd_set_cursor(row, 0);
    lcd_print_str(line_buf);
}
