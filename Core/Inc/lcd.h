#ifndef INC_LCD_H_
#define INC_LCD_H_

#include <stdint.h>

#define LCD_I2C_ADDR    0x27   // Địa chỉ 7-bit (tự động dịch trái 1 bit khi gọi HAL)

void lcd_init(void);
void lcd_clear(void);
void lcd_set_cursor(uint8_t row, uint8_t col);
void lcd_print_str(const char *str);
void lcd_print_line(uint8_t row, const char *str); // In đủ 16 ký tự chống nhấp nháy

#endif /* INC_LCD_H_ */
