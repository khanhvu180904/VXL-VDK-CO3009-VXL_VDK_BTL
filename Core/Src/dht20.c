/*
 * dht20.c
 *
 *  Created on: Nov 2, 2026
 *      Author: GIGABYTE
 */

#include "dht20.h"

static int temperature = 0;
static int humidity = 0;
static uint8_t step = 0;

void dht20_init(void) {
	step = 0;
}

void dht20_read(void) {
	if (step == 0) {
		uint8_t cmd[3] = {0xAC, 0x33, 0x00};
		if (HAL_I2C_Master_Transmit(&hi2c1, DHT20_ADDR, cmd, 3, 10) == HAL_OK) {
			step = 1;
		}
	} else {
		uint8_t data[6] = {0};
		if (HAL_I2C_Master_Receive(&hi2c1, DHT20_ADDR, data, 6, 10) == HAL_OK) {
			if ((data[0] & 0x80) == 0) {
				uint32_t raw_h = ((uint32_t)data[1] << 12) | ((uint32_t)data[2] << 4) | (data[3] >> 4);
				uint32_t raw_t = (((uint32_t)(data[3] & 0x0F)) << 16) | ((uint32_t)data[4] << 8) | data[5];

				humidity = (int)((raw_h * 100) / 1048576);
				temperature = (int)((raw_t * 200) / 1048576) - 50;
			}
		}
		step = 0;
	}
}

int dht20_get_temp(void) {
	return temperature;
}

int dht20_get_humi(void) {
	return humidity;
}
