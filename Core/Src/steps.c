/*  Group 50
 *  James, Mark
 *
 *  STEP MODULE
 *  last modified: 10/05
 *
 */

#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>

#include "gpio.h"
#include "steps.h"
#include "goal.h"
#include "read_imu.h"


#define MAX_DIGITS 6
#define BUFFER_LENGTH (MAX_DIGITS + 2)

// Forward Declarations
static void to_float(uint8_t, uint8_t);
static void update_step_count(void);
static int16_t calculate_step_count(void);
static uint32_t get_distance_meters_whole(void);

static int32_t virtual_step_count = 0;    // make 32 bit since we need swing in the negative direction
static uint16_t imu_step_count = 0;
static uint16_t step_count = 0;
static char number_buffer[BUFFER_LENGTH];


// Interactive Functions

void increase_virtual_steps(uint16_t count)
{
	virtual_step_count += count;
	update_step_count();
}

void increase_test_mode_steps(uint16_t count)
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

void decrease_test_mode_steps(uint16_t count)
{
	if (count <= calculate_step_count())
	{
		virtual_step_count -= count;
		update_step_count();

	} else {
		virtual_step_count = 0 - imu_step_count;
		update_step_count();
	}
}


// Getter Functions

uint16_t get_step_count(void)     // total steps cannot be negative
{
	return step_count;
}

char* get_distance_km(uint8_t digits) // max DIGITS is 6.
{
    uint32_t whole_value = get_distance_meters_whole(); // km is +3 dp, so +4 considering meter conv. (+4 ALWAYS)
    uint8_t len = snprintf(number_buffer, BUFFER_LENGTH, "%lu", whole_value);   // so max length is 5!!

    to_float(len, digits);
    return number_buffer;
}

char* get_distance_yards(uint8_t digits) // max digits is 6
{
	uint32_t whole_value  = ((1000 * get_distance_meters_whole()) / 914) * 1000;  // +4 ASWELL.
    uint8_t len = snprintf(number_buffer, BUFFER_LENGTH, "%lu", whole_value);

    to_float(len, digits);
    return number_buffer;
}


// Internal Functions

static uint32_t get_distance_meters_whole(void)
{
    return 8 * step_count;
}

static void to_float(uint8_t len, uint8_t digits)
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
    	boundary_idx = dp_idx;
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
		{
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

static void update_step_count(void)
{
	step_count = imu_step_count + virtual_step_count;
}

static int16_t calculate_step_count(void)
{
	return imu_step_count + virtual_step_count;
}

// Step Detection IMU Callback
void HAL_GPIO_EXTI_Rising_Callback(uint16_t GPIO_Pin)
{
	if (GPIO_Pin & GPIO_PIN_10)
	{
		uint16_t step_count = read_imu_step_count();
		if (step_count != 0)
		{
			imu_step_count = step_count;
			update_step_count();
		}
	}
}


