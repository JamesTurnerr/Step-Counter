/*
 * task_joystick.c
 *
 *  Created on: 12/03/2026
 *      Author: james
 */

#include "task_joystick.h"

void update_joystick(void)
{
	HAL_ADC_Start_DMA(&hadc1, (uint32_t*)raw_adc, 2);
}

uint16_t get_joystick_x()
{
	update_joystick();
	return raw_adc[1];
}

uint16_t get_joystick_y()
{
	update_joystick();
	return raw_adc[0];
}
