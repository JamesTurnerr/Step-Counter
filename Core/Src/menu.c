/*
 * menu.c
 *
 *  Created on: 25/03/2026
 *      Author: james
 */

#include "menu.h"
#include "task_joystick.h"
#include "test_mode.h"
#include "steps.h"

#define JOYSTICK_THRESHOLD 70 //how far in % the joystick needs to be moved to go to the next menu screen

static menu_display_type current_menu = CURRENT_STEPS;
static int16_t joystickCentered = 1;

current_steps_state current_steps_state_state = NUMBER_STEPS;
current_steps_state distance_travelled_state_state = DISTANCE_KILOMETERS;

void menu_left(void);
void menu_right(void);
void toggle_units(void);
void increase_steps_by_joystick(void);
void decrease_steps_by_joystick(void);

void menu_update()
{
	if (calculate_joystick_x_percent() <= JOYSTICK_THRESHOLD && calculate_joystick_y_percent() <= JOYSTICK_THRESHOLD)//joystick is in the rest position in the x and y axis
	{
		joystickCentered = 1;
	}
	if (calculate_joystick_x_percent() >= JOYSTICK_THRESHOLD && get_joystick_x_direction_enum() == JOYSTICK_RIGHT && joystickCentered == 1)
	{
		menu_right();
	}
	if (calculate_joystick_x_percent() >= JOYSTICK_THRESHOLD && get_joystick_x_direction_enum() == JOYSTICK_LEFT && joystickCentered == 1)
	{
		menu_left();
	}
	if (is_in_test_mode() == 0)
	{
		if (calculate_joystick_y_percent() >= JOYSTICK_THRESHOLD && get_joystick_y_direction_enum() == JOYSTICK_UP && joystickCentered == 1)
		{
			toggle_units();
		}
	}
	else
	{
		if (get_joystick_y_direction_enum() == JOYSTICK_UP)
		{
			increase_steps_by_joystick();
		}
		if (get_joystick_y_direction_enum() == JOYSTICK_DOWN)
		{
			decrease_steps_by_joystick();
		}
	}
}

void menu_left(void)
{
	joystickCentered = 0;
	if (current_menu <= 0) current_menu = 2;
	else current_menu--;
}

void menu_right(void)
{
	joystickCentered = 0;
	if (current_menu >= 2) current_menu = 0;
	else current_menu++;
}

void toggle_units(void)
{
	joystickCentered = 0;
	switch(current_menu)
	{
	case CURRENT_STEPS:
		current_steps_state_state++;
		if (current_steps_state_state > 1) current_steps_state_state = 0;
		break;
	case DISTANCE_TRAVELLED:
		distance_travelled_state_state++;
		if (distance_travelled_state_state > 1) distance_travelled_state_state = 0;
		break;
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

current_steps_state get_current_steps_state_state(void)
{
	return current_steps_state_state;
}

current_steps_state get_distance_travelled_state_state(void)
{
	return distance_travelled_state_state;
}

void increase_steps_by_joystick(void)
{
	uint16_t joystick_y_percent_value = calculate_joystick_y_percent();
	increase_test_mode_steps(joystick_y_percent_value*(joystick_y_percent_value/25)+1);
}

void decrease_steps_by_joystick(void)
{
	uint16_t joystick_y_percent_value = calculate_joystick_y_percent();
	decrease_test_mode_steps(joystick_y_percent_value*(joystick_y_percent_value/25)+1);
}
