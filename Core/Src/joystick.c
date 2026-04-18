/*
 * task_joystick.c
 *
 *  Created on: 12/03/2026
 *      Author: james
 */

#include "joystick.h"
#include <stdbool.h>

uint16_t raw_adc[3];
joystick_direction joystick_x_dir = JOYSTICK_REST;
joystick_direction joystick_y_dir = JOYSTICK_REST;


void adc_update(void)
{
	HAL_ADC_Start_DMA(&hadc1, (uint32_t*)raw_adc, 3);  // update the 3 ADC readings
}

// getter functions

uint16_t get_joystick_x()
{
	return raw_adc[2];
}
uint16_t get_joystick_y()
{
	return raw_adc[1];
}
uint16_t get_pot()
{
	return raw_adc[0];
}
joystick_direction get_joystick_x_direction_enum(void)
{
	return joystick_x_dir;
}
joystick_direction get_joystick_y_direction_enum(void)
{
	return joystick_y_dir;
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
	default:
		return "Rest";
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
	default:
		return "Rest";
	}
}

uint16_t calculate_joystick_x_percent()
{
	int16_t joystickX = get_joystick_x();
	if (joystickX >= JOYSTICK_REST_LOW_X && joystickX <= JOYSTICK_REST_HIGH_X)
	{
		joystick_x_dir = JOYSTICK_REST;
		return 0;
	}
	else
	{
		uint16_t joystick_percent = 100;
		if (joystickX < JOYSTICK_REST_LOW_X)
		{
			joystick_x_dir = JOYSTICK_RIGHT;
			if (joystickX < JOYSTICK_MIN_X)
			{
				return 100;
			}
			else
			{
				joystick_percent = (uint16_t)(100-(joystickX-JOYSTICK_MIN_X)/((JOYSTICK_REST_LOW_X-JOYSTICK_MIN_X)/100));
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
			if (joystickX > JOYSTICK_MAX_X)
			{
				return 100;
			}
			else
			{
				joystick_percent = (uint16_t)((joystickX-JOYSTICK_REST_HIGH_X)/((JOYSTICK_MAX_X-JOYSTICK_REST_HIGH_X)/100));
				if (joystick_percent == 0)
				{
					joystick_x_dir = JOYSTICK_REST;
				}
				return joystick_percent;
			}
		}
	}
}

uint16_t calculate_joystick_y_percent()
{
	int16_t joystickY = get_joystick_y();
	if (joystickY >= JOYSTICK_REST_LOW_Y && joystickY <= JOYSTICK_REST_HIGH_Y)
	{
		joystick_y_dir = JOYSTICK_REST;
		return 0;
	}
	else
	{
		uint16_t joystick_percent = 100;
		if (joystickY < JOYSTICK_REST_LOW_Y)
		{
			joystick_y_dir = JOYSTICK_UP;
			if (joystickY < JOYSTICK_MIN_Y)
			{
				return joystick_percent;
			}
			else
			{
				joystick_percent = (uint16_t)(100-(joystickY-JOYSTICK_MIN_Y)/((JOYSTICK_REST_LOW_Y-JOYSTICK_MIN_Y)/100));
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
			if (joystickY > JOYSTICK_MAX_Y)
			{
				return joystick_percent;
			}
			else
			{
				joystick_percent = (uint16_t)((joystickY-JOYSTICK_REST_HIGH_Y)/((JOYSTICK_MAX_Y-JOYSTICK_REST_HIGH_Y)/100));
				if (joystick_percent == 0)
				{
					joystick_y_dir = JOYSTICK_REST;
				}
				return joystick_percent;
			}
		}
	}
}



