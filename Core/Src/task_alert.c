/*  Group 50
 *  James, Mark
 *
 *  ALERT MODULE
 *  last modified: 09/05
 *
 */


#include <stdlib.h>
#include <stdbool.h>

#include "goal.h"
#include "steps.h"
#include "alert.h"
#include "gpio.h"
#include "menu.h"


#define TIMEOUT 50
#define SECOND_PERIOD 1000
#define ON_PERIOD 2*SECOND_PERIOD
#define OFF_SECONDS 10
#define OFF_PERIOD (OFF_SECONDS*SECOND_PERIOD)

static bool is_old_goal = false;
static uint32_t last_activity = 0;
static bool alert = false;
static buzzerState_t buzzer_state = REST;


// Forward Declarations
static void turn_on_haptic_feedback(void);
static void turn_off_haptic_feedback(void);
static void update_buzzer(uint32_t);


// Task

void alert_handler(uint32_t ticks)
{
	if (alert)
	{
		if (ticks < (last_activity + TIMEOUT))
		{
			alert = false;
		}
	}

	if (!alert)
	{
	    buzzer_state = REST;
	    if (get_goal_complete())
	    {
	    	if (!is_old_goal)
	    	{
			    alert = true;
			    is_old_goal = true;
			    alert_menu_set();      // you only set alert to force the menu to CURRENT_STEPS
	    	}

	    } else {
	    	is_old_goal = false;
	    }
  	}
	update_buzzer(ticks);
}


// Interactive Functions

void register_activity(uint32_t ticks)    // called on any user activity
{
	last_activity = ticks;
}
void goal_change(void)  // called upon goal change
{
	is_old_goal = false;
}
bool get_alert(void)  // getter for the alert state, used by lcd_screen
{
	return alert;
}


// Internal

static void update_buzzer(uint32_t ticks)
{
	static uint32_t timestamp;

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

		case REST:
			turn_off_haptic_feedback();
			if (alert)
			{
				timestamp = ticks + ON_PERIOD;
				buzzer_state = ON;
				turn_on_haptic_feedback();
			}
	}

}


// Internal

static void turn_on_haptic_feedback(void)
{
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_1, GPIO_PIN_SET);
}

static void turn_off_haptic_feedback(void)
{
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_1, GPIO_PIN_RESET);
}


