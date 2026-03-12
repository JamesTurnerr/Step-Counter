/*
 * task_blinky.h
 *
 *  Created on: 12/03/2026
 *      Author: james
 */

#ifndef INC_TASK_BLINKY_H_
#define INC_TASK_BLINKY_H_

#include "rgb.h"
#include <stdint.h>

#define TICK_FREQUENCY_HZ 1000
#define TOGGLE_LED_FREQUENCY_HZ 2
#define TOGGLE_LED_PERIOD_TICKS (TICK_FREQUENCY_HZ/TOGGLE_LED_FREQUENCY_HZ)
static uint32_t toggleLedNextRun = 0;

void task_blinky(uint32_t ticks);
void execute_task_blinky(void);

#endif /* INC_TASK_BLINKY_H_ */


