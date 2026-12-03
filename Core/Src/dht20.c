#include "dht20.h"
#include "global.h"
#include "scheduler.h"
#include "main.h"

extern I2C_HandleTypeDef hi2c1;

static uint8_t dht20_calc_crc8(const uint8_t *data, uint8_t len) {
    uint8_t crc = 0xFF;
    for (uint8_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (uint8_t b = 0; b < 8; b++) {
            crc = (crc & 0x80) ? (uint8_t)((crc << 1) ^ 0x31) : (uint8_t)(crc << 1);
        }
    }
    return crc;
}

static void dht20_reset_reg(uint8_t reg) {
    uint8_t cmd[3] = {reg, 0x00, 0x00};
    uint8_t data[3] = {0};
    HAL_I2C_Master_Transmit(&hi2c1, (DHT20_I2C_ADDR << 1), cmd, 3, 20);
    HAL_Delay(5);
    HAL_I2C_Master_Receive(&hi2c1, (DHT20_I2C_ADDR << 1), data, 3, 20);
    HAL_Delay(10);
    uint8_t write_back[3] = {(uint8_t)(0xB0 | reg), data[1], data[2]};
    HAL_I2C_Master_Transmit(&hi2c1, (DHT20_I2C_ADDR << 1), write_back, 3, 20);
}

void dht20_init(void) {
    HAL_Delay(100);
    uint8_t status = 0;
    uint8_t cmd = 0x71;
    if (HAL_I2C_Master_Transmit(&hi2c1, (DHT20_I2C_ADDR << 1), &cmd, 1, 20) == HAL_OK &&
        HAL_I2C_Master_Receive(&hi2c1, (DHT20_I2C_ADDR << 1), &status, 1, 20) == HAL_OK) {
        if ((status & 0x18) != 0x18) {
            dht20_reset_reg(0x1B);
            dht20_reset_reg(0x1C);
            dht20_reset_reg(0x1E);
        }
    }
    g_dht20_valid = 0;
}

/* Pha 1: Gui lenh kich hoat do va dat one-shot task doc sau 100ms (10 ticks) */
void dht20_trigger_task(void) {
    uint8_t trigger_cmd[3] = {0xAC, 0x33, 0x00};
    if (HAL_I2C_Master_Transmit(&hi2c1, (DHT20_I2C_ADDR << 1), trigger_cmd, 3, 10) == HAL_OK) {
        (void)SCH_Add_Task(dht20_read_result_task, 10, 0); /* One-shot (Period = 0) */
    }
}

/* Pha 2 (One-shot): Doc 7 byte ket qua, kiem tra bit ban va CRC-8 */
void dht20_read_result_task(void) {
    uint8_t rx[7] = {0};
    if (HAL_I2C_Master_Receive(&hi2c1, (DHT20_I2C_ADDR << 1), rx, 7, 10) == HAL_OK) {
        if (((rx[0] & 0x80) == 0) && (dht20_calc_crc8(rx, 6) == rx[6])) {
            uint32_t raw_hum  = ((uint32_t)rx[1] << 12) | ((uint32_t)rx[2] << 4) | (rx[3] >> 4);
            uint32_t raw_temp = (((uint32_t)(rx[3] & 0x0F)) << 16) | ((uint32_t)rx[4] << 8) | rx[5];

            g_humidity    = (raw_hum * 100.0f) / 1048576.0f;
            g_temperature = ((raw_temp * 200.0f) / 1048576.0f) - 50.0f;
            g_dht20_valid = 1;
        }
    }
}
