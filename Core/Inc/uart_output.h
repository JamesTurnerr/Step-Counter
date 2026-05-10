/*  Group 50
 *  James, Mark
 *
 *  UART SERIAL DEBUG MODULE
 *  last modified: 10/05
 *
 */


#include <stdio.h>
#include <stdint.h>

#ifndef INC_UART_OUTPUT_H_
#define INC_UART_OUTPUT_H_

int __io_putchar(int ch);
void toggle_serial_debugging(void);
void send_serial_debug_message(void);
void usart_output_int16(int16_t value);


#endif /* INC_UART_OUTPUT_H_ */
