#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include <stdint.h>

/* Cac che do hoat dong chinh */
typedef enum {
    MODE_AUTOMATIC = 0,
    MODE_MANUAL,
    MODE_TUNING
} SystemMode_t;

/* Trang thai chi tiet cua FSM Automatic */
typedef enum {
    AUTO_INIT = 0,
    AUTO_RED1_GREEN2,
    AUTO_RED1_AMBER2,
    AUTO_GREEN1_RED2,
    AUTO_AMBER1_RED2
} AutoState_t;

/* Trang thai chi tiet cua FSM Manual */
typedef enum {
    MAN_INIT = 0,
    MAN_RED1_GREEN2,
    MAN_RED1_AMBER2,
    MAN_GREEN1_RED2,
    MAN_AMBER1_RED2,
    MAN_ALL_RED
} ManualState_t;

/* Trang thai chi tiet cua FSM Tuning */
typedef enum {
    TUN_INIT = 0,
    TUN_EDIT_RED,
    TUN_EDIT_AMBER,
    TUN_EDIT_GREEN,
    TUN_FEEDBACK
} TuningState_t;

/* Trang thai toan cuc */
extern SystemMode_t  g_system_mode;
extern AutoState_t   g_auto_state;
extern ManualState_t g_manual_state;
extern TuningState_t g_tuning_state;

/* Thoi gian cai dat den (don vi: giay), mac dinh: Do = 5s, Vang = 2s, Xanh = 3s */
extern uint8_t g_time_red;
extern uint8_t g_time_amber;
extern uint8_t g_time_green;

/* Bo dem nguoc hien thi len LCD (giay) */
extern uint8_t g_countdown_r1;
extern uint8_t g_countdown_r2;

/* Du lieu cam bien DHT20 */
extern float   g_temperature;
extern float   g_humidity;
extern uint8_t g_dht20_valid;

/* Quan ly ID one-shot task va co cap nhat LCD Manual */
extern uint32_t g_man_oneshot_id;
extern uint32_t g_tun_oneshot_id;
extern uint8_t  g_man_lcd_dirty;

/* Ham chuyen che do an toan */
void system_switch_mode(SystemMode_t next_mode);

#endif /* INC_GLOBAL_H_ */
