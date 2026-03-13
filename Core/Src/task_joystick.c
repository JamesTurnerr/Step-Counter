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

char* get_joystick_x_direction()
{
	switch(joystick_x_dir)
	{
	case JOYSTICK_LEFT:
		return "Left";
		break;
	case JOYSTICK_RIGHT:
		return "Right";
		break;
	case JOYSTICK_UP:
		return "Up";
		break;
	case JOYSTICK_DOWN:
		return "Down";
		break;
	case JOYSTICK_REST:
		return "Rest";
		break;
	}
}

char* get_joystick_y_direction()
{
	switch(joystick_y_dir)
	{
	case JOYSTICK_LEFT:
		return "Left";
		break;
	case JOYSTICK_RIGHT:
		return "Right";
		break;
	case JOYSTICK_UP:
		return "Up";
		break;
	case JOYSTICK_DOWN:
		return "Down";
		break;
	case JOYSTICK_REST:
		return "Rest";
		break;
	}
}

uint16_t calculate_joystick_x_percent(uint16_t joystick_x)
{
	if (joystick_x >= JOYSTICK_REST_LOW_X && joystick_x <= JOYSTICK_REST_HIGH_X)
	{
		joystick_x_dir = JOYSTICK_REST;
		return 0;
	}
	else
	{
		uint16_t joystick_percent = 100;
		if (joystick_x < JOYSTICK_REST_LOW_X)
		{
			joystick_x_dir = JOYSTICK_RIGHT;
			if (joystick_x < JOYSTICK_MIN_X)
			{
				return 100;
			}
			else
			{
				joystick_percent = (uint16_t)(100-(joystick_x-JOYSTICK_MIN_X)/((JOYSTICK_REST_LOW_X-JOYSTICK_MIN_X)/100));
				if (joystick_percent == 0)
				{
					joystick_x_dir = JOYSTICK_REST;//prevent false joystick direction change due to rounding
				}
				return joystick_percent;
			}
		}
		else
		{
			joystick_x_dir = JOYSTICK_LEFT;
			if (joystick_x > JOYSTICK_MAX_X)
			{
				return 100;
			}
			else
			{
				joystick_percent = (uint16_t)((joystick_x-JOYSTICK_REST_HIGH_X)/((JOYSTICK_MAX_X-JOYSTICK_REST_HIGH_X)/100));
				if (joystick_percent == 0)
				{
					joystick_x_dir = JOYSTICK_REST;
				}
				return joystick_percent;
			}
		}
	}
}

uint16_t calculate_joystick_y_percent(uint16_t joystick_y)
{
	if (joystick_y >= JOYSTICK_REST_LOW_Y && joystick_y <= JOYSTICK_REST_HIGH_Y)
	{
		joystick_y_dir = JOYSTICK_REST;
		return 0;
	}
	else
	{
		uint16_t joystick_percent = 100;
		if (joystick_y < JOYSTICK_REST_LOW_Y)
		{
			joystick_y_dir = JOYSTICK_UP;
			if (joystick_y < JOYSTICK_MIN_Y)
			{
				return joystick_percent;
			}
			else
			{
				joystick_percent = (uint16_t)(100-(joystick_y-JOYSTICK_MIN_Y)/((JOYSTICK_REST_LOW_Y-JOYSTICK_MIN_Y)/100));
				if (joystick_percent == 0)
				{
					joystick_y_dir = JOYSTICK_REST;//prevent false joystick direction change due to rounding
				}
				return joystick_percent;
			}
		}
		else
		{
			joystick_y_dir = JOYSTICK_DOWN;
			if (joystick_y > JOYSTICK_MAX_Y)
			{
				return joystick_percent;
			}
			else
			{
				joystick_percent = (uint16_t)((joystick_y-JOYSTICK_REST_HIGH_Y)/((JOYSTICK_MAX_Y-JOYSTICK_REST_HIGH_Y)/100));
				if (joystick_percent == 0)
				{
					joystick_y_dir = JOYSTICK_REST;
				}
				return joystick_percent;
			}
		}
	}
}
