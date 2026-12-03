#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

#include <stdint.h>

#define NUM_BUTTONS             5   /* 0..3: D7..D10, 4: nut B1/USER (PC13) */
#define BUTTON_ACTIVE_LOW       1   /* 1: nhan = muc 0 (Pull-Up), 0: nhan = muc 1 */
#define LONG_PRESS_TICKS        100 /* 100 * 10ms = 1000ms (1 giay) */
#define AUTO_REPEAT_TICKS       20  /* 20 * 10ms = 200ms lap lai khi giu nut */

void    button_read_task(void);     /* Task chay dinh ky 10ms trong Scheduler */
uint8_t isButtonPressed(uint8_t index);
uint8_t isButtonLongPressed(uint8_t index);
uint8_t isButtonHeld(uint8_t index);
void    button_clear_all(void);

#endif /* INC_BUTTON_H_ */
