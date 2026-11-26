/*
 * dht20.h
 *
 *  Created on: Nov 2, 2026
 *      Author: GIGABYTE
 */

#ifndef INC_DHT20_H_
#define INC_DHT20_H_

#include "main.h"

#define DHT20_ADDR	(0x38 << 1)

void dht20_init(void);
void dht20_read(void);
int dht20_get_temp(void);
int dht20_get_humi(void);

#endif /* INC_DHT20_H_ */
