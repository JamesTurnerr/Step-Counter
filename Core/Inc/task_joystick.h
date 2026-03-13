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

#define JOYSTICK_MIN_X 340
#define JOYSTICK_REST_LOW_X 2050
#define JOYSTICK_REST_HIGH_X 2200
#define JOYSTICK_MAX_X 3910

#define JOYSTICK_MIN_Y 255
#define JOYSTICK_REST_LOW_Y 2170
#define JOYSTICK_REST_HIGH_Y 2280
#define JOYSTICK_MAX_Y 4090

static uint16_t raw_adc[2];
void update_joystick(void);
uint16_t get_joystick_x();
uint16_t get_joystick_y();
uint16_t calculate_joystick_x_percent(uint16_t joystick_x);
uint16_t calculate_joystick_y_percent(uint16_t joystick_y);


#endif /* INC_TASK_JOYSTICK_H_ */
