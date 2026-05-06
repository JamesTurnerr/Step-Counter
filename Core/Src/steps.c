/*
 * steps.c
 *
 *  Created on: 25/03/2026
 *      Author: james
 */
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>

#include "task_buzzer.h"
#include "steps.h"
#include "goal.h"

#define MAX_DIGITS 6
#define BUFFER_LENGTH (MAX_DIGITS + 2)

// forward declarations
static void float_conv(uint8_t, uint8_t);
static uint32_t get_distance_meters_whole(void);

static int16_t virtual_step_count = 0;
static int16_t imu_step_count = 0;
static int16_t step_count = 0;
static char number_buffer[BUFFER_LENGTH];

void increase_virtual_steps(int32_t count)
{
	virtual_step_count += count;
	update_step_count();
}

void increase_imu_steps(int32_t count)
{
	imu_step_count += count;
	update_step_count();
}

void set_virtual_step_count(int16_t count)
{
	virtual_step_count = count;
	update_step_count();
}

void set_imu_step_count(int16_t count)
{
	imu_step_count = count;
	update_step_count();
}

void increase_test_mode_steps(int32_t count)
{
	uint16_t goal = get_goal_count();

	if (calculate_step_count() < goal - 10)
	{
		if (calculate_step_count() + count > goal - 10)
		{
			virtual_step_count = goal - 10 - imu_step_count;
		} else {
			virtual_step_count += count;
		}
		update_step_count();
    }
}

void decrease_test_mode_steps(int32_t count)
{
	if (count <= calculate_step_count())
	{
		virtual_step_count -= count;
		update_step_count();
	}
	else
	{
		virtual_step_count = 0-imu_step_count;
		update_step_count();
	}
}

int16_t calculate_step_count(void)
{
	return imu_step_count + virtual_step_count;
}

void update_step_count(void)
{
	step_count = imu_step_count + virtual_step_count;
}
// getters

uint16_t get_step_count(void)
{
	return step_count;
}
char* get_distance_km(uint8_t digits) // max DIGITS is 6.
{
    uint32_t whole_value = get_distance_meters_whole(); // km is +3 dp, so +4 considering meter conv. (+4 ALWAYS)
    uint8_t len = snprintf(number_buffer, BUFFER_LENGTH, "%lu", whole_value);   // so max length is 5!!

    float_conv(len, digits);
    return number_buffer;
}
char* get_distance_yards(uint8_t digits) // max digits is 6
{
	uint32_t whole_value  = ((1000 * get_distance_meters_whole()) / 914) * 1000;  // +4 ASWELL.
    uint8_t len = snprintf(number_buffer, BUFFER_LENGTH, "%lu", whole_value);

    float_conv(len, digits);
    return number_buffer;
}


static uint32_t get_distance_meters_whole(void)
{
    return 8 * step_count;
}

static void float_conv(uint8_t len, uint8_t digits)
{
	uint8_t dp_idx;
	uint8_t shift;
	uint8_t end_idx = 0;
	uint8_t i;
	uint8_t start_idx;
	uint8_t boundary_idx;
	bool starting_zero = false;

	if (len > digits) {
		start_idx = digits - 1;
	} else {
	    start_idx = len - 1;
	}

	if ((len - 4) < 1) {
		dp_idx = 1;   // basically locking it, so we refer to increasing shift count rather than DP position
		shift = 4 - len + 2;
        starting_zero = true;
	} else {
		dp_idx = len - 4;  // standard - move dp_idx 4 places left.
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
		boundary_idx = digits + 1;

    } else {
    	boundary_idx = dp_idx;   // DONT restrict to digits + 1, like above

    	// to remove extra sig-figs if present AKA make them zero - 8859 -> 8850

    	//uint8_t difference = end_idx - start_idx - 1;
    	//while (difference > 0)
		//{
    	//	i = boundary_idx - difference;
    	//	number_buffer[i] = '0';
    	//	difference--;
		//}
    }

	// 0's get cleaned off, so the boundary and beyond
	for (i = boundary_idx; i < (BUFFER_LENGTH - 1) ; i++)
	{
		number_buffer[i] = '0';
	}

	//set the 0.   and add internal 0's
	if (starting_zero) {
		number_buffer[0] = '0';
		for (i = (dp_idx + 1); i < shift; i++)
		{
			number_buffer[i] = '0';
		}
	}

	// add decimal point, then clean
	number_buffer[dp_idx] = '.';
	bool cleaning = true;
		i = MAX_DIGITS;

		while (cleaning && (i > 0))
		{                                      // from padding          // from small lengths
			if (number_buffer[i] == '.' || number_buffer[i] == '0' || number_buffer[i] == '\0') {

				if (number_buffer[i] == '.') {
					cleaning = false;    // don't clean into whole part
				}
				number_buffer[i] = '\0';

			} else {
				cleaning = false;
			}

			i--;
		}
	number_buffer[BUFFER_LENGTH - 1] = '\0';   // could get shifted out, so ensure replacement
}


