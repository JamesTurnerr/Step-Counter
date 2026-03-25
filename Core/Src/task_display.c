/*
 * task_display.c
 *
 *  Created on: 12/03/2026
 *      Author: james
 */
#include "task_display.h"
#include "steps.h"
#include "menu.h"

uint8_t currentLine = 0;

void display_joystick_x(void);
void display_joystick_y(void);

void display_init(void)
{
	ssd1306_Init();
}

void display_joystick_coords(void)
{
	ssd1306_Fill(Black);
	currentLine = 0;
	display_joystick_x();
	display_joystick_y();
	ssd1306_UpdateScreen();
}

void display_joystick_x(void)
{
	char buffer[20];
	ssd1306_SetCursor(0, currentLine*12);
	snprintf(buffer, sizeof(buffer), "%d%% %s\r\n", calculate_joystick_x_percent(), get_joystick_x_direction());
	ssd1306_WriteString(buffer, Font_7x10, White);
	currentLine++;
}
void display_joystick_y(void)
{
	char buffer[20];
	ssd1306_SetCursor(0, currentLine*12);
	snprintf(buffer, sizeof(buffer), "%d%% %s\r\n", calculate_joystick_y_percent(), get_joystick_y_direction());
	ssd1306_WriteString(buffer, Font_7x10, White);
	currentLine++;
}


void display_menu(void)
{
	switch (get_current_menu())
	{
	case CURRENT_STEPS:
		display_current_steps();
		break;
	case GOAL_PROGRESS:
		display_goal_progress();
		break;
	case DISTANCE_TRAVELLED:
		display_distance_travelled();
		break;
	}
}

void display_current_steps(void)
{
	char buffer[20];
	ssd1306_Fill(Black);
	ssd1306_SetCursor(0, 0);
	snprintf(buffer, sizeof(buffer), "Current Steps:\r\n");
	ssd1306_WriteString(buffer, Font_7x10, White);
	ssd1306_SetCursor(0, 12);
	snprintf(buffer, sizeof(buffer), "%d\r\n", get_step_count());
	ssd1306_WriteString(buffer, Font_7x10, White);
	ssd1306_UpdateScreen();
}

void display_goal_progress(void)
{
	char buffer[20];
	ssd1306_Fill(Black);
	ssd1306_SetCursor(0, 0);
	snprintf(buffer, sizeof(buffer), "Goal Progress:\r\n");
	ssd1306_WriteString(buffer, Font_7x10, White);
	ssd1306_SetCursor(0, 12);
	snprintf(buffer, sizeof(buffer), "%d/%d\r\n", get_step_count(), get_goal_count());
	ssd1306_WriteString(buffer, Font_7x10, White);
	ssd1306_UpdateScreen();
}

void display_distance_travelled(void)
{
	char buffer[20];
	ssd1306_Fill(Black);
	ssd1306_SetCursor(0, 0);
	snprintf(buffer, sizeof(buffer), "Distance Traveled:\r\n");
	ssd1306_WriteString(buffer, Font_7x10, White);
	ssd1306_SetCursor(0, 12);
	snprintf(buffer, sizeof(buffer), "%d\r\n", get_step_count());
	ssd1306_WriteString(buffer, Font_7x10, White);
	ssd1306_UpdateScreen();
}
