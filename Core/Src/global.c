#include "global.h"
#include "software_timer.h"
#include "button.h"
#include "scheduler.h"
#include "traffic_light.h"

SystemMode_t  g_system_mode  = MODE_AUTOMATIC;
AutoState_t   g_auto_state   = AUTO_INIT;
ManualState_t g_manual_state = MAN_INIT;
TuningState_t g_tuning_state = TUN_INIT;

uint8_t g_time_red   = 5;
uint8_t g_time_amber = 2;
uint8_t g_time_green = 3;

uint8_t g_countdown_r1 = 5;
uint8_t g_countdown_r2 = 3;

float   g_temperature = 0.0f;
float   g_humidity    = 0.0f;
uint8_t g_dht20_valid = 0;

uint32_t g_man_oneshot_id = NO_TASK_ID;
uint32_t g_tun_oneshot_id = NO_TASK_ID;
uint8_t  g_man_lcd_dirty  = 0;

void system_switch_mode(SystemMode_t next_mode) {
    /* Huy cac one-shot task dang cho (neu co) de tranh chay nham sau khi doi mode */
    if (g_man_oneshot_id != NO_TASK_ID) {
        (void)SCH_Delete_Task(g_man_oneshot_id);
        g_man_oneshot_id = NO_TASK_ID;
    }
    if (g_tun_oneshot_id != NO_TASK_ID) {
        (void)SCH_Delete_Task(g_tun_oneshot_id);
        g_tun_oneshot_id = NO_TASK_ID;
    }

    /* Xoa toan bo software timer va co nut nhan cu */
    timer_clear_all();
    button_clear_all();

    SystemMode_t prev_mode = g_system_mode;
    g_system_mode = next_mode;

    switch (next_mode) {
        case MODE_AUTOMATIC:
            g_auto_state = AUTO_INIT;
            break;

        case MODE_MANUAL:
            /* Chuyen tiep an toan tu Automatic -> Manual:
             * Dang o pha Xanh thi giu nguyen pha; dang o pha Vang/INIT thi dua ve ALL_RED */
            if (prev_mode == MODE_AUTOMATIC) {
                if (g_auto_state == AUTO_RED1_GREEN2) {
                    g_manual_state = MAN_RED1_GREEN2;
                    traffic_set_both(TL_RED, TL_GREEN);
                } else if (g_auto_state == AUTO_GREEN1_RED2) {
                    g_manual_state = MAN_GREEN1_RED2;
                    traffic_set_both(TL_GREEN, TL_RED);
                } else {
                    g_manual_state = MAN_ALL_RED;
                    traffic_set_both(TL_RED, TL_RED);
                }
            } else {
                g_manual_state = MAN_ALL_RED;
                traffic_set_both(TL_RED, TL_RED);
            }
            g_man_lcd_dirty = 1;
            break;

        case MODE_TUNING:
            g_tuning_state = TUN_INIT;
            break;

        default:
            g_system_mode = MODE_AUTOMATIC;
            g_auto_state  = AUTO_INIT;
            break;
    }
}
