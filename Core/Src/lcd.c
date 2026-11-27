/*
 * lcd.c
 *
 *  Created on: Nov 2, 2026
 *      Author: GIGABYTE
 */

#include "lcd.h"
#include "global.h"
#include <stdio.h>

static uint16_t lcd_addr = LCD_ADDR;

static void lcd_send_cmd(uint8_t cmd) {
	uint8_t upper = cmd & 0xF0;
	uint8_t lower = (cmd << 4) & 0xF0;
	uint8_t buf[4];

	buf[0] = upper | 0x0C;
	buf[1] = upper | 0x08;
	buf[2] = lower | 0x0C;
	buf[3] = lower | 0x08;

	HAL_I2C_Master_Transmit(&hi2c1, lcd_addr, buf, 4, 10);
}

static void lcd_send_data(uint8_t data) {
	uint8_t upper = data & 0xF0;
	uint8_t lower = (data << 4) & 0xF0;
	uint8_t buf[4];

	buf[0] = upper | 0x0D;
	buf[1] = upper | 0x09;
	buf[2] = lower | 0x0D;
	buf[3] = lower | 0x09;

	HAL_I2C_Master_Transmit(&hi2c1, lcd_addr, buf, 4, 10);
}

void lcd_init(void) {
	HAL_Delay(50);
	 lcd_addr = (0x21 << 1);

	lcd_send_cmd(0x33);
	HAL_Delay(5);
	lcd_send_cmd(0x32);
	HAL_Delay(5);
	lcd_send_cmd(0x28);
	HAL_Delay(1);
	lcd_send_cmd(0x0C);
	HAL_Delay(1);
	lcd_send_cmd(0x06);
	HAL_Delay(1);
	lcd_send_cmd(0x01);
	HAL_Delay(2);
}

void lcd_clear(void) {
	lcd_send_cmd(0x01);
}

void lcd_goto_xy(int row, int col) {
	uint8_t addr = (row == 0) ? (0x80 + col) : (0xC0 + col);
	lcd_send_cmd(addr);
}

void lcd_send_string(char *str) {
	while (*str) {
		lcd_send_data((uint8_t)(*str++));
	}
}

void lcd_send_number(int num) {
	char buf[12];
	sprintf(buf, "%2d", num);
	lcd_send_string(buf);
}

void lcd_update(void) {
	char line0[20];
	char line1[20];

	sprintf(line1, "T:%02dC   H:%02d%%   ", dht20_get_temp(), dht20_get_humi());

	switch (status) {
	case INIT:
	case AUTO_RED1_GREEN2: sprintf(line0, "AUTO R1:%02d G2:%02d", countdown1, countdown2); break;
	case AUTO_RED1_AMBER2: sprintf(line0, "AUTO R1:%02d Y2:%02d", countdown1, countdown2); break;
	case AUTO_GREEN1_RED2: sprintf(line0, "AUTO G1:%02d R2:%02d", countdown1, countdown2); break;
	case AUTO_AMBER1_RED2: sprintf(line0, "AUTO Y1:%02d R2:%02d", countdown1, countdown2); break;

	case MAN_INIT:
	case MAN_RED1_GREEN2:   sprintf(line0, "MAN: RED1 - GRN2"); break;
	case MAN_RED1_AMBER2: sprintf(line0, "MAN: RED1 - AMB2"); break;
	case MAN_AMBER1_RED2: sprintf(line0, "MAN: AMB1 - RED2"); break;
	case MAN_GREEN1_RED2:   sprintf(line0, "MAN: GRN1 - RED2"); break;

	case TUNE_INIT:
	case TUNE_RED:
		sprintf(line0, "TUNE: RED       ");
		sprintf(line1, "TIME: %02d s      ", temp_red / 1000);
		break;
	case TUNE_AMBER:
		sprintf(line0, "TUNE: AMBER     ");
		sprintf(line1, "TIME:%02ds (R:%02ds)", temp_amber / 1000, temp_red / 1000);
		break;
	case TUNE_GREEN:
		sprintf(line0, "TUNE: GREEN     ");
		sprintf(line1, "TIME:%02ds (R:%02ds)", temp_green / 1000, temp_red / 1000);
		break;
	default:
		return;
	}

	lcd_goto_xy(0, 0);
	lcd_send_string(line0);
	lcd_goto_xy(1, 0);
	lcd_send_string(line1);
}
