/*
 * spares.c
 *
 *  Created on: 16/04/2026
 *      Author: markw
 */


void menu_update(void)


{
	//static bool prev_setting_goal = false;  // to detect changes for menu update

	// for left/right of joystick
	if (calculate_joystick_x_percent() <= JOYSTICK_THRESHOLD && calculate_joystick_y_percent() <= JOYSTICK_THRESHOLD)//joystick is in the rest position in the x and y axis
	{
		joystickCentered = 1;    // track if joystick is idle.
	}

	if (current_menu != SET_GOAL_STATE)
	{

		if (calculate_joystick_x_percent() >= JOYSTICK_THRESHOLD && get_joystick_x_direction_enum() == JOYSTICK_RIGHT && joystickCentered == 1)
		{
			menu_right();
		}
		else if (calculate_joystick_x_percent() >= JOYSTICK_THRESHOLD && get_joystick_x_direction_enum() == JOYSTICK_LEFT && joystickCentered == 1)
		{
			menu_left();
		}
	}






	// for up/down of joystick
	if (is_in_test_mode() == 0)   // you have up/down action controlling steps in test mode
	{
		if (calculate_joystick_y_percent() >= JOYSTICK_THRESHOLD && get_joystick_y_direction_enum() == JOYSTICK_UP && joystickCentered == 1)
		{
			toggle_units();   // but DONT change display state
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
