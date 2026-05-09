/*  Group 50
 *  James, Mark
 *
 *  BUTTON TASKS MODULE
 *  last modified: 10/05
 *
 */


#include <stdint.h>
#include <stdbool.h>

#include "task_buttons.h"
#include "steps.h"
#include "test_mode.h"
#include "buttons.h"
#include "menu.h"
#include "rgb.h"
#include "pwm.h"
#include "alert.h"

#define JOYSTICK_PRESS_TICKS 1000

void execute_task_buttons(uint32_t ticks)
{
	static bool evaluated = true;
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
						evaluated = false;
						register_activity(ticks);
						check_time = ticks + JOYSTICK_PRESS_TICKS; // timestamp for 1 second later
						break;

					case RELEASED:

						if (!evaluated) // check duration
						{
							revert_set_goal_pushed();
						}
						evaluated = true;

					default:
						NULL;
			}

			if ((ticks > check_time) && (!evaluated))  // check duration
			{
				new_set_goal_pushed();
				evaluated = true;
			}


		}
		else if (button_state == PUSHED)
		{
			register_activity(ticks);   // register activity on all buttons

			if (!get_setting_goal())
			{
				switch(i)
				{
					case 1:		//SW2
						test_mode_button_pressed();
						break;

					case 2:		//SW4
						increase_virtual_steps(7); // increase step count by 7 when SW4 is pressed
						break;

					default:
						NULL;

				}
			}
		}
	}

}


