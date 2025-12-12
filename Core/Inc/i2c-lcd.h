/*
 * i2c-lcd.h
 *
 *  Created on: Dec 10, 2025
 *      Author: kiman
 */

#include "stm32f1xx_hal.h"

void lcd_init (void);   // initialize lcd

void lcd_send_cmd (char cmd);  // send command to the lcd

void lcd_send_data (char data);  // send data to the lcd

void lcd_send_string (char *str);  // send string to the lcd

void lcd_clear_display (void);	//clear display lcd

void lcd_goto_XY (int row, int col); //set proper location on screen

// APIs for traffic ligth project
void lcd_interface_auto();
void lcd_counter(int road, int n);

void lcd_interface_settings();
void lcd_increase_and_set(int select, int n);
