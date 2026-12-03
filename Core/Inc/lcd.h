#ifndef INC_LCD_H_
#define INC_LCD_H_

#include <stdint.h>

#define LCD_I2C_ADDR    0x27   /* Dia chi 7-bit uu tien; lcd_init() tu do 0x21, 0x27, 0x3F */

void lcd_init(void);
void lcd_clear(void);
void lcd_set_cursor(uint8_t row, uint8_t col);
void lcd_print_str(const char *str);
void lcd_print_line(uint8_t row, const char *str); /* In du 16 ky tu, shadow cache chong nhap nhay */

#endif /* INC_LCD_H_ */
