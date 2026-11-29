#include "traffic_light.h"
#include "main.h"

static uint8_t color_to_code(TrafficColor_t color) {
    switch (color) {
        case TL_GREEN: return TL_CODE_GREEN;
        case TL_AMBER: return TL_CODE_AMBER;
        case TL_RED:   return TL_CODE_RED;
        case TL_OFF:
        default:       return TL_CODE_OFF;
    }
}

void traffic_set(uint8_t road, TrafficColor_t color) {
    uint8_t code = color_to_code(color);
    GPIO_PinState bit_a = ((code >> 1) & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET;
    GPIO_PinState bit_b = (code & 0x01)        ? GPIO_PIN_SET : GPIO_PIN_RESET;

    if (road == 1) {
        HAL_GPIO_WritePin(TL1_A_GPIO_Port, TL1_A_Pin, bit_a);
        HAL_GPIO_WritePin(TL1_B_GPIO_Port, TL1_B_Pin, bit_b);
    } else if (road == 2) {
        HAL_GPIO_WritePin(TL2_A_GPIO_Port, TL2_A_Pin, bit_a);
        HAL_GPIO_WritePin(TL2_B_GPIO_Port, TL2_B_Pin, bit_b);
    }
}

void traffic_set_both(TrafficColor_t road1_color, TrafficColor_t road2_color) {
    // Khóa an toàn phần cứng: không bao giờ xuất đồng thời 2 tuyến đều Xanh hoặc đều Vàng
    if ((road1_color == TL_GREEN && road2_color == TL_GREEN) ||
        (road1_color == TL_AMBER && road2_color == TL_AMBER)) {
        road1_color = TL_RED;
        road2_color = TL_RED;
    }
    traffic_set(1, road1_color);
    traffic_set(2, road2_color);
}
