#ifndef INC_DHT20_H_
#define INC_DHT20_H_

#include <stdint.h>

#define DHT20_I2C_ADDR  0x38   // Địa chỉ cố định của DHT20 (0x38 << 1 = 0x70)

void dht20_init(void);
void dht20_read_task(void);    // Task chạy định kỳ 500ms (50 ticks) trong Scheduler

#endif /* INC_DHT20_H_ */
