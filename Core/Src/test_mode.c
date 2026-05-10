/*  Group 50
 *  James, Mark
 *
 *  TEST MODE MODULE
 *  last modified: 09/05
 *
 */


#include <stdbool.h>

#include "test_mode.h"
#include "task_buttons.h"

#define TEST_MODE_BUTTON_TIMEOUT 10
static bool test_mode_active = 0;//0 if not in test mode, 1 if in test mode
uint32_t test_mode_button_timer = 0;//Current time since test mode button (SW2) has been pressed
uint32_t test_mode_button_pressed_once = 0;

void toggle_test_mode(void);

void check_test_mode_double_tap(void)
{
	if (test_mode_button_timer < TEST_MODE_BUTTON_TIMEOUT)
	{
		test_mode_button_timer++;
	}
	else
	{
		test_mode_button_pressed_once = 0;
	}
}

bool is_in_test_mode(void)
{
	return test_mode_active;
}

void test_mode_button_pressed(void)
{
	test_mode_button_timer = 0;
	if (test_mode_button_pressed_once == 1)
	{
		toggle_test_mode();
		test_mode_button_pressed_once = 0;
	}
	else
	{
		test_mode_button_pressed_once = 1;
	}
}

void toggle_test_mode(void)
{
	//add a check to make sure not in setGoalSate eg.
	// if (setGoalSate != 1) {
	if (!test_mode_active)
	{
		test_mode_active = true;
	}
	else
	{
		test_mode_active = false;
	}
}
