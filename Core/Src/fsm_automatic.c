/*
 * fsm_automatic.c
 *
 *  Created on: Nov 2, 2026
 *      Author: GIGABYTE
 */

#include "fsm_automatic.h"

void fsm_automatic_run(void) {
	switch (status) {
	case INIT:
		button_clear_flags();
		traffic_init();
		status = AUTO_RED1_GREEN2;
		countdown1 = time_red / 1000;
		countdown2 = time_green / 1000;
		setTimer(0, time_green);
		setTimer(1, 1000);
		break;

	case AUTO_RED1_GREEN2:
		traffic_set(1, RED);
		traffic_set(2, GREEN);
		if (timer_flag[1] == 1) {
			if (countdown1 > 1) countdown1--;
			if (countdown2 > 1) countdown2--;
			setTimer(1, 1000);
		}
		if (timer_flag[0] == 1) {
			status = AUTO_RED1_AMBER2;
			countdown1 = time_amber / 1000;
			countdown2 = time_amber / 1000;
			setTimer(0, time_amber);
			setTimer(1, 1000);
		}
		if (isButtonPressed(0)) {
			status = MAN_INIT;
		}
		if (isButtonPressed(4)) {
			time_red = 5000;
			time_amber = 2000;
			time_green = 3000;
			status = INIT;
		}
		break;

	case AUTO_RED1_AMBER2:
		traffic_set(1, RED);
		traffic_set(2, AMBER);
		if (timer_flag[1] == 1) {
			if (countdown1 > 1) countdown1--;
			if (countdown2 > 1) countdown2--;
			setTimer(1, 1000);
		}
		if (timer_flag[0] == 1) {
			status = AUTO_GREEN1_RED2;
			countdown1 = time_green / 1000;
			countdown2 = time_red / 1000;
			setTimer(0, time_green);
			setTimer(1, 1000);
		}
		if (isButtonPressed(0)) {
			status = MAN_INIT;
		}
		if (isButtonPressed(4)) {
			time_red = 5000;
			time_amber = 2000;
			time_green = 3000;
			status = INIT;
		}
		break;

	case AUTO_GREEN1_RED2:
		traffic_set(1, GREEN);
		traffic_set(2, RED);
		if (timer_flag[1] == 1) {
			if (countdown1 > 1) countdown1--;
			if (countdown2 > 1) countdown2--;
			setTimer(1, 1000);
		}
		if (timer_flag[0] == 1) {
			status = AUTO_AMBER1_RED2;
			countdown1 = time_amber / 1000;
			countdown2 = time_amber / 1000;
			setTimer(0, time_amber);
			setTimer(1, 1000);
		}
		if (isButtonPressed(0)) {
			status = MAN_INIT;
		}
		if (isButtonPressed(4)) {
			time_red = 5000;
			time_amber = 2000;
			time_green = 3000;
			status = INIT;
		}
		break;

	case AUTO_AMBER1_RED2:
		traffic_set(1, AMBER);
		traffic_set(2, RED);
		if (timer_flag[1] == 1) {
			if (countdown1 > 1) countdown1--;
			if (countdown2 > 1) countdown2--;
			setTimer(1, 1000);
		}
		if (timer_flag[0] == 1) {
			status = AUTO_RED1_GREEN2;
			countdown1 = time_red / 1000;
			countdown2 = time_green / 1000;
			setTimer(0, time_green);
			setTimer(1, 1000);
		}
		if (isButtonPressed(0)) {
			status = MAN_INIT;
		}
		if (isButtonPressed(4)) {
			time_red = 5000;
			time_amber = 2000;
			time_green = 3000;
			status = INIT;
		}
		break;

	default:
		break;
	}
}
