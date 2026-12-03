#include "button.h"
#include "main.h"

#if BUTTON_ACTIVE_LOW
#define BUTTON_PRESSED_LVL   GPIO_PIN_RESET
#define BUTTON_RELEASED_LVL  GPIO_PIN_SET
#else
#define BUTTON_PRESSED_LVL   GPIO_PIN_SET
#define BUTTON_RELEASED_LVL  GPIO_PIN_RESET
#endif

static GPIO_TypeDef *const BTN_PORT[NUM_BUTTONS] = {
    BTN_1_GPIO_Port, BTN_2_GPIO_Port, BTN_3_GPIO_Port, BTN_4_GPIO_Port, B1_GPIO_Port
};
static const uint16_t BTN_PIN[NUM_BUTTONS] = {
    BTN_1_Pin, BTN_2_Pin, BTN_3_Pin, BTN_4_Pin, B1_Pin
};

static GPIO_PinState reg0[NUM_BUTTONS]         = {BUTTON_RELEASED_LVL, BUTTON_RELEASED_LVL, BUTTON_RELEASED_LVL, BUTTON_RELEASED_LVL, BUTTON_RELEASED_LVL};
static GPIO_PinState reg1[NUM_BUTTONS]         = {BUTTON_RELEASED_LVL, BUTTON_RELEASED_LVL, BUTTON_RELEASED_LVL, BUTTON_RELEASED_LVL, BUTTON_RELEASED_LVL};
static GPIO_PinState reg2[NUM_BUTTONS]         = {BUTTON_RELEASED_LVL, BUTTON_RELEASED_LVL, BUTTON_RELEASED_LVL, BUTTON_RELEASED_LVL, BUTTON_RELEASED_LVL};
static GPIO_PinState stable_state[NUM_BUTTONS] = {BUTTON_RELEASED_LVL, BUTTON_RELEASED_LVL, BUTTON_RELEASED_LVL, BUTTON_RELEASED_LVL, BUTTON_RELEASED_LVL};

static uint16_t hold_counter[NUM_BUTTONS]      = {0};
static uint8_t  pressed_flag[NUM_BUTTONS]      = {0};
static uint8_t  long_pressed_flag[NUM_BUTTONS] = {0};

void button_read_task(void) {
    for (uint8_t i = 0; i < NUM_BUTTONS; i++) {
        reg2[i] = reg1[i];
        reg1[i] = reg0[i];
        reg0[i] = HAL_GPIO_ReadPin(BTN_PORT[i], BTN_PIN[i]);

        /* Chong doi 3 mau lien tiep (30ms) */
        if ((reg0[i] == reg1[i]) && (reg1[i] == reg2[i])) {
            if (stable_state[i] != reg2[i]) {
                stable_state[i] = reg2[i];
                if (stable_state[i] == BUTTON_PRESSED_LVL) {
                    pressed_flag[i] = 1;
                    hold_counter[i] = LONG_PRESS_TICKS;
                } else {
                    hold_counter[i] = 0;
                }
            } else if (stable_state[i] == BUTTON_PRESSED_LVL) {
                if (hold_counter[i] > 0) {
                    hold_counter[i]--;
                    if (hold_counter[i] == 0) {
                        long_pressed_flag[i] = 1;
                        hold_counter[i]      = AUTO_REPEAT_TICKS;
                    }
                }
            }
        }
    }
}

uint8_t isButtonPressed(uint8_t index) {
    if (index >= NUM_BUTTONS) return 0;
    if (pressed_flag[index]) {
        pressed_flag[index] = 0;
        return 1;
    }
    return 0;
}

uint8_t isButtonLongPressed(uint8_t index) {
    if (index >= NUM_BUTTONS) return 0;
    if (long_pressed_flag[index]) {
        long_pressed_flag[index] = 0;
        return 1;
    }
    return 0;
}

uint8_t isButtonHeld(uint8_t index) {
    if (index >= NUM_BUTTONS) return 0;
    return (stable_state[index] == BUTTON_PRESSED_LVL) ? 1U : 0U;
}

void button_clear_all(void) {
    for (uint8_t i = 0; i < NUM_BUTTONS; i++) {
        pressed_flag[i]      = 0;
        long_pressed_flag[i] = 0;
    }
}
