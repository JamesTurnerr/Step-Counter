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


uint16_t calculate_joystick_x_percent(uint16_t joystick_x)
{
	if (joystick_x >= JOYSTICK_REST_LOW_X && joystick_x <= JOYSTICK_REST_HIGH_X)
	{
		return 0;
	}
	else
	{
		if (joystick_x < JOYSTICK_REST_LOW_X)
		{
			if (joystick_x < JOYSTICK_MIN_X)
			{
				return 100;
			}
			else
			{
				return (uint16_t)(100-(joystick_x-JOYSTICK_MIN_X)/((JOYSTICK_REST_LOW_X-JOYSTICK_MIN_X)/100));
			}
		}
		else
		{
			if (joystick_x > JOYSTICK_MAX_X)
			{
				return 100;
			}
			else
			{
				return (uint16_t)((joystick_x-JOYSTICK_REST_HIGH_X)/((JOYSTICK_MAX_X-JOYSTICK_REST_HIGH_X)/100));
			}
		}
	}
}

uint16_t calculate_joystick_y_percent(uint16_t joystick_y)
{
	if (joystick_y >= JOYSTICK_REST_LOW_Y && joystick_y <= JOYSTICK_REST_HIGH_Y)
	{
		return 0;
	}
	else
	{
		if (joystick_y < JOYSTICK_REST_LOW_Y)
		{
			if (joystick_y < JOYSTICK_MIN_Y)
			{
				return 100;
			}
			else
			{
				return (uint16_t)(100-(joystick_y-JOYSTICK_MIN_Y)/((JOYSTICK_REST_LOW_Y-JOYSTICK_MIN_Y)/100));
			}
		}
		else
		{
			if (joystick_y > JOYSTICK_MAX_Y)
			{
				return 100;
			}
			else
			{
				return (uint16_t)((joystick_y-JOYSTICK_REST_HIGH_Y)/((JOYSTICK_MAX_Y-JOYSTICK_REST_HIGH_Y)/100));
			}
		}
	}
}
