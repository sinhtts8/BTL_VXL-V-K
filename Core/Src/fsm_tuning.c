#include "fsm_tuning.h"
#include "global.h"
#include "software_timer.h"
#include "traffic_light.h"
#include "button.h"
#include "lcd.h"
#include <stdio.h>

static uint8_t edit_red   = 5;
static uint8_t edit_amber = 2;
static uint8_t edit_green = 3;
static uint8_t blink_on   = 1;

static void update_tuning_lcd(const char *cursor_label) {
    char line0[17], line1[17];
    snprintf(line0, sizeof(line0), "TUNE [%s]", cursor_label);
    snprintf(line1, sizeof(line1), "R:%02d A:%02d G:%02d", edit_red, edit_amber, edit_green);
    lcd_print_line(0, line0);
    lcd_print_line(1, line1);
}

static uint8_t increment_value(uint8_t val) {
    val++;
    if (val > 99) val = 1;
    return val;
}

static void handle_save_request(void) {
    // Kiểm tra ràng buộc toàn vẹn chu kỳ: T_RED == T_GREEN + T_AMBER
    if ((edit_green >= 1) && (edit_amber >= 1) && (edit_red == (edit_green + edit_amber))) {
        g_time_red   = edit_red;
        g_time_amber = edit_amber;
        g_time_green = edit_green;
        lcd_print_line(0, "TUNING SAVED!");
        lcd_print_line(1, "SWITCHING AUTO..");
        setTimer(2, 1200);
        g_tuning_state = TUN_FEEDBACK;
    } else {
        // Báo lỗi rõ ràng khi người dùng nhập tổng không khớp
        lcd_print_line(0, "ERR: R != G + A");
        lcd_print_line(1, "FIX & PRESS SET");
        setTimer(2, 1500);
        g_tuning_state = TUN_FEEDBACK;
    }
}

void fsm_tuning_run(void) {
    if (g_system_mode != MODE_TUNING) return;

    // Nhấp nháy đèn đang chỉnh mỗi 500ms để trực quan trên mạch
    if (g_tuning_state != TUN_INIT && g_tuning_state != TUN_FEEDBACK && isTimerExpired(0)) {
        blink_on = !blink_on;
        setTimer(0, 500);
        if (!blink_on) {
            traffic_set_both(TL_OFF, TL_OFF);
        } else if (g_tuning_state == TUN_EDIT_RED) {
            traffic_set_both(TL_RED, TL_RED);
        } else if (g_tuning_state == TUN_EDIT_AMBER) {
            traffic_set_both(TL_AMBER, TL_AMBER);
        } else if (g_tuning_state == TUN_EDIT_GREEN) {
            traffic_set_both(TL_GREEN, TL_GREEN);
        }
    }

    switch (g_tuning_state) {
        case TUN_INIT:
            edit_red   = g_time_red;
            edit_amber = g_time_amber;
            edit_green = g_time_green;
            blink_on   = 1;
            traffic_set_both(TL_RED, TL_RED);
            setTimer(0, 500);
            g_tuning_state = TUN_EDIT_RED;
            update_tuning_lcd("RED  ");
            break;

        case TUN_EDIT_RED:
            if (isButtonPressed(0)) { system_switch_mode(MODE_AUTOMATIC); return; }
            if (isButtonPressed(1)) {
                g_tuning_state = TUN_EDIT_AMBER;
                traffic_set_both(TL_AMBER, TL_AMBER);
                update_tuning_lcd("AMBER");
            }
            if (isButtonPressed(2) || isButtonLongPressed(2)) {
                edit_red = increment_value(edit_red);
                update_tuning_lcd("RED  ");
            }
            if (isButtonPressed(3)) { handle_save_request(); }
            break;

        case TUN_EDIT_AMBER:
            if (isButtonPressed(0)) { system_switch_mode(MODE_AUTOMATIC); return; }
            if (isButtonPressed(1)) {
                g_tuning_state = TUN_EDIT_GREEN;
                traffic_set_both(TL_GREEN, TL_GREEN);
                update_tuning_lcd("GREEN");
            }
            if (isButtonPressed(2) || isButtonLongPressed(2)) {
                edit_amber = increment_value(edit_amber);
                update_tuning_lcd("AMBER");
            }
            if (isButtonPressed(3)) { handle_save_request(); }
            break;

        case TUN_EDIT_GREEN:
            if (isButtonPressed(0)) { system_switch_mode(MODE_AUTOMATIC); return; }
            if (isButtonPressed(1)) {
                g_tuning_state = TUN_EDIT_RED;
                traffic_set_both(TL_RED, TL_RED);
                update_tuning_lcd("RED  ");
            }
            if (isButtonPressed(2) || isButtonLongPressed(2)) {
                edit_green = increment_value(edit_green);
                update_tuning_lcd("GREEN");
            }
            if (isButtonPressed(3)) { handle_save_request(); }
            break;

        case TUN_FEEDBACK:
            if (isTimerExpired(2)) {
                if ((edit_green >= 1) && (edit_amber >= 1) && (edit_red == (edit_green + edit_amber))) {
                    system_switch_mode(MODE_AUTOMATIC);
                } else {
                    g_tuning_state = TUN_EDIT_RED;
                    update_tuning_lcd("RED  ");
                }
            }
            break;

        default:
            g_tuning_state = TUN_INIT;
            break;
    }
}
