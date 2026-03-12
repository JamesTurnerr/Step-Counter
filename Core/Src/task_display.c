/*
 * task_display.c
 *
 *  Created on: 12/03/2026
 *      Author: james
 */
#include "task_display.h"

void display_init(void)
{
	ssd1306_Init();
	ssd1306_SetCursor(0, 0);
	ssd1306_WriteString("Hello world!", Font_7x10, White);
}

void display_joystick_coords(void)
{
	ssd1306_Fill(Black);
	ssd1306_SetCursor(0, 12);
	char buf[20];
	snprintf(buf, sizeof(buf), "X: %d\r\n", get_joystick_x());
	HAL_UART_Transmit(&huart2, (uint8_t*)buf, strlen(buf), HAL_MAX_DELAY);
	ssd1306_WriteString(buf, Font_7x10, White);
	ssd1306_SetCursor(0, 24);
	snprintf(buf, sizeof(buf), "Y: %d\r\n", get_joystick_y());
	HAL_UART_Transmit(&huart2, (uint8_t*)buf, strlen(buf), HAL_MAX_DELAY);
	ssd1306_WriteString(buf, Font_7x10, White);
	ssd1306_UpdateScreen();
}

void task_display(void)
{
	ssd1306_UpdateScreen();
}
