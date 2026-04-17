/*
 * haptic_feedback.h
 *
 *  Created on: 26/03/2026
 *      Author: james
 */

#ifndef INC_TASK_BUZZER_H_
#define INC_TASK_BUZZER_H_

#include "gpio.h"



typedef enum
{

	OFF = 0,
	ON,
    REST

} buzzerState_t;


void wait_for_ack(void);
void toggle_haptic_feedback(void);
void turn_on_haptic_feedback(void);
void turn_off_haptic_feedback(void);

#endif /* INC_TASK_BUZZER_H_ */
