/*
 * fsm_manual.c
 *
 *  Created on: Nov 2, 2026
 *      Author: GIGABYTE
 */

#include "fsm_manual.h"

static int next_man_state = MAN_GREEN1_RED2;

void fsm_manual_run(void) {
	switch (status) {
	case MAN_INIT:
		clearTimer(0);
		clearTimer(1);
		button_clear_flags();
		next_man_state = MAN_GREEN1_RED2;
		status = MAN_RED1_GREEN2;
		break;

	case MAN_RED1_GREEN2:
		traffic_set(1, RED);
		traffic_set(2, GREEN);
		if (isButtonPressed(1) || isButtonPressed(2)) {
			next_man_state = MAN_GREEN1_RED2;
			status = MAN_AMBER1_AMBER2;
		}
		if (isButtonPressed(0)) {
			status = TUNE_INIT;
		}
		if (isButtonPressed(4)) {
			status = INIT;
		}
		break;

	case MAN_AMBER1_AMBER2:
		traffic_set(1, AMBER);
		traffic_set(2, AMBER);
		if (isButtonPressed(1) || isButtonPressed(2)) {
			status = next_man_state;
		}
		if (isButtonPressed(0)) {
			status = TUNE_INIT;
		}
		if (isButtonPressed(4)) {
			status = INIT;
		}
		break;

	case MAN_GREEN1_RED2:
		traffic_set(1, GREEN);
		traffic_set(2, RED);
		if (isButtonPressed(1) || isButtonPressed(2)) {
			next_man_state = MAN_RED1_GREEN2;
			status = MAN_AMBER1_AMBER2;
		}
		if (isButtonPressed(0)) {
			status = TUNE_INIT;
		}
		if (isButtonPressed(4)) {
			status = INIT;
		}
		break;

	default:
		break;
	}
}
