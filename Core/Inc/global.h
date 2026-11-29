#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include <stdint.h>

// Các chế độ hoạt động chính
typedef enum {
    MODE_AUTOMATIC = 0,
    MODE_MANUAL,
    MODE_TUNING
} SystemMode_t;

// Trạng thái chi tiết của FSM Automatic
typedef enum {
    AUTO_INIT = 0,
    AUTO_RED1_GREEN2,
    AUTO_RED1_AMBER2,
    AUTO_GREEN1_RED2,
    AUTO_AMBER1_RED2
} AutoState_t;

// Trạng thái chi tiết của FSM Manual
typedef enum {
    MAN_INIT = 0,
    MAN_RED1_GREEN2,
    MAN_RED1_AMBER2,
    MAN_GREEN1_RED2,
    MAN_AMBER1_RED2
} ManualState_t;

// Trạng thái chi tiết của FSM Tuning
typedef enum {
    TUN_INIT = 0,
    TUN_EDIT_RED,
    TUN_EDIT_AMBER,
    TUN_EDIT_GREEN,
    TUN_FEEDBACK
} TuningState_t;

// Trạng thái toàn cục
extern SystemMode_t  g_system_mode;
extern AutoState_t   g_auto_state;
extern ManualState_t g_manual_state;
extern TuningState_t g_tuning_state;

// Thời gian cài đặt đèn (đơn vị: giây), mặc định: Đỏ = 5s, Vàng = 2s, Xanh = 3s
extern uint8_t g_time_red;
extern uint8_t g_time_amber;
extern uint8_t g_time_green;

// Bộ đếm ngược hiển thị lên LCD (giây)
extern uint8_t g_countdown_r1;
extern uint8_t g_countdown_r2;

// Dữ liệu cảm biến DHT20
extern float g_temperature;
extern float g_humidity;
extern uint8_t g_dht20_valid;

// Hàm chuyển chế độ an toàn
void system_switch_mode(SystemMode_t next_mode);

#endif /* INC_GLOBAL_H_ */
