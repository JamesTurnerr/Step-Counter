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

static uint16_t raw_adc[2];
void update_joystick(void);
uint16_t get_joystick_x();
uint16_t get_joystick_y();


#endif /* INC_TASK_JOYSTICK_H_ */
