/*
 * lcd.h
 *
 *  Created on: Nov 2, 2026
 *      Author: GIGABYTE
 */

#ifndef INC_LCD_H_
#define INC_LCD_H_

#include "main.h"

#define LCD_ADDR	(0x21 << 1)

void lcd_init(void);
void lcd_clear(void);
void lcd_goto_xy(int row, int col);
void lcd_send_string(char *str);
void lcd_send_number(int num);
void lcd_update(void);

#endif /* INC_LCD_H_ */
