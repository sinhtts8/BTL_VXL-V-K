#ifndef INC_TRAFFIC_LIGHT_H_
#define INC_TRAFFIC_LIGHT_H_

#include <stdint.h>

typedef enum {
    TL_OFF = 0,
    TL_RED,
    TL_AMBER,
    TL_GREEN
} TrafficColor_t;

// Bảng tổ hợp 2 bit (bit 1 = chân A, bit 0 = chân B) - Chỉnh lại theo kết quả test mục 3.2
#define TL_CODE_OFF     0b00   // A=0, B=0
#define TL_CODE_GREEN   0b10   // A=1, B=0
#define TL_CODE_AMBER   0b01   // A=0, B=1
#define TL_CODE_RED     0b11   // A=1, B=1

void traffic_set(uint8_t road, TrafficColor_t color);
void traffic_set_both(TrafficColor_t road1_color, TrafficColor_t road2_color);

#endif /* INC_TRAFFIC_LIGHT_H_ */
