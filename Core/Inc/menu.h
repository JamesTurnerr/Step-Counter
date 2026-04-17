/*
 * menu.h
 *
 *  Created on: 25/03/2026
 *      Author: james
 */

#ifndef INC_MENU_H_
#define INC_MENU_H_

#include <stdbool.h>

typedef enum
{
	CURRENT_STEPS = 0,
	GOAL_PROGRESS,
	DISTANCE_TRAVELLED,
	SET_GOAL_STATE
} menu_display_type;

typedef enum
{
	NUMBER_STEPS = 0,
	PERCENT_STEPS
} current_steps_state;

typedef enum
{
	DISTANCE_KILOMETERS = 0,
	DISTANCE_YARDS
} distance_travelled_state;

current_steps_state get_current_steps_state_state(void);
current_steps_state get_distance_travelled_state_state(void);

void menu_update(uint32_t);
void new_set_goal_pushed(void);
void revert_set_goal_pushed(void);

menu_display_type get_current_menu(void);
void set_current_menu(menu_display_type menu_state);
bool get_setting_goal(void);



#endif /* INC_MENU_H_ */
