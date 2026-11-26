/*
 * button.c
 *
 *  Created on: Nov 2, 2026
 *      Author: GIGABYTE
 */

#include "button.h"

static GPIO_TypeDef* button_port[NUM_BUTTONS] = {
	BTN_1_GPIO_Port,
	BTN_2_GPIO_Port,
	BTN_3_GPIO_Port,
	BTN_4_GPIO_Port,
	BTN_USER_GPIO_Port
};

static uint16_t button_pin[NUM_BUTTONS] = {
	BTN_1_Pin,
	BTN_2_Pin,
	BTN_3_Pin,
	BTN_4_Pin,
	BTN_USER_Pin
};

static int KeyReg0[NUM_BUTTONS] = {NORMAL_STATE, NORMAL_STATE, NORMAL_STATE, NORMAL_STATE, NORMAL_STATE};
static int KeyReg1[NUM_BUTTONS] = {NORMAL_STATE, NORMAL_STATE, NORMAL_STATE, NORMAL_STATE, NORMAL_STATE};
static int KeyReg2[NUM_BUTTONS] = {NORMAL_STATE, NORMAL_STATE, NORMAL_STATE, NORMAL_STATE, NORMAL_STATE};
static int KeyReg3[NUM_BUTTONS] = {NORMAL_STATE, NORMAL_STATE, NORMAL_STATE, NORMAL_STATE, NORMAL_STATE};

static int TimeOutForKeyPress[NUM_BUTTONS] = {100, 100, 100, 100, 100};
static int button_flag[NUM_BUTTONS] = {0};
static int button_long_flag[NUM_BUTTONS] = {0};

static void subKeyProcess(int index) {
	button_flag[index] = 1;
}

void button_clear_flags(void) {
	for (int i = 0; i < NUM_BUTTONS; i++) {
		button_flag[i] = 0;
		button_long_flag[i] = 0;
	}
}

int isButtonPressed(int index) {
	if (index < 0 || index >= NUM_BUTTONS) return 0;
	if (button_flag[index] == 1) {
		button_flag[index] = 0;
		return 1;
	}
	return 0;
}

int isButtonLongPressed(int index) {
	if (index < 0 || index >= NUM_BUTTONS) return 0;
	if (button_long_flag[index] == 1) {
		button_long_flag[index] = 0;
		return 1;
	}
	return 0;
}

void button_read(void) {
	for (int i = 0; i < NUM_BUTTONS; i++) {
		KeyReg2[i] = KeyReg1[i];
		KeyReg1[i] = KeyReg0[i];
		KeyReg0[i] = HAL_GPIO_ReadPin(button_port[i], button_pin[i]);

		if ((KeyReg1[i] == KeyReg0[i]) && (KeyReg1[i] == KeyReg2[i])) {
			if (KeyReg2[i] != KeyReg3[i]) {
				KeyReg3[i] = KeyReg2[i];
				if (KeyReg3[i] == PRESSED_STATE) {
					TimeOutForKeyPress[i] = 100;
					subKeyProcess(i);
				}
			} else {
				TimeOutForKeyPress[i]--;
				if (TimeOutForKeyPress[i] == 0) {
					TimeOutForKeyPress[i] = 50;
					if (KeyReg3[i] == PRESSED_STATE) {
						button_long_flag[i] = 1;
					}
				}
			}
		}
	}
}
