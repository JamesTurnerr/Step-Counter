/*
 * task_blinky.c
 *
 *  Created on: 12/03/2026
 *      Author: james
 */

#include "task_blinky.h"
#include "gpio.h"


void task_blinky(uint32_t ticks)
{
	if(ticks > toggleLedNextRun)
	{
		execute_task_blinky();
		toggleLedNextRun += TOGGLE_LED_PERIOD_TICKS;
	}
}

void execute_task_blinky(void)
{
	HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
}
