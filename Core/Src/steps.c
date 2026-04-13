/*
 * steps.c
 *
 *  Created on: 25/03/2026
 *      Author: james
 */

#include "steps.h"
#include "haptic_feedback.h"

static int32_t step_count = 0;
static int32_t goal_count = 1000;

void increase_steps(int32_t count)
{
	step_count += count;
	check_goal_achieved();
}

void increase_test_mode_steps(int32_t count)
{
	if (step_count < goal_count-10)
	{
		if (step_count <= goal_count-10 && count <= goal_count-10-step_count)
		{
			step_count += count;
		}
		else
		{
			step_count = goal_count-10;
		}
		check_goal_achieved();
	}

}

void decrease_steps(int32_t count)
{
	step_count -= count;
	check_goal_achieved();
}

void decrease_test_mode_steps(int32_t count)
{
	if (step_count >= 0 && count <= step_count)
	{
		step_count -= count;
	}
	else
	{
		step_count = 0;
	}
	check_goal_achieved();
}

int32_t get_step_count(void)
{
	return step_count;
}

void set_step_count(int32_t count)
{
	step_count = count;
	check_goal_achieved();
}

int32_t get_goal_count(void)
{
	return goal_count;
}

void set_goal_count(int32_t count)
{
	goal_count = count;
	check_goal_achieved();
}

void check_goal_achieved(void)
{
	if (step_count >= goal_count)
	{
		turn_on_haptic_feedback();
	}
	else
	{
		turn_off_haptic_feedback();
	}
}
