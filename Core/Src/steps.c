/*
 * steps.c
 *
 *  Created on: 25/03/2026
 *      Author: james
 */
#include <stdint.h>
#include <stdio.h>

#include "steps.h"
#include "haptic_feedback.h"
#include "goal.h"



static int16_t step_count = 0;

static char number_buffer[8];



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



static uint32_t get_distance_m(void)     // a bit longer for this one
{
    return 8 * step_count; // infer +1 (decimal places)


}


static void float_conv(uint8_t len)
{

	uint8_t start_idx = len -1;  // always, since length >= 1 for a uint.
	uint8_t dp_idx;
	uint8_t shift;

	if ((len - 4) < 1)
	{
		dp_idx = 1;   // basically locking it, so we refer to increasing shift count
		shift = 4 - len + 2;

	} else {
		dp_idx = len - 4;
		shift = 1;
	}

	uint8_t end_idx = (len == 1) ? 0 : dp_idx;   // if to make range being 1

	for (uint8_t i = start_idx; i >= end_idx; i--)
	{
		number_buffer[i + shift] = number_buffer[i];

	}

	number_buffer[dp_idx] = '.';
}


// these must be null terminated.    12.15  Km, so 6 long?
char* get_distance_km(uint8_t digits)    // max DIGITS is 6.
{

    uint32_t whole_value = get_distance_m(); // km is +3 dp, so +4 considering meter conv. (+4 ALWAYS)

    uint8_t len = snprintf(number_buffer, digits + 2, "%lu", whole_value);   // so max length is 5!!

    float_conv(len);


    number_buffer[digits + 1] = '\0';  // the end of our string may get shifted out.

    return number_buffer;
}


char* get_distance_yards(uint8_t digits)      // conv from meters!!, no decimal place, 5 digits - 6 long with \0
{
	uint32_t whole_value  = 914 * get_distance_m();   // yards is +3 dp, so +4 ASWELL.

    uint8_t len = snprintf(number_buffer, digits + 2, "%lu", whole_value);

    float_conv(len);

    number_buffer[digits + 1] = '\0';  // the end of our string may get shifted out.

    return number_buffer;
}
