#include "fsm_automatic.h"
#include "global.h"
#include "software_timer.h"
#include "traffic_light.h"
#include "button.h"
#include "lcd.h"
#include <stdio.h>

static void update_auto_lcd(void) {
    char line0[17], line1[17];
    snprintf(line0, sizeof(line0), "AUTO R1:%02d R2:%02d", g_countdown_r1, g_countdown_r2);
    if (g_dht20_valid) {
        int t_x10 = (int)(g_temperature * 10.0f + (g_temperature >= 0.0f ? 0.5f : -0.5f));
        int h_int = (int)(g_humidity + 0.5f);
        if (t_x10 < 0) t_x10 = 0;
        if (h_int < 0) h_int = 0;
        snprintf(line1, sizeof(line1), "T:%2d.%1dC  H:%2d%%  ",
                 t_x10 / 10, t_x10 % 10, h_int);
    } else {
        snprintf(line1, sizeof(line1), "DHT20 Reading...");
    }
    lcd_print_line(0, line0);
    lcd_print_line(1, line1);
}

void fsm_automatic_run(void) {
    if (g_system_mode != MODE_AUTOMATIC) return;

    /* Kiem tra nut MODE (BTN 0 - D7) */
    if (isButtonPressed(0)) {
        system_switch_mode(MODE_MANUAL);
        return;
    }

    /* Nut USER (BTN 4 - PC13): khoi phuc thoi gian mac dinh 5-3-2 */
    if (isButtonPressed(4)) {
        g_time_red   = 5;
        g_time_amber = 2;
        g_time_green = 3;
        g_auto_state = AUTO_INIT;
    }

    /* Cap nhat bo dem nguoc moi 1 giay tren Timer kenh 1 */
    if (g_auto_state != AUTO_INIT && isTimerExpired(1)) {
        if (g_countdown_r1 > 1) g_countdown_r1--;
        if (g_countdown_r2 > 1) g_countdown_r2--;
        setTimer(1, 1000);
        update_auto_lcd();
    }

    switch (g_auto_state) {
        case AUTO_INIT:
            traffic_set_both(TL_RED, TL_GREEN);
            g_countdown_r1 = g_time_red;
            g_countdown_r2 = g_time_green;
            setTimer(0, (uint32_t)g_time_green * 1000UL);
            setTimer(1, 1000);
            g_auto_state = AUTO_RED1_GREEN2;
            update_auto_lcd();
            break;

        case AUTO_RED1_GREEN2:
            if (isTimerExpired(0)) {
                traffic_set_both(TL_RED, TL_AMBER);
                g_countdown_r1 = g_time_amber;
                g_countdown_r2 = g_time_amber;
                setTimer(0, (uint32_t)g_time_amber * 1000UL);
                setTimer(1, 1000);
                g_auto_state = AUTO_RED1_AMBER2;
                update_auto_lcd();
            }
            break;

        case AUTO_RED1_AMBER2:
            if (isTimerExpired(0)) {
                traffic_set_both(TL_GREEN, TL_RED);
                g_countdown_r1 = g_time_green;
                g_countdown_r2 = g_time_red;
                setTimer(0, (uint32_t)g_time_green * 1000UL);
                setTimer(1, 1000);
                g_auto_state = AUTO_GREEN1_RED2;
                update_auto_lcd();
            }
            break;

        case AUTO_GREEN1_RED2:
            if (isTimerExpired(0)) {
                traffic_set_both(TL_AMBER, TL_RED);
                g_countdown_r1 = g_time_amber;
                g_countdown_r2 = g_time_amber;
                setTimer(0, (uint32_t)g_time_amber * 1000UL);
                setTimer(1, 1000);
                g_auto_state = AUTO_AMBER1_RED2;
                update_auto_lcd();
            }
            break;

        case AUTO_AMBER1_RED2:
            if (isTimerExpired(0)) {
                traffic_set_both(TL_RED, TL_GREEN);
                g_countdown_r1 = g_time_red;
                g_countdown_r2 = g_time_green;
                setTimer(0, (uint32_t)g_time_green * 1000UL);
                setTimer(1, 1000);
                g_auto_state = AUTO_RED1_GREEN2;
                update_auto_lcd();
            }
            break;

        default:
            g_auto_state = AUTO_INIT;
            break;
    }
}
