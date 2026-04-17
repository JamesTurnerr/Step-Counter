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



void register_activity(uint32_t);
void buzzer_updates(uint32_t);



#endif /* INC_TASK_BUZZER_H_ */
