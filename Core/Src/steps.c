/*
 * steps.c
 *
 *  Created on: 25/03/2026
 *      Author: james
 */
#include <stdint.h>

#include "steps.h"
#include "haptic_feedback.h"
#include "goal.h"

static int16_t step_count = 0;


void increase_steps(int32_t count)
{
	step_count += count;
}


void increase_test_mode_steps(int32_t count)
{
	uint16_t goal = get_goal_count();
	if (step_count <  goal - 10)
	{


		if (step_count + count > goal - 10)
		{
			step_count = goal - 10;
		}
		else
		{
			increase_steps(count);
		}

	}


}


void decrease_test_mode_steps(int32_t count)
{
	if (count <= step_count)
	{
		step_count -= count;
	}
	else
	{
		step_count = 0;
	}

}

uint16_t get_step_count(void)   // for lcd_screen display
{
	return step_count;
}





// hmmmm do later

void check_goal_achieved(void)
{

	if (step_count >= get_goal_count())
	{
		turn_on_haptic_feedback();
	}
	else
	{
		turn_off_haptic_feedback();
	}
}



static char* get_distance_m(void)     // a bit longer for this one
{

	NULL;

}

// these must be null terminated.    12.15  Km, so 6 long?
char* get_distance_km(void)
{
	NULL;
}


char* get_distance_yard(void)      // conv from meters!!, no decimal place, 5 digits - 6 long with \0
{
	NULL;
}
