/*
 * haptic_feedback.c
 *
 *  Created on: 26/03/2026
 *      Author: james
 */

#include "haptic_feedback.h"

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
