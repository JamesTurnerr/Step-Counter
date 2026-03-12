/*
 * task_buttons.c
 *
 *  Created on: 12/03/2026
 *      Author: james
 */
#include "task_buttons.h"

void execute_task_buttons(void)
{
	buttons_update();
	enum butNames start = UP;

	for (int i = 0; i < NUM_BUTTONS; i++)
	{
		if (buttons_checkButton(start + i) == PUSHED)
		{
			rgb_led_toggle(i);
		}
	}
}


void task_buttons(uint32_t ticks)
{
	if (ticks > checkButtonsNextRun)
	{
		execute_task_buttons();
		checkButtonsNextRun += CHECK_BUTTONS_PERIOD_TICKS;
	}
}
