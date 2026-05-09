/*
 * lcd_screen.c
 *
 *  Created on: 16/04/2026
 *      Author: markw
 */


#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "lcd_screen.h"
#include "joystick.h"
#include "steps.h"
#include "test_mode.h"
#include "menu.h"
#include "goal.h"
#include "alert.h"

#include "ssd1306.h"
#include "ssd1306_conf.h"
#include "ssd1306_fonts.h"


// forward declaration
static void print_tokens(void);
static uint8_t currentLine = 0;
static char buffer[30];


void display_init(void)
{
	ssd1306_Init();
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

	switch(get_current_steps_state())
	{
	case NUMBER_STEPS:

		if (get_alert())
		{
			snprintf(buffer, sizeof(buffer), "GOAL COMPLETE");
			ssd1306_WriteString(buffer, Font_7x10, White);
			ssd1306_SetCursor(0, 12);
			snprintf(buffer, sizeof(buffer), "Steps: %d", get_step_count());
			ssd1306_WriteString(buffer, Font_7x10, White);
			ssd1306_UpdateScreen();

		} else {

			snprintf(buffer, sizeof(buffer), "Current Steps:");
			ssd1306_WriteString(buffer, Font_7x10, White);
			ssd1306_SetCursor(0, 12);
			snprintf(buffer, sizeof(buffer), "%d", get_step_count());
			ssd1306_WriteString(buffer, Font_7x10, White);
			print_tokens();
		}
		break;

	case PERCENT_STEPS:
		snprintf(buffer, sizeof(buffer), "Goal Completion:");
		ssd1306_WriteString(buffer, Font_7x10, White);
		ssd1306_SetCursor(0, 12);

		uint32_t percentage = get_step_count()*100;
		percentage /= get_goal_count();
		if (percentage > 100)
		{
			percentage = 100;
		}

		snprintf(buffer, sizeof(buffer), "%u%%", (uint16_t)percentage);
		ssd1306_WriteString(buffer, Font_7x10, White);
		print_tokens();
	}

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
	print_tokens();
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
	print_tokens();
}

void display_distance_travelled(void)
{
	ssd1306_Fill(Black);
	ssd1306_SetCursor(0, 0);
	switch (get_distance_travelled_state())
	{
	case DISTANCE_KILOMETERS:
		strcpy(buffer, "Distance Traveled:");
		ssd1306_WriteString(buffer, Font_7x10, White);
		ssd1306_SetCursor(0, 12);
		snprintf(buffer, sizeof(buffer), "%s Km", get_distance_km(5));
		ssd1306_WriteString(buffer, Font_7x10, White);
		break;

	case DISTANCE_YARDS:
		snprintf(buffer, sizeof(buffer), "Distance Traveled:");
		ssd1306_WriteString(buffer, Font_7x10, White);
		ssd1306_SetCursor(0, 12);
		snprintf(buffer, sizeof(buffer), "%s yards", get_distance_yards(5));
		ssd1306_WriteString(buffer, Font_7x10, White);
		break;
	}
	print_tokens();
}


// Internal

static void print_tokens(void)
{
	if (get_goal_complete())
	{
		ssd1306_SetCursor(14, 40);
		strcpy(buffer, "DONE ");
		ssd1306_WriteString(buffer, Font_7x10, White);

		if (is_in_test_mode())
		{
			ssd1306_SetCursor(49, 40);
			strcpy(buffer, " | [TEST]");
			ssd1306_WriteString(buffer, Font_7x10, White);
		}

	} else {

		if (is_in_test_mode())
		{
		ssd1306_SetCursor(70, 40);
		strcpy(buffer, "[TEST]");
		ssd1306_WriteString(buffer, Font_7x10, White);
		}
	}
	ssd1306_UpdateScreen();

}


// Not Used, But External
void display_joystick_coords(void)
{
	ssd1306_Fill(Black);
	currentLine = 0;
	display_joystick_x();
	display_joystick_y();
	ssd1306_UpdateScreen();
}

