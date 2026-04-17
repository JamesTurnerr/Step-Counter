/*
 * haptic_feedback.c
 *
 *  Created on: 26/03/2026
 *      Author: james
 */


#include <stdlib.h>
#include "task_buzzer.h"

#define TIMEOUT 10

#define MINUTE_PERIOD 1000
#define ON_PERIOD MINUTE_PERIOD
#define OFF_MINUTES 2
#define OFF_PERIOD (60*OFF_MINUTES*MINUTE_PERIOD)  // 5 minutes




static uint32_t last_activity = 0;
static bool alert = false;


static buzzerState_t buzzer_state;


void register_activity(uint32_t ticks)    // expose for task handlers to call this
{
	last_activity = ticks;

}






// put into task squedular.
void buzzer_updates(uint32_t ticks)

{



	if (alert) {
		if (ticks < (last_activity + TIMEOUT))
		{
			switch_buzzer();

		} else {


			switch (buzzer_state)
				{

					case ON:


						turn_off_haptic_feedback();
						timestamp = ticks + OFF_PERIOD;
						break;

					case OFF:



						turn_on_haptic_feedback();
						timestamp = ticks + ON_PERIOD;

					default:
						NULL;
				}
		}



	} else {


		buzzer_state = REST;

		if (get_step_count() >= get_goal_count())
		{
		    switch_buzzer();
		    timestamp = ticks + ON_PERIOD;
		}


	}


}





void switch_buzzer()
{
     if (alert) {



    	 turn_off_haptic_feedback();


     } else {

    	 buzzer_state = ON;
    	 turn_on_haptic_feedback();

     }
     alert = !alert;

}












void toggle_haptic_feedback(void)
{
	HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_1);
}

void turn_on_haptic_feedback(void)
{
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_1, GPIO_PIN_SET);
}

void turn_off_haptic_feedback(void)
{
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_1, GPIO_PIN_RESET);
}
