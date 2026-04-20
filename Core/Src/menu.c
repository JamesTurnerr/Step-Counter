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

//how far in % the joystick needs to be moved to go to the next menu screen
#define JOYSTICK_THRESHOLD 70
//for test mode step increase rate
#define MAX_SECONDS 4
#define TASK_RATE_PRESCALER 8  // task frequency in app.c

//forward declarations
void menu_left(void);
void menu_right(void);
void toggle_units(void);
void increase_steps_by_joystick(void);
void decrease_steps_by_joystick(void);

static menu_display_type current_menu = CURRENT_STEPS;
static int16_t joystickCentered = 1;    // flag for returned to rest
static current_steps_state current_steps_state_state = NUMBER_STEPS;
static current_steps_state distance_travelled_state_state = DISTANCE_KILOMETERS;


void menu_update(uint32_t ticks)

{
	// for joystick left/right
	if (calculate_joystick_x_percent() <= JOYSTICK_THRESHOLD && calculate_joystick_y_percent() <= JOYSTICK_THRESHOLD)//joystick is in the rest position in the x and y axis
	{
		joystickCentered = 1;
	}

	if (calculate_joystick_x_percent() >= JOYSTICK_THRESHOLD && joystickCentered == 1)
	{
		register_activity(ticks);                        // register left/right movement
		if (current_menu != SET_GOAL_STATE) {            // block screen movement when setting goal
			if (get_joystick_x_direction_enum() == JOYSTICK_RIGHT) {
				menu_right();
			} else {
				menu_left();
			}
		}
	}

	// for joystick up/down


	if (is_in_test_mode() == 1) {
		if (get_joystick_y_direction_enum() == JOYSTICK_UP) {
			increase_steps_by_joystick();
		}
		else if (get_joystick_y_direction_enum() == JOYSTICK_DOWN)
		{
			decrease_steps_by_joystick();
		}
	}
	else if (joystickCentered == 1 && calculate_joystick_y_percent() >= JOYSTICK_THRESHOLD)
	{
		register_activity(ticks);
		if (get_joystick_y_direction_enum() == JOYSTICK_UP)
		{
			toggle_units();
		}
	}

}

void new_set_goal_pushed(void)   // Called after a >1s push of the joystick
{
	if (current_menu == GOAL_PROGRESS)
	{
		current_menu = SET_GOAL_STATE;
	}
	else if (current_menu == SET_GOAL_STATE)
	{
        set_new_goal();
		current_menu = GOAL_PROGRESS;
	}
}

void revert_set_goal_pushed()  // don't change goal, but allow the state revert
{
    if (current_menu == SET_GOAL_STATE)
    {
    	current_menu = GOAL_PROGRESS;
    }
}

void menu_left(void)
{
	joystickCentered = 0;
	if (current_menu == 0)
	{
		current_menu = 2;
	} else {
		current_menu--;
	}
}

void menu_right(void)
{
	joystickCentered = 0;

	if (current_menu == 2)
	{
		current_menu = 0;
	} else {
		current_menu++;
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

void increase_steps_by_joystick(void)
{
	uint16_t joystick_y_percent_value = calculate_joystick_y_percent();
	uint16_t goal = get_goal_count();

	if (joystick_y_percent_value < 10) {
		increase_test_mode_steps(1);         //
	} else {
		increase_test_mode_steps((goal * joystick_y_percent_value)/(MAX_SECONDS*TASK_RATE_PRESCALER*100));
	}
}

void decrease_steps_by_joystick(void)
{
	uint16_t joystick_y_percent_value = calculate_joystick_y_percent();
	uint16_t goal = get_goal_count();

	decrease_test_mode_steps((goal * joystick_y_percent_value)/(MAX_SECONDS*TASK_RATE_PRESCALER*100) +1);
}


// getters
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
