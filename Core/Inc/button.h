#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

#include <stdint.h>

#define NUM_BUTTONS             4
#define BUTTON_PRESSED          GPIO_PIN_RESET   // Đổi thành GPIO_PIN_SET nếu tích cực mức cao
#define BUTTON_RELEASED         ((BUTTON_PRESSED == GPIO_PIN_RESET) ? GPIO_PIN_SET : GPIO_PIN_RESET)
#define LONG_PRESS_TICKS        100              // 100 * 10ms = 1000ms (1 giây)
#define AUTO_REPEAT_TICKS       20               // 20 * 10ms = 200ms lặp lại khi giữ nút

void button_read_task(void);                     // Task chạy định kỳ 10ms trong Scheduler
uint8_t isButtonPressed(uint8_t index);
uint8_t isButtonLongPressed(uint8_t index);

#endif /* INC_BUTTON_H_ */
