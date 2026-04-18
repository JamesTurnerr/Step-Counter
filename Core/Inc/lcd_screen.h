/*
 * lcd_screen.h
 *
 *  Created on: 16/04/2026
 *      Author: markw
 */

#ifndef INC_LCD_SCREEN_H_
#define INC_LCD_SCREEN_H_

// for app.c
void display_init(void);

void display_menu(void);
void display_current_steps(void);
void display_goal_progress(void);
void display_distance_travelled(void);
void display_setting_goal(void);
void display_joystick_coords(void);

#endif /* INC_LCD_SCREEN_H_ */
