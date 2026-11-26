/*
 * traffic_light.h
 *
 *  Created on: Nov 2, 2026
 *      Author: GIGABYTE
 */

#ifndef INC_TRAFFIC_LIGHT_H_
#define INC_TRAFFIC_LIGHT_H_

#include "main.h"

#define OFF		0
#define GREEN	1
#define AMBER	2
#define RED		3

void traffic_init(void);
void traffic_set(int road, int state);

#endif /* INC_TRAFFIC_LIGHT_H_ */
