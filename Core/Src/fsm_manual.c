#include "fsm_manual.h"
#include "global.h"
#include "traffic_light.h"
#include "button.h"
#include "scheduler.h"
#include "lcd.h"

#define MAN_AMBER_DELAY_TICKS   200U    /* 200 * 10ms = 2000ms pha Vang an toan */

static void update_manual_lcd(const char *phase_text) {
    lcd_print_line(0, "MODE: MANUAL");
    lcd_print_line(1, phase_text);
}

static void render_current_manual_lcd(void) {
    switch (g_manual_state) {
        case MAN_RED1_GREEN2: update_manual_lcd("R1:RED   R2:GRN"); break;
        case MAN_RED1_AMBER2: update_manual_lcd("R1:RED   R2:AMB"); break;
        case MAN_GREEN1_RED2: update_manual_lcd("R1:GRN   R2:RED"); break;
        case MAN_AMBER1_RED2: update_manual_lcd("R1:AMB   R2:RED"); break;
        case MAN_ALL_RED:     update_manual_lcd("R1:RED   R2:RED"); break;
        default:              update_manual_lcd("R1:RED   R2:RED"); break;
    }
}

/* One-shot callback: ket thuc pha Vang 2s o Tuyen 2 -> bat Xanh Tuyen 1 */
static void man_to_green1_red2_cb(void) {
    g_man_oneshot_id = NO_TASK_ID;
    if (g_system_mode != MODE_MANUAL || g_manual_state != MAN_RED1_AMBER2) {
        return;
    }
    traffic_set_both(TL_GREEN, TL_RED);
    g_manual_state = MAN_GREEN1_RED2;
    update_manual_lcd("R1:GRN   R2:RED");
}

/* One-shot callback: ket thuc pha Vang 2s o Tuyen 1 -> bat Xanh Tuyen 2 */
static void man_to_red1_green2_cb(void) {
    g_man_oneshot_id = NO_TASK_ID;
    if (g_system_mode != MODE_MANUAL || g_manual_state != MAN_AMBER1_RED2) {
        return;
    }
    traffic_set_both(TL_RED, TL_GREEN);
    g_manual_state = MAN_RED1_GREEN2;
    update_manual_lcd("R1:RED   R2:GRN");
}

void fsm_manual_run(void) {
    if (g_system_mode != MODE_MANUAL) return;

    if (g_man_lcd_dirty) {
        g_man_lcd_dirty = 0;
        render_current_manual_lcd();
    }

    /* Nut 1 (BTN 0 - D7): sang che do Tuning */
    if (isButtonPressed(0)) {
        system_switch_mode(MODE_TUNING);
        return;
    }

    /* Nut 3 (BTN 2 - D9): dung khan cap ca 2 tuyen Do (ALL_RED) */
    if (isButtonPressed(2)) {
        if (g_man_oneshot_id != NO_TASK_ID) {
            (void)SCH_Delete_Task(g_man_oneshot_id);
            g_man_oneshot_id = NO_TASK_ID;
        }
        traffic_set_both(TL_RED, TL_RED);
        g_manual_state = MAN_ALL_RED;
        update_manual_lcd("R1:RED   R2:RED");
        return;
    }

    switch (g_manual_state) {
        case MAN_INIT:
        case MAN_ALL_RED:
            if (isButtonPressed(1)) {
                traffic_set_both(TL_RED, TL_GREEN);
                g_manual_state = MAN_RED1_GREEN2;
                update_manual_lcd("R1:RED   R2:GRN");
            }
            break;

        case MAN_RED1_GREEN2:
            if (isButtonPressed(1)) {
                traffic_set_both(TL_RED, TL_AMBER);
                g_manual_state   = MAN_RED1_AMBER2;
                g_man_oneshot_id = SCH_Add_Task(man_to_green1_red2_cb, MAN_AMBER_DELAY_TICKS, 0);
                update_manual_lcd("R1:RED   R2:AMB");
            }
            break;

        case MAN_RED1_AMBER2:
            /* Dang cho one-shot 2s: bo qua BTN 1 de dam bao an toan chuyen pha */
            (void)isButtonPressed(1);
            break;

        case MAN_GREEN1_RED2:
            if (isButtonPressed(1)) {
                traffic_set_both(TL_AMBER, TL_RED);
                g_manual_state   = MAN_AMBER1_RED2;
                g_man_oneshot_id = SCH_Add_Task(man_to_red1_green2_cb, MAN_AMBER_DELAY_TICKS, 0);
                update_manual_lcd("R1:AMB   R2:RED");
            }
            break;

        case MAN_AMBER1_RED2:
            /* Dang cho one-shot 2s: bo qua BTN 1 de dam bao an toan chuyen pha */
            (void)isButtonPressed(1);
            break;

        default:
            g_manual_state = MAN_ALL_RED;
            traffic_set_both(TL_RED, TL_RED);
            update_manual_lcd("R1:RED   R2:RED");
            break;
    }
}
