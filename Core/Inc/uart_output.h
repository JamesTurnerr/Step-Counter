/*
 * uart_output.h
 *
 *  Created on: 13/03/2026
 *      Author: james
 */

#ifndef INC_UART_OUTPUT_H_
#define INC_UART_OUTPUT_H_

#include <stdio.h>
#include "usart.h"
#include <stdbool.h>
#include "task_joystick.h"

#define TICK_FREQUENCY_HZ 1000
#define UART_OUTPUT_FREQUENCY_HZ 4
#define UART_OUTPUT_PERIOD_TICKS (TICK_FREQUENCY_HZ/UART_OUTPUT_FREQUENCY_HZ)

int __io_putchar(int ch);
void toggle_serial_debugging(void);
void send_serial_debug_message(void);

#endif /* INC_UART_OUTPUT_H_ */
