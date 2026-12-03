#ifndef INC_DHT20_H_
#define INC_DHT20_H_

#include <stdint.h>

#define DHT20_I2C_ADDR  0x38   /* Dia chi co dinh cua DHT20 (0x38 << 1 = 0x70) */

void dht20_init(void);
void dht20_trigger_task(void);     /* Task dinh ky 2000ms: gui lenh do va dat one-shot 100ms */
void dht20_read_result_task(void); /* One-shot task: doc 7 byte ket qua va kiem tra CRC-8 */

#endif /* INC_DHT20_H_ */
