/*
 * menu.h
 *
 *  Created on: 25/03/2026
 *      Author: james
 */

#ifndef INC_MENU_H_
#define INC_MENU_H_

typedef enum
{
	CURRENT_STEPS = 0,
	GOAL_PROGRESS,
	DISTANCE_TRAVELLED,
	SET_GOAL_STATE
} menu_display_type;

void menu_update(void);
menu_display_type get_current_menu(void);
void set_current_menu(menu_display_type menu_state);

#endif /* INC_MENU_H_ */
