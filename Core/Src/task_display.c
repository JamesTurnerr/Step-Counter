/*
 * task_display.c
 *
 *  Created on: 12/03/2026
 *      Author: james
 */

#include "lcd_screen.h"
#include "task_display.h"
#include "menu.h"


void display_menu(void)
{
	switch (get_current_menu())
	{
	case CURRENT_STEPS:
		display_current_steps();
		break;
	case GOAL_PROGRESS:
		display_goal_progress();
		break;
	case DISTANCE_TRAVELLED:
		display_distance_travelled();
		break;
	case SET_GOAL_STATE:
		display_setting_goal();
	}
}


