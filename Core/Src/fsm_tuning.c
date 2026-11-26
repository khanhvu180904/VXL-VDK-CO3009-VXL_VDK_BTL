/*
 * fsm_tuning.c
 *
 *  Created on: Nov 2, 2026
 *      Author: GIGABYTE
 */

#include "fsm_tuning.h"

static void check_and_save_tuning(void) {
	if (temp_red == temp_green + temp_amber) {
		time_red = temp_red;
		time_amber = temp_amber;
		time_green = temp_green;
	}
	status = INIT;
}

void fsm_tuning_run(void) {
	switch (status) {
	case TUNE_INIT:
		clearTimer(0);
		clearTimer(1);
		button_clear_flags();
		temp_red = time_red;
		temp_amber = time_amber;
		temp_green = time_green;
		status = TUNE_RED;
		break;

	case TUNE_RED:
		traffic_set(1, RED);
		traffic_set(2, RED);
		if (isButtonPressed(1) || isButtonLongPressed(1)) {
			temp_red += 1000;
			if (temp_red > 99000) temp_red = 2000;
		}
		if (isButtonPressed(2) || isButtonLongPressed(2)) {
			temp_red -= 1000;
			if (temp_red < 2000) temp_red = 99000;
		}
		if (isButtonPressed(3)) {
			check_and_save_tuning();
		}
		if (isButtonPressed(0)) {
			status = TUNE_AMBER;
		}
		if (isButtonPressed(4)) {
			status = INIT;
		}
		break;

	case TUNE_AMBER:
		traffic_set(1, AMBER);
		traffic_set(2, AMBER);
		if (isButtonPressed(1) || isButtonLongPressed(1)) {
			temp_amber += 1000;
			if (temp_amber + temp_green > 99000) temp_amber = 1000;
			temp_red = temp_green + temp_amber;
		}
		if (isButtonPressed(2) || isButtonLongPressed(2)) {
			if (temp_amber > 1000) {
				temp_amber -= 1000;
			}
			temp_red = temp_green + temp_amber;
		}
		if (isButtonPressed(3)) {
			check_and_save_tuning();
		}
		if (isButtonPressed(0)) {
			status = TUNE_GREEN;
		}
		if (isButtonPressed(4)) {
			status = INIT;
		}
		break;

	case TUNE_GREEN:
		traffic_set(1, GREEN);
		traffic_set(2, GREEN);
		if (isButtonPressed(1) || isButtonLongPressed(1)) {
			temp_green += 1000;
			if (temp_green + temp_amber > 99000) temp_green = 1000;
			temp_red = temp_green + temp_amber;
		}
		if (isButtonPressed(2) || isButtonLongPressed(2)) {
			if (temp_green > 1000) {
				temp_green -= 1000;
			}
			temp_red = temp_green + temp_amber;
		}
		if (isButtonPressed(3)) {
			check_and_save_tuning();
		}
		if (isButtonPressed(0)) {
			status = INIT;
		}
		if (isButtonPressed(4)) {
			status = INIT;
		}
		break;

	default:
		break;
	}
}
