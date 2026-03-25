/*
 * steps.c
 *
 *  Created on: 25/03/2026
 *      Author: james
 */

#include "steps.h"

static int32_t step_count = 0;
static int32_t goal_count = 1000;

void increase_steps(int32_t count)
{
	step_count += count;
}

void decrease_steps(int32_t count)
{
	step_count -= count;
}

int32_t get_step_count(void)
{
	return step_count;
}

void set_step_count(int32_t count)
{
	step_count = count;
}

int32_t get_goal_count(void)
{
	return goal_count;
}

void set_goal_count(int32_t count)
{
	goal_count = count;
}
