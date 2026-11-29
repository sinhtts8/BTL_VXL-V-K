#include "global.h"
#include "software_timer.h"

SystemMode_t  g_system_mode  = MODE_AUTOMATIC;
AutoState_t   g_auto_state   = AUTO_INIT;
ManualState_t g_manual_state = MAN_INIT;
TuningState_t g_tuning_state = TUN_INIT;

uint8_t g_time_red   = 5;
uint8_t g_time_amber = 2;
uint8_t g_time_green = 3;

uint8_t g_countdown_r1 = 5;
uint8_t g_countdown_r2 = 3;

float g_temperature  = 0.0f;
float g_humidity     = 0.0f;
uint8_t g_dht20_valid = 0;

void system_switch_mode(SystemMode_t next_mode) {
    // Xóa toàn bộ cờ software timer cũ để tránh kích hoạt nhầm sang mode mới
    timer_clear_all();
    g_system_mode = next_mode;

    switch (next_mode) {
        case MODE_AUTOMATIC:
            g_auto_state = AUTO_INIT;
            break;
        case MODE_MANUAL:
            g_manual_state = MAN_INIT;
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
