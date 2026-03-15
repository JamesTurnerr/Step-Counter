/*
 * task_blinky.h
 *
 *  Created on: 12/03/2026
 *      Author: james
 */

#ifndef INC_TASK_BLINKY_H_
#define INC_TASK_BLINKY_H_

#include "rgb.h"
#include "gpio.h"

#define TICK_FREQUENCY_HZ 1000
#define TASK_BLINKY_FREQUENCY_HZ 2
#define TASK_BLINKY_PERIOD_TICKS (TICK_FREQUENCY_HZ/TASK_BLINKY_FREQUENCY_HZ)

void execute_task_blinky(void);

#endif /* INC_TASK_BLINKY_H_ */


