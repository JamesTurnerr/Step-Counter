/*
 * menu.c
 *
 *  Created on: 25/03/2026
 *      Author: james
 */

#include <stdbool.h>

#include "joystick.h"
#include "menu.h"
#include "test_mode.h"
#include "steps.h"
#include "goal.h"
#include "task_buzzer.h"

#define JOYSTICK_THRESHOLD 70 //how far in % the joystick needs to be moved to go to the next menu screen

static menu_display_type current_menu = CURRENT_STEPS;
static int16_t joystickCentered = 1;    // must return to

current_steps_state current_steps_state_state = NUMBER_STEPS;
current_steps_state distance_travelled_state_state = DISTANCE_KILOMETERS;



void menu_left(void);
void menu_right(void);
void toggle_units(void);
void increase_steps_by_joystick(void);
void decrease_steps_by_joystick(void);

void menu_update(uint32_t ticks)

{
	//static bool prev_setting_goal = false;  // to detect changes for menu update

	// for left/right of joystick
	if (calculate_joystick_x_percent() <= JOYSTICK_THRESHOLD && calculate_joystick_y_percent() <= JOYSTICK_THRESHOLD)//joystick is in the rest position in the x and y axis
	{
		joystickCentered = 1;    // track if joystick is idle.
	}


	if (calculate_joystick_x_percent() >= JOYSTICK_THRESHOLD && get_joystick_x_direction_enum() == JOYSTICK_RIGHT && joystickCentered == 1)
	{
		register_activity(ticks);
		if (current_menu != SET_GOAL_STATE) {
			menu_right();
		}

	}
	else if (calculate_joystick_x_percent() >= JOYSTICK_THRESHOLD && get_joystick_x_direction_enum() == JOYSTICK_LEFT && joystickCentered == 1)
	{
		register_activity(ticks);
		if (current_menu != SET_GOAL_STATE) {
			menu_left();
		}
	}







	// for up/down of joystick
	if (is_in_test_mode() == 0)   // you have up/down action controlling steps in test mode
	{
		if (calculate_joystick_y_percent() >= JOYSTICK_THRESHOLD && get_joystick_y_direction_enum() == JOYSTICK_UP && joystickCentered == 1)
		{
			register_activity(ticks);
			toggle_units();   // but DONT change display state
		}
	}
	else
	{
		if (get_joystick_y_direction_enum() == JOYSTICK_UP)
		{
			register_activity(ticks);
			increase_steps_by_joystick();
		}
		if (get_joystick_y_direction_enum() == JOYSTICK_DOWN)
		{
			register_activity(ticks);
			decrease_steps_by_joystick();
		}
	}




}



void new_set_goal_pushed(void)   // this is called after a successful 1s push of the joystick.
{
	if (current_menu == GOAL_PROGRESS)
	{

		current_menu = SET_GOAL_STATE;
	}
	else if (current_menu == SET_GOAL_STATE)
	{
	    // the important stuff
        set_new_goal();
		current_menu = GOAL_PROGRESS;

	}
}



void revert_set_goal_pushed()  // don't change anything
{

    if (current_menu == SET_GOAL_STATE)
    {
    	current_menu = GOAL_PROGRESS;
    }

}








void menu_left(void)
{
	joystickCentered = 0;

	if (current_menu <= 2)
	{
	    if (current_menu == 0)
	    {
	    	current_menu = 2;
	    } else {
	    	current_menu--;
	    }
	}
}

void menu_right(void)
{

	joystickCentered = 0;

	if (current_menu <= 2)
	{
	    if (current_menu == 2)
	    {
	    	current_menu = 0;
	    } else {
	    	current_menu++;
	    }
	}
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

		default:
			NULL;

	}
}

menu_display_type get_current_menu(void)
{
	return current_menu;
}

bool get_setting_goal(void)
{
	return (current_menu == SET_GOAL_STATE);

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
	uint16_t goal = get_goal_count();

	increase_test_mode_steps((goal * joystick_y_percent_value)/3200 +1);
}

void decrease_steps_by_joystick(void)
{
	uint16_t joystick_y_percent_value = calculate_joystick_y_percent();
	uint16_t goal = get_goal_count();

	decrease_test_mode_steps((goal * joystick_y_percent_value)/3200 +1);
}
