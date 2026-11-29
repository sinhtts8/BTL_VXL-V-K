#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#include <stdint.h>

#define MAX_TIMERS      4
#define TIMER_TICK_MS   10   // Khớp với chu kỳ ngắt TIM2 = 10ms

// Kênh 0: Chuyển pha đèn FSM; Kênh 1: Đếm ngược mỗi 1 giây; Kênh 2: Thông báo LCD
void setTimer(uint8_t index, uint32_t duration_ms);
uint8_t isTimerExpired(uint8_t index);
void timer_clear_all(void);
void timer_run_task(void);   // Task chạy định kỳ 10ms trong Scheduler

#endif /* INC_SOFTWARE_TIMER_H_ */
