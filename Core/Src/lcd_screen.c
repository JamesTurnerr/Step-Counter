/*
 * lcd_screen.c
 *
 *  Created on: 16/04/2026
 *      Author: markw
 */


#include <stdlib.h>
#include <string.h>

#include "lcd_screen.h"
#include "joystick.h"
#include "steps.h"
#include "test_mode.h"
#include "menu.h"
#include "goal.h"


uint8_t currentLine = 0;

void display_joystick_x(void);
void display_joystick_y(void);
static void print_screen(void);


char buffer[30];

void display_init(void)
{
	ssd1306_Init();
}


// not used currently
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
	ssd1306_SetCursor(0, currentLine*12);
	snprintf(buffer, sizeof(buffer), "%d%% %s\r\n", calculate_joystick_x_percent(), get_joystick_x_direction());
	ssd1306_WriteString(buffer, Font_7x10, White);
	currentLine++;
}
void display_joystick_y(void)
{
	ssd1306_SetCursor(0, currentLine*12);
	snprintf(buffer, sizeof(buffer), "%d%% %s\r\n", calculate_joystick_y_percent(), get_joystick_y_direction());
	ssd1306_WriteString(buffer, Font_7x10, White);
	currentLine++;
}

void display_current_steps(void)
{

	ssd1306_Fill(Black);
	ssd1306_SetCursor(0, 0);
	switch(get_current_steps_state_state())
	{
	case NUMBER_STEPS:
		snprintf(buffer, sizeof(buffer), "Current Steps:\r\n");
		ssd1306_WriteString(buffer, Font_7x10, White);
		ssd1306_SetCursor(0, 12);
		snprintf(buffer, sizeof(buffer), "%d\r\n", get_step_count());
		ssd1306_WriteString(buffer, Font_7x10, White);
		break;
	case PERCENT_STEPS:
		snprintf(buffer, sizeof(buffer), "Goal Completion:\r\n");
		ssd1306_WriteString(buffer, Font_7x10, White);
		ssd1306_SetCursor(0, 12);

		uint32_t percentage = get_step_count()*100;
		percentage /= get_goal_count();
		if (percentage > 100) {
			percentage = 100;
		}
		snprintf(buffer, sizeof(buffer), "%u%%\r\n", (uint16_t)percentage);
		ssd1306_WriteString(buffer, Font_7x10, White);
		break;
	}

	print_screen();
}

void display_goal_progress(void)
{

	ssd1306_Fill(Black);
	ssd1306_SetCursor(0, 0);
	snprintf(buffer, sizeof(buffer), "Goal Progress:");
	ssd1306_WriteString(buffer, Font_7x10, White);
	ssd1306_SetCursor(0, 12);
	snprintf(buffer, sizeof(buffer), "%d/%d", get_step_count(), get_goal_count());
	ssd1306_WriteString(buffer, Font_7x10, White);
	print_screen();
}


void display_setting_goal(void)
{
	// use getters from goal.c
	ssd1306_Fill(Black);
	ssd1306_SetCursor(0, 0);
	strcpy(buffer, "Set New Goal:");
	ssd1306_WriteString(buffer, Font_7x10, White);
	ssd1306_SetCursor(0, 12);
	snprintf(buffer, sizeof(buffer), "%d Confirm?", convert_pot_to_goal());
	ssd1306_WriteString(buffer, Font_7x10, White);
	print_screen();

}



void display_distance_travelled(void)
{

	ssd1306_Fill(Black);
	ssd1306_SetCursor(0, 0);
	switch (get_distance_travelled_state_state())
	{
	case DISTANCE_KILOMETERS:
		strcpy(buffer, "Distance Traveled:");
		ssd1306_WriteString(buffer, Font_7x10, White);
		ssd1306_SetCursor(0, 12);
		snprintf(buffer, sizeof(buffer), "%s Km", get_distance_km(6));
		ssd1306_WriteString(buffer, Font_7x10, White);
		break;

	case DISTANCE_YARDS:
		snprintf(buffer, sizeof(buffer), "Distance Traveled:");
		ssd1306_WriteString(buffer, Font_7x10, White);
		ssd1306_SetCursor(0, 12);
		snprintf(buffer, sizeof(buffer), "%s yards", get_distance_yards(3));
		ssd1306_WriteString(buffer, Font_7x10, White);
		break;


	}
	print_screen();
}

static void print_screen(void)
{

	if (is_in_test_mode() == 1)
	{
		ssd1306_SetCursor(0, 45);
		strcpy(buffer, "[TEST]");
		ssd1306_WriteString(buffer, Font_7x10, White);

	}

	ssd1306_UpdateScreen();



}


