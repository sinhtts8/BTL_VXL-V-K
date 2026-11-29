#include "fsm_manual.h"
#include "global.h"
#include "traffic_light.h"
#include "button.h"
#include "lcd.h"

static void update_manual_lcd(const char *phase_text) {
    lcd_print_line(0, "MODE: MANUAL");
    lcd_print_line(1, phase_text);
}

void fsm_manual_run(void) {
    if (g_system_mode != MODE_MANUAL) return;

    if (isButtonPressed(0)) {
        system_switch_mode(MODE_TUNING);
        return;
    }

    switch (g_manual_state) {
        case MAN_INIT:
            // Khởi tạo an toàn: Tuyến 1 Đỏ, Tuyến 2 Xanh
            traffic_set_both(TL_RED, TL_GREEN);
            g_manual_state = MAN_RED1_GREEN2;
            update_manual_lcd("R1:RED   R2:GRN");
            break;

        case MAN_RED1_GREEN2:
            if (isButtonPressed(1)) {
                traffic_set_both(TL_RED, TL_AMBER);
                g_manual_state = MAN_RED1_AMBER2;
                update_manual_lcd("R1:RED   R2:AMB");
            }
            break;

        case MAN_RED1_AMBER2:
            if (isButtonPressed(1)) {
                traffic_set_both(TL_GREEN, TL_RED);
                g_manual_state = MAN_GREEN1_RED2;
                update_manual_lcd("R1:GRN   R2:RED");
            }
            break;

        case MAN_GREEN1_RED2:
            if (isButtonPressed(1)) {
                traffic_set_both(TL_AMBER, TL_RED);
                g_manual_state = MAN_AMBER1_RED2;
                update_manual_lcd("R1:AMB   R2:RED");
            }
            break;

        case MAN_AMBER1_RED2:
            if (isButtonPressed(1)) {
                traffic_set_both(TL_RED, TL_GREEN);
                g_manual_state = MAN_RED1_GREEN2;
                update_manual_lcd("R1:RED   R2:GRN");
            }
            break;

        default:
            g_manual_state = MAN_INIT;
            break;
    }
}
