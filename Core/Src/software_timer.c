/*
 * software_timer.c
 *
 *  Created on: Nov 2, 2026
 *      Author: GIGABYTE
 */

#include "software_timer.h"

int timer_flag[MAX_TIMER] = {0};
int timer_counter[MAX_TIMER] = {0};

void setTimer(int index, int duration) {
	if (index < 0 || index >= MAX_TIMER) return;
	timer_counter[index] = duration / TICK;
	timer_flag[index] = 0;
}

void clearTimer(int index) {
	if (index < 0 || index >= MAX_TIMER) return;
	timer_counter[index] = 0;
	timer_flag[index] = 0;
}

void timerRun(void) {
	for (int i = 0; i < MAX_TIMER; i++) {
		if (timer_counter[i] > 0) {
			timer_counter[i]--;
			if (timer_counter[i] <= 0) {
				timer_flag[i] = 1;
			}
		}
	}
}
