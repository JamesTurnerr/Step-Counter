/*
 * task_blinky.c
 *
 *  Created on: 12/03/2026
 *      Author: james
 */

#include "task_blinky.h"
#include "gpio.h"


void execute_task_blinky(void)
{
	HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
}
