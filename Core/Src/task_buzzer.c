/*
 * haptic_feedback.c
 *
 *  Created on: 26/03/2026
 *      Author: james
 */


#include <stdlib.h>
#include <stdbool.h>
#include "task_buzzer.h"
#include "goal.h"
#include "steps.h"

#define TIMEOUT 50
#define SECOND_PERIOD 1000
#define ON_PERIOD 2*SECOND_PERIOD
#define OFF_SECONDS 10
#define OFF_PERIOD (OFF_SECONDS*SECOND_PERIOD)

static uint32_t last_activity = 0;
static bool alert = false;
static buzzerState_t buzzer_state = REST;

// forward declarations
static void switch_buzzer(void);
static void turn_on_haptic_feedback(void);
static void turn_off_haptic_feedback(void);

void register_activity(uint32_t ticks)    // called on button or joystick input
{
	last_activity = ticks;
}

void buzzer_updates(uint32_t ticks)
{
    static uint32_t timestamp;
    static bool old_goal_gate = false;
    static uint32_t completed_goal;     // track the completed goal.

	if (alert) {
		if (ticks < (last_activity + TIMEOUT))
		{
			switch_buzzer();

		} else {
			switch (buzzer_state)
			{
				case ON:
					if (ticks > timestamp)
					{
						turn_off_haptic_feedback();
						timestamp = ticks + OFF_PERIOD;
						buzzer_state = OFF;
					}
					break;

				case OFF:
					if (ticks > timestamp)
					{
						turn_on_haptic_feedback();
						timestamp = ticks + ON_PERIOD;
						buzzer_state = ON;
					}
					break;

				default:
					NULL;
			}
		}
	}

	if (!alert)
	{
	    buzzer_state = REST;
	    if (old_goal_gate == false)
	    {
		    if (get_step_count() >= get_goal_count())
		    {
			    completed_goal = get_goal_count();
			    switch_buzzer();
			    timestamp = ticks + ON_PERIOD;
			    old_goal_gate = true;
		    }

	    } else {
		    if (get_goal_count() != completed_goal)  // new goal if goal changes
		    {
			    old_goal_gate = false;
		    }   // for test mode - new goal if steps decrease below current goal
		    else if (get_step_count() < get_goal_count())
		    {
		    	old_goal_gate = false;
		    }
	    }
  	}

}


static void switch_buzzer(void)
{
     if (alert) {
    	 turn_off_haptic_feedback();

     } else {
    	 buzzer_state = ON;
    	 turn_on_haptic_feedback();
     }
     alert = !alert;
}

static void turn_on_haptic_feedback(void)
{
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_1, GPIO_PIN_SET);
}

static void turn_off_haptic_feedback(void)
{
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_1, GPIO_PIN_RESET);
}

// not used, or in header
void toggle_haptic_feedback(void)
{
	HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_1);
}
