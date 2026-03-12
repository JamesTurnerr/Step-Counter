/*
 * task_display.h
 *
 *  Created on: 12/03/2026
 *      Author: james
 */

#ifndef INC_TASK_DISPLAY_H_
#define INC_TASK_DISPLAY_H_

#include "ssd1306.h"
#include "ssd1306_conf.h"
#include "ssd1306_fonts.h"
#include "task_joystick.h"
#include "usart.h"

#define TICK_FREQUENCY_HZ 1000
#define TASK_DISPLAY_FREQUENCY_HZ 4
#define TASK_DISPLAY_PERIOD_TICKS (TICK_FREQUENCY_HZ/TASK_DISPLAY_FREQUENCY_HZ)
static uint32_t taskDisplayNextRun = 0;

void display_init(void);
void task_display(void);
void display_joystick_coords(void);

#endif /* INC_TASK_DISPLAY_H_ */
