/*
 * steps.c
 *
 *  Created on: 25/03/2026
 *      Author: james
 */
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <task_buzzer.h>

#include "steps.h"
#include "goal.h"


#define MAX_DIGITS 6
#define BUFFER_LENGTH (MAX_DIGITS + 2)

static int16_t step_count = 0;

static char number_buffer[BUFFER_LENGTH];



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








static uint32_t get_distance_m(void)     // a bit longer for this one
{
    return 8 * step_count; // infer +1 (decimal places)
//step count once finished debugging.

}


static void float_conv(uint8_t len, uint8_t digits)
{
	uint8_t dp_idx;
	uint8_t shift;
	uint8_t end_idx = 0;
	uint8_t i;

	uint8_t start_idx;

	uint8_t boundrary_idx;



	if (len > digits) {
		start_idx = digits - 1;
	} else {
	    start_idx = len - 1;
	}


	bool starting_zero = false;


	if ((len - 4) < 1)
	{
		dp_idx = 1;   // basically locking it, so we refer to increasing shift count
		shift = 4 - len + 2;
        starting_zero = true;



	} else {
		dp_idx = len - 4;
		shift = 1;
		end_idx = dp_idx;
	}


    if (start_idx >= end_idx)
    {
		i = start_idx + 1;
		do {
			i--;
			if (i < digits + 2 - shift) {
				number_buffer[i + shift] = number_buffer[i];
			}

		} while (i != end_idx);
		boundrary_idx = start_idx + shift + 1;

    } else {
    	boundrary_idx = dp_idx;

    	// to remove extra sig-figs
    	//uint8_t difference = end_idx - start_idx - 1;
    	//while (difference > 0)
		//{
    	//	i = boundrary_idx - difference;
    	//	number_buffer[i] = '0';
    	//	difference--;
		//}

    }

	// use this for 0 padding on right
	for (i = boundrary_idx; i < (BUFFER_LENGTH - 1) ; i++)
	{
		number_buffer[i] = '0';

	}

	// use this for no padding.
	//if (len + shift < ((shift > 0) ? digits + 1 : digits))
	//{
	//	number_buffer[len + shift] = '\0';
	//}


	if (starting_zero) {
		number_buffer[0] = '0';
		for (i = (dp_idx + 1); i < shift; i++)
		{
			number_buffer[i] = '0';
		}
	}




	number_buffer[dp_idx] = '.';
	bool cleaning = true;
		i = MAX_DIGITS;

		while (cleaning && (i > 0))
		{
			if (number_buffer[i] == '.' || number_buffer[i] == '0' || number_buffer[i] == '\0') {

				if (number_buffer[i] == '.') {
					cleaning = false;
				}
				number_buffer[i] = '\0';

			} else {
				cleaning = false;
			}

			i--;
		}
	number_buffer[BUFFER_LENGTH - 1] = '\0';


}



char* get_distance_km(uint8_t digits)    // max DIGITS is 6.
{

    uint32_t whole_value = get_distance_m(); // km is +3 dp, so +4 considering meter conv. (+4 ALWAYS)

    uint8_t len = snprintf(number_buffer, BUFFER_LENGTH, "%lu", whole_value);   // so max length is 5!!

    float_conv(len, digits);



    return number_buffer;
}


char* get_distance_yards(uint8_t digits)      // conv from meters!!, no decimal place, 5 digits - 6 long with \0
{
	uint32_t whole_value  = ((1000 * get_distance_m()) / 914) * 1000;  // +4 ASWELL.

    uint8_t len = snprintf(number_buffer, BUFFER_LENGTH, "%lu", whole_value);

    float_conv(len, digits);


    return number_buffer;
}
