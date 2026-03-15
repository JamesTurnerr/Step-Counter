/*
 * task_buttons.h
 *
 *  Created on: 12/03/2026
 *      Author: james
 */

#ifndef INC_TASK_BUTTONS_H_
#define INC_TASK_BUTTONS_H_

#include "buttons.h"
#include "pwm.h"
#include "task_display.h"
#include "uart_output.h"
#include "rgb.h"

#define TICK_FREQUENCY_HZ 1000
#define TASK_BUTTONS_FREQUENCY_HZ 67
#define TASK_BUTTONS_PERIOD_TICKS (TICK_FREQUENCY_HZ/TASK_BUTTONS_FREQUENCY_HZ)


void execute_task_buttons(void);

#endif /* INC_TASK_BUTTONS_H_ */


