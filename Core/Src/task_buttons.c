/*
 * task_buttons.c
 *
 *  Created on: 12/03/2026
 *      Author: james
 */

#include "task_buttons.h"
#include "steps.h"
#include "test_mode.h"

void execute_task_buttons(void)
{
	buttons_update();
	enum butNames start = UP;

	for (int i = 0; i < NUM_BUTTONS; i++)
	{
		if (buttons_checkButton(start + i) == PUSHED)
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
				increase_steps(7); // increase step count by 7 when SW4 is pressed
				break;
			case 3:		//SW3
				rgb_led_toggle(1);
				break;
			}
		}
	}
}
