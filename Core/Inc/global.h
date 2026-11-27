/*
 * global.h
 *
 *  Created on: Nov 2, 2026
 *      Author: GIGABYTE
 */

#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include "software_timer.h"
#include "button.h"
#include "traffic_light.h"
#include "dht20.h"
#include "lcd.h"

#define INIT				0
#define AUTO_RED1_GREEN2	1
#define AUTO_RED1_AMBER2	2
#define AUTO_GREEN1_RED2	3
#define AUTO_AMBER1_RED2	4

#define MAN_INIT			10
#define MAN_RED1_GREEN2		11
#define MAN_RED1_AMBER2		12
#define MAN_AMBER1_RED2		13
#define MAN_GREEN1_RED2		14

#define TUNE_INIT			20
#define TUNE_RED			21
#define TUNE_AMBER			22
#define TUNE_GREEN			23

extern int status;

extern int time_red;
extern int time_amber;
extern int time_green;

extern int temp_red;
extern int temp_amber;
extern int temp_green;

extern int countdown1;
extern int countdown2;

#endif /* INC_GLOBAL_H_ */
