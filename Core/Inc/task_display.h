/*
 * task_display.h
 *
 *  Created on: 12/03/2026
 *      Author: james
 */

#ifndef INC_TASK_DISPLAY_H_
#define INC_TASK_DISPLAY_H_

#include <stdio.h>
#include <stdbool.h>
#include "ssd1306.h"
#include "ssd1306_conf.h"
#include "ssd1306_fonts.h"
#include "task_joystick.h"
#include "uart_output.h"

#define TICK_FREQUENCY_HZ 1000
#define TASK_DISPLAY_FREQUENCY_HZ 4
#define TASK_DISPLAY_PERIOD_TICKS (TICK_FREQUENCY_HZ/TASK_DISPLAY_FREQUENCY_HZ)
static uint32_t taskDisplayNextRun = 0;
static bool serial_debugging = true;

void display_init(void);
void task_display(void);
void display_joystick_coords(void);
void toggle_serial_debugging(void);


#endif /* INC_TASK_DISPLAY_H_ */
