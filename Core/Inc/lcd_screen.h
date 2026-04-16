/*
 * lcd_screen.h
 *
 *  Created on: 16/04/2026
 *      Author: markw
 */

#ifndef INC_LCD_SCREEN_H_
#define INC_LCD_SCREEN_H_



#include "ssd1306.h"
#include "ssd1306_conf.h"
#include "ssd1306_fonts.h"
#include <stdio.h>

void display_init(void);
void display_joystick_coords(void);
//FSM
void display_menu(void);
void display_current_steps(void);
void display_goal_progress(void);
void display_distance_travelled(void);
void display_setting_goal(void);

#endif /* INC_LCD_SCREEN_H_ */
