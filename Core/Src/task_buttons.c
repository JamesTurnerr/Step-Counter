/*
 * task_buttons.c
 *
 *  Created on: 12/03/2026
 *      Author: james
 */
#include <stdint.h>
#include <stdbool.h>

#include "task_buttons.h"
#include "steps.h"
#include "test_mode.h"
#include "buttons.h"
#include "menu.h"
#include "rgb.h"
#include "task_buzzer.h"
#include "pwm.h"

#define JOYSTICK_PRESS_TICKS 1000

void execute_task_buttons(uint32_t ticks)
{
	static uint32_t check_time;
	buttonState_t button_state;
	buttons_update();

	for (int i = 0; i < NUM_BUTTONS; i++)
	{
		button_state = buttons_checkButton(i);

		// need to isolate this button since we care about its release
		if (i == 4)
		{
			switch (button_state)
			{
					case PUSHED:
						register_activity(ticks);
						check_time = ticks + JOYSTICK_PRESS_TICKS; // timestamp for 1 second later
						break;

					case RELEASED:

						if (ticks > check_time) // check duration
						{
							new_set_goal_pushed();
						}
						else
						{
							revert_set_goal_pushed();
						}
						break;

					default:
						NULL;
			}
		}
		else if (button_state == PUSHED)
		{
			register_activity(ticks);

			if (!get_setting_goal())
			{
				switch(i)
				{
				case 0:		//SW1
					uint8_t duty_cycle = pwm_getDutyCycle(&htim2, TIM_CHANNEL_3);
					duty_cycle = (duty_cycle + 10) % 110;
					pwm_setDutyCycle(&htim2, TIM_CHANNEL_3, duty_cycle);
					break;
				case 1:		//SW2
					rgb_led_toggle(3);
					test_mode_button_pressed();
					//toggle_serial_debugging();
					break;
				case 2:		//SW4
					rgb_led_toggle(0);
					increase_virtual_steps(7); // increase step count by 7 when SW4 is pressed
					break;
				case 3:		//SW3
					rgb_led_toggle(1);
					break;
				default:
					NULL;

				}
			}
		}
	}

}







