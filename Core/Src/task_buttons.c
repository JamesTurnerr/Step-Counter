/*
 * task_buttons.c
 *
 *  Created on: 12/03/2026
 *      Author: james
 */

#include <stdbool.h>
#include "task_buttons.h"
#include "steps.h"
#include "test_mode.h"
#include "buttons.h"
#include "menu.h"
#include "rgb.h"

#include <stdint.h>
#include "pwm.h"

#include "ssd1306.h"
#include "ssd1306_conf.h"
#include "ssd1306_fonts.h"



#define JOYSTICK_PRESS_TICKS 1000



void execute_task_buttons(uint32_t ticks)
{

    // for the joystick press timing.

	static uint32_t check_time;
	buttonState_t button_state;
	buttons_update();


	for (int i = 0; i < NUM_BUTTONS; i++)
	{
		button_state = buttons_checkButton(i);

		if (i == 4)
		{
			switch (button_state)
			{
					case PUSHED:
						check_time = ticks + JOYSTICK_PRESS_TICKS;

						break;

					case RELEASED:

						if (ticks > check_time)
						{
							new_set_goal_pushed();
							ssd1306_Fill(Black);
							ssd1306_UpdateScreen();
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
		else if (!get_setting_goal() && (button_state == PUSHED))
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
			default:
				NULL;

			}

		}
	}





}







