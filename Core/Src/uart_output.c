/*  Group 50
 *  James, Mark
 *
 *  UART OUTPUT MODULE
 *  last modified: 10/05
 *
 */

#include "uart_output.h"
#include "joystick.h"
#include "usart.h"

#include <stdbool.h>



bool serial_debugging = true;

int __io_putchar(int ch)
{
	HAL_UART_Transmit(&huart2, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
	return ch;
}

void toggle_serial_debugging(void)
{
	serial_debugging = !serial_debugging;
}

void send_serial_debug_message(void)
{
	if (serial_debugging)
	{
		char bufferX[20];
		char bufferY[20];
		snprintf(bufferX, sizeof(bufferX), "X: %d\r\n", get_joystick_x());
		snprintf(bufferY, sizeof(bufferY), "Y: %d\r\n", get_joystick_y());
		printf(bufferX);
		printf(bufferY);
	}
}

void usart_output_int16(int16_t value)
{
	char buffer[30];
	snprintf(buffer, sizeof(buffer), "%d\r\n", value);
	printf(buffer);
}


