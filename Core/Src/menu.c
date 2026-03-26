/*
 * menu.c
 *
 *  Created on: 25/03/2026
 *      Author: james
 */

#include "menu.h"
#include "task_joystick.h"

#define JOYSTICK_THRESHOLD 70 //how in % the joystick needs to be moved to go to the next menu screen

static menu_display_type current_menu = CURRENT_STEPS;
static int16_t joystickCentered = 1;

void menu_update()
{
	if (calculate_joystick_x_percent() <= JOYSTICK_THRESHOLD)
	{
		joystickCentered = 1;
	}
	if (calculate_joystick_x_percent() >= JOYSTICK_THRESHOLD && get_joystick_x_direction_enum() == JOYSTICK_RIGHT && joystickCentered == 1)
	{
		joystickCentered = 0;
		if (current_menu >= 2) current_menu = 0;
		else current_menu++;
	}
	if (calculate_joystick_x_percent() >= JOYSTICK_THRESHOLD && get_joystick_x_direction_enum() == JOYSTICK_LEFT && joystickCentered == 1)
	{
		joystickCentered = 0;
		if (current_menu <= 0) current_menu = 2;
		else current_menu--;
	}


}

menu_display_type get_current_menu(void)
{
	return current_menu;
}

void set_current_menu(menu_display_type menu_state)
{
	current_menu = menu_state;
}
