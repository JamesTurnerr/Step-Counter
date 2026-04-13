/*
 * task_display.h
 *
 *  Created on: 12/03/2026
 *      Author: james
 */

#ifndef INC_TASK_DISPLAY_H_
#define INC_TASK_DISPLAY_H_

#include "ssd1306.h"
#include "ssd1306_conf.h"
#include "ssd1306_fonts.h"
#include "task_joystick.h"

void display_init(void);
void display_joystick_coords(void);
//FSM
void display_menu(void);
void display_current_steps(void);
void display_goal_progress(void);
void display_distance_travelled(void);



#endif /* INC_TASK_DISPLAY_H_ */
