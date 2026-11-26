/*
 * software_timer.h
 *
 *  Created on: Nov 2, 2026
 *      Author: GIGABYTE
 */

#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#define MAX_TIMER	10
#define TICK		10

extern int timer_flag[MAX_TIMER];
extern int timer_counter[MAX_TIMER];

void setTimer(int index, int duration);
void clearTimer(int index);
void timerRun(void);

#endif /* INC_SOFTWARE_TIMER_H_ */
