/*
 * task_joystick.h
 *
 *  Created on: 12/03/2026
 *      Author: james
 */

#ifndef INC_TASK_JOYSTICK_H_
#define INC_TASK_JOYSTICK_H_

#include <stdint.h>
#include "adc.h"

typedef enum
{
	JOYSTICK_LEFT = 0,
	JOYSTICK_RIGHT,
	JOYSTICK_UP,
	JOYSTICK_DOWN,
	JOYSTICK_REST
} joystick_direction;

#define JOYSTICK_MIN_X 340
#define JOYSTICK_REST_LOW_X 2050
#define JOYSTICK_REST_HIGH_X 2200
#define JOYSTICK_MAX_X 3910

#define JOYSTICK_MIN_Y 255
#define JOYSTICK_REST_LOW_Y 2155
#define JOYSTICK_REST_HIGH_Y 2290
#define JOYSTICK_MAX_Y 4090

static uint16_t raw_adc[2];
static joystick_direction joystick_x_dir = JOYSTICK_REST;
static joystick_direction joystick_y_dir = JOYSTICK_REST;

void update_joystick(void);
uint16_t get_joystick_x();
uint16_t get_joystick_y();
char* get_joystick_x_direction();
char* get_joystick_y_direction();
uint16_t calculate_joystick_x_percent(uint16_t joystick_x);
uint16_t calculate_joystick_y_percent(uint16_t joystick_y);


#endif /* INC_TASK_JOYSTICK_H_ */
