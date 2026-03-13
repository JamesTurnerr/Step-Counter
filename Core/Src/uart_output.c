/*
 * uart_output.c
 *
 *  Created on: 13/03/2026
 *      Author: james
 */

#include "uart_output.h"

int __io_putchar(int ch)
{
	HAL_UART_Transmit(&huart2, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
	return ch;

}
