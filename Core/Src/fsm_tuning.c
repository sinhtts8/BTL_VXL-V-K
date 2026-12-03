#include "fsm_tuning.h"
#include "global.h"
#include "software_timer.h"
#include "traffic_light.h"
#include "button.h"
#include "scheduler.h"
#include "lcd.h"
#include <stdio.h>

#define TUN_COMBO_HOLD_CYCLES   40U     /* 40 * 20ms = 800ms an giu dong thoi + va - */
#define TUN_UNDO_WINDOW_CYCLES  15U     /* 15 * 20ms = 300ms hoan tac neu 1 ngon cham truoc */

static uint8_t edit_red   = 5;
static uint8_t edit_amber = 2;
static uint8_t edit_green = 3;
static uint8_t blink_on   = 1;

static uint8_t combo_hold_cnt    = 0;
static uint8_t combo_triggered   = 0;
static int8_t  last_single_delta = 0;
static uint8_t last_single_age   = 255;

static void reset_combo_tracker(void) {
    combo_hold_cnt    = 0;
    combo_triggered   = 0;
    last_single_delta = 0;
    last_single_age   = 255;
}

static const char *current_cursor_label(void) {
    if (g_tuning_state == TUN_EDIT_AMBER) return "AMBER";
    if (g_tuning_state == TUN_EDIT_GREEN) return "GREEN";
    return "RED  ";
}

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

static uint8_t decrement_value(uint8_t val) {
    if (val <= 1) return 99;
    return (uint8_t)(val - 1);
}

static void tuning_apply_delta(int8_t delta) {
    uint8_t *target = &edit_red;
    if (g_tuning_state == TUN_EDIT_AMBER) {
        target = &edit_amber;
    } else if (g_tuning_state == TUN_EDIT_GREEN) {
        target = &edit_green;
    }

    if (delta > 0) {
        *target = increment_value(*target);
    } else if (delta < 0) {
        *target = decrement_value(*target);
    }
    update_tuning_lcd(current_cursor_label());
}

static uint8_t tuning_is_valid(void) {
    return (edit_green >= 1) && (edit_amber >= 1) && (edit_red == (uint8_t)(edit_green + edit_amber));
}

/* One-shot callback sau khi hien thi thong bao SAVED hoac ERROR */
static void tune_feedback_done_cb(void) {
    g_tun_oneshot_id = NO_TASK_ID;
    if (g_system_mode != MODE_TUNING || g_tuning_state != TUN_FEEDBACK) {
        return;
    }

    if (tuning_is_valid()) {
        system_switch_mode(MODE_AUTOMATIC);
    } else {
        blink_on = 1;
        traffic_set_both(TL_AMBER, TL_AMBER);
        setTimer(0, 500);
        reset_combo_tracker();
        button_clear_all();
        g_tuning_state = TUN_EDIT_RED;
        update_tuning_lcd("RED  ");
    }
}

static void handle_save_request(void) {
    traffic_set_both(TL_RED, TL_RED);
    g_tuning_state = TUN_FEEDBACK;

    if (tuning_is_valid()) {
        g_time_red   = edit_red;
        g_time_amber = edit_amber;
        g_time_green = edit_green;
        lcd_print_line(0, "TUNING SAVED!");
        lcd_print_line(1, "SWITCHING AUTO..");
        g_tun_oneshot_id = SCH_Add_Task(tune_feedback_done_cb, 120, 0); /* One-shot 1.2s */
    } else {
        lcd_print_line(0, "ERR: R != G + A");
        lcd_print_line(1, "FIX & HOLD + -  ");
        g_tun_oneshot_id = SCH_Add_Task(tune_feedback_done_cb, 150, 0); /* One-shot 1.5s */
    }
}

static void handle_tuning_edit_buttons(void) {
    if (last_single_age < 255) {
        last_single_age++;
    }

    /* Uu tien kiem tra giu dong thoi ca 2 nut Tang (BTN 2) va Giam (BTN 3) de Luu */
    if (isButtonHeld(2) && isButtonHeld(3)) {
        if (combo_hold_cnt == 0) {
            /* Neu 1 ngon cham som hon <= 300ms lam lech +-1 gia tri, hoan tac lai */
            if (last_single_delta != 0 && last_single_age <= TUN_UNDO_WINDOW_CYCLES) {
                tuning_apply_delta((int8_t)(-last_single_delta));
                last_single_delta = 0;
            }
        }
        /* Tieu thu co don trong luc giu to hop de khong lam nhay so */
        (void)isButtonPressed(2);
        (void)isButtonPressed(3);
        (void)isButtonLongPressed(2);
        (void)isButtonLongPressed(3);

        if (combo_hold_cnt < TUN_COMBO_HOLD_CYCLES) {
            combo_hold_cnt++;
        }
        if (combo_hold_cnt >= TUN_COMBO_HOLD_CYCLES && !combo_triggered) {
            combo_triggered = 1;
            button_clear_all();
            handle_save_request();
        }
        return;
    }

    combo_hold_cnt  = 0;
    combo_triggered = 0;

    /* Nut USER (PC13 - BTN 4) van hoat dong lam nut Luu du phong */
    if (isButtonPressed(4)) {
        handle_save_request();
        return;
    }

    /* Nut 2 (BTN 1 - D8): doi loai den dang chinh RED -> AMBER -> GREEN */
    if (isButtonPressed(1)) {
        last_single_delta = 0;
        if (g_tuning_state == TUN_EDIT_RED) {
            g_tuning_state = TUN_EDIT_AMBER;
        } else if (g_tuning_state == TUN_EDIT_AMBER) {
            g_tuning_state = TUN_EDIT_GREEN;
        } else {
            g_tuning_state = TUN_EDIT_RED;
        }
        update_tuning_lcd(current_cursor_label());
        return;
    }

    /* Nut 3 (BTN 2 - D9): Tang +1 */
    if (isButtonPressed(2)) {
        tuning_apply_delta(1);
        last_single_delta = 1;
        last_single_age   = 0;
    } else if (isButtonLongPressed(2)) {
        tuning_apply_delta(1);
        last_single_delta = 0;
    }

    /* Nut 4 (BTN 3 - D10): Giam -1 */
    if (isButtonPressed(3)) {
        tuning_apply_delta(-1);
        last_single_delta = -1;
        last_single_age   = 0;
    } else if (isButtonLongPressed(3)) {
        tuning_apply_delta(-1);
        last_single_delta = 0;
    }
}

void fsm_tuning_run(void) {
    if (g_system_mode != MODE_TUNING) return;

    /* Nhap nhay Vang bao tri ca 2 tuyen moi 500ms trong luc chinh (khong bao gio bat 2 Xanh) */
    if (g_tuning_state != TUN_INIT && g_tuning_state != TUN_FEEDBACK && isTimerExpired(0)) {
        blink_on = !blink_on;
        setTimer(0, 500);
        if (blink_on) {
            traffic_set_both(TL_AMBER, TL_AMBER);
        } else {
            traffic_set_both(TL_OFF, TL_OFF);
        }
    }

    /* Nut 1 (BTN 0 - D7): Huy chinh sua va ve AUTOMATIC voi bo thoi gian hop le cu */
    if (g_tuning_state != TUN_INIT && isButtonPressed(0)) {
        system_switch_mode(MODE_AUTOMATIC);
        return;
    }

    switch (g_tuning_state) {
        case TUN_INIT:
            edit_red   = g_time_red;
            edit_amber = g_time_amber;
            edit_green = g_time_green;
            blink_on   = 1;
            traffic_set_both(TL_AMBER, TL_AMBER);
            setTimer(0, 500);
            reset_combo_tracker();
            button_clear_all();
            g_tuning_state = TUN_EDIT_RED;
            update_tuning_lcd("RED  ");
            break;

        case TUN_EDIT_RED:
        case TUN_EDIT_AMBER:
        case TUN_EDIT_GREEN:
            handle_tuning_edit_buttons();
            break;

        case TUN_FEEDBACK:
            /* Cho one-shot task tune_feedback_done_cb ket thuc */
            break;

        default:
            g_tuning_state = TUN_INIT;
            break;
    }
}
