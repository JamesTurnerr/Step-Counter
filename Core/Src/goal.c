/*  Group 50
 *  James, Mark
 *
 *  GOAL MODULE
 *  last modified: 09/05
 *
 */


#include <stdbool.h>
#include <stdint.h>
#include "joystick.h"

#define MAX_GOAL 15000
#define QUANT_STEP 50                  // keep as nice number for even quantizing
#define POT_ADC_RANGE 4008
#define STEP_RANGE (MAX_GOAL - 500)
#define QUANT_LEVELS_COUNT (STEP_RANGE/QUANT_STEP)

static uint16_t goal = 1000;  // default


uint16_t convert_pot_to_goal()
{
	uint16_t pot_reading = get_pot();

	//edge case
	if (pot_reading < 86) {
		pot_reading = 86;
	}

	uint32_t quant;  // larger for arithmetic, intermediate value is  <= ~ 405,000

	// use special rounding trick for the quantization level
	quant = 2*QUANT_LEVELS_COUNT*(pot_reading - 86) + POT_ADC_RANGE;
	quant /= 2*POT_ADC_RANGE;

    uint16_t new_goal = quant * QUANT_STEP + 500;

    if (new_goal > 15000)
    {
    	 new_goal = 15000;
    }
    return new_goal;
}

void set_new_goal(void)
{
	goal = convert_pot_to_goal();
	goal_change();   // call this to task_notification.
}


// Getters

uint16_t get_goal_count(void)
{
	return goal;
}
bool get_goal_complete(void)
{
	return get_step_count() >= goal;
}



