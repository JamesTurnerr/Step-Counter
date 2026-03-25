/*
 * menu.c
 *
 *  Created on: 25/03/2026
 *      Author: james
 */

#include "menu.h"
#include "task_joystick.h"

static menu_display_type current_menu = CURRENT_STEPS;
static int16_t joystickCentered = 1;

void menu_update()
{
	if (current_menu >= 3)
	{
		current_menu = 0;
	}
	if (current_menu <= -1)
	{
		current_menu = 3;
	}
	if (calculate_joystick_x_percent() == 0)
	{
		joystickCentered = 1;
	}
	else
	{
		if (calculate_joystick_x_percent() != 0 && get_joystick_x_direction_enum() == JOYSTICK_RIGHT && joystickCentered == 1)
		{
			joystickCentered = 0;
			current_menu++;
		}
		if (calculate_joystick_x_percent() != 0 && get_joystick_x_direction_enum() == JOYSTICK_LEFT && joystickCentered == 1)
		{
			joystickCentered = 0;
			current_menu--;
		}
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
