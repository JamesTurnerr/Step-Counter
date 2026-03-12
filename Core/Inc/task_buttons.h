/*
 * task_buttons.h
 *
 *  Created on: 12/03/2026
 *      Author: james
 */

#ifndef INC_TASK_BUTTONS_H_
#define INC_TASK_BUTTONS_H_

#include "buttons.h"

#define TICK_FREQUENCY_HZ 1000
#define CHECK_BUTTONS_FREQUENCY_HZ 67
#define CHECK_BUTTONS_PERIOD_TICKS (TICK_FREQUENCY_HZ/CHECK_BUTTONS_FREQUENCY_HZ)
static uint32_t checkButtonsNextRun = 0;

void execute_task_buttons(void);
void task_buttons(uint32_t ticks);

#endif /* INC_TASK_BUTTONS_H_ */


