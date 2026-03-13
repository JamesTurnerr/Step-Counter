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
	char buf1[20];
	char buf2[20];
	snprintf(buf1, sizeof(buf1), "%d %s\r\n", calculate_joystick_x_percent(get_joystick_x()), get_joystick_x_direction());
	ssd1306_WriteString(buf1, Font_7x10, White);
	ssd1306_SetCursor(0, 24);
	snprintf(buf2, sizeof(buf2), "%d %s\r\n", calculate_joystick_y_percent(get_joystick_y()), get_joystick_y_direction());
	ssd1306_WriteString(buf2, Font_7x10, White);

	if (serial_debugging)
	{
		char buffer1[20];
		char buffer2[20];
		snprintf(buffer1, sizeof(buffer1), "X: %d\r\n", get_joystick_x());
		snprintf(buffer2, sizeof(buffer2), "Y: %d\r\n", get_joystick_y());
		printf(buffer1);
		printf(buffer2);
	}

	ssd1306_UpdateScreen();
}

void task_display(void)
{
	ssd1306_UpdateScreen();
}

void toggle_serial_debugging(void)
{
	serial_debugging = !serial_debugging;
}

//#define JOYSTICK_MIN_X 340
//#define JOYSTICK_REST_LOW_X 2050
//#define JOYSTICK_REST_HIGHT_X 2200
//#define JOYSTICK_MAX_X 3950

