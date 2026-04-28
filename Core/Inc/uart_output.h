/*
 * uart_output.h
 *
 *  Created on: 13/03/2026
 *      Author: james
 */

#ifndef INC_UART_OUTPUT_H_
#define INC_UART_OUTPUT_H_

#include <joystick.h>
#include <stdio.h>
#include "usart.h"
#include <stdbool.h>

int __io_putchar(int ch);
void toggle_serial_debugging(void);
void send_serial_debug_message(void);
void usart_output_uint16(int16_t value);
void usart_output_uint16nl(int16_t value);

#endif /* INC_UART_OUTPUT_H_ */
