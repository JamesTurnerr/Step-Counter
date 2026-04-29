/*
 * app.c
 *
 *  Created on: 23/02/2026
 *      Author: jnt38
 */
#include "lcd_screen.h"
#include "task_buttons.h"
#include "task_blinky.h"
#include "task_display.h"
#include "uart_output.h"
#include "task_buzzer.h"
#include "test_mode.h"
#include "pwm.h"
#include "menu.h"
#include "buttons.h"
#include "read_acceleration.h"
#include "accelerometer_filter.h"
#include "steps.h"


#define TICK_FREQUENCY_HZ 1000
#define TASK_BLINKY_FREQUENCY_HZ 2
#define TASK_BLINKY_PERIOD_TICKS (TICK_FREQUENCY_HZ/TASK_BLINKY_FREQUENCY_HZ)
#define TASK_BUTTONS_FREQUENCY_HZ 67
#define TASK_BUTTONS_PERIOD_TICKS (TICK_FREQUENCY_HZ/TASK_BUTTONS_FREQUENCY_HZ)
#define TASK_DISPLAY_FREQUENCY_HZ 8
#define TASK_DISPLAY_PERIOD_TICKS (TICK_FREQUENCY_HZ/TASK_DISPLAY_FREQUENCY_HZ)
#define UART_OUTPUT_FREQUENCY_HZ 4
#define UART_OUTPUT_PERIOD_TICKS (TICK_FREQUENCY_HZ/UART_OUTPUT_FREQUENCY_HZ)
#define TEST_MODE_DOUBLE_TAP_FREQUENCY_HZ 45
#define TEST_MODE_DOUBLE_TAP_PERIOD_TICKS (TICK_FREQUENCY_HZ/TEST_MODE_DOUBLE_TAP_FREQUENCY_HZ)
#define TASK_BUZZER_FREQUENCY_HZ 20
#define TASK_BUZZER_PERIOD_TICKS (TICK_FREQUENCY_HZ/TASK_BUZZER_FREQUENCY_HZ)
#define ACCELEROMETER_FREQUENCY_HZ 100
#define ACCELEROMETER_PERIOD_TICKS (TICK_FREQUENCY_HZ/ACCELEROMETER_FREQUENCY_HZ)

static uint32_t taskBlinkyNextRun = 0;
static uint32_t taskButtonsNextRun = 0;
static uint32_t taskDisplayNextRun = 0;
static uint32_t uartOutputNextRun = 0;
static uint32_t testModeDoubleTapNextRun = 0;
static uint32_t taskBuzzerNextRun = 0;
static uint32_t accelerometerNextRun = 0;


int app_main()
{
	taskBlinkyNextRun = HAL_GetTick() + TASK_BLINKY_PERIOD_TICKS;
	taskButtonsNextRun = HAL_GetTick() + TASK_BUTTONS_PERIOD_TICKS;
	taskDisplayNextRun = HAL_GetTick() + TASK_DISPLAY_PERIOD_TICKS;
	uartOutputNextRun = HAL_GetTick() + UART_OUTPUT_PERIOD_TICKS;
	taskBuzzerNextRun = HAL_GetTick() + TASK_BUZZER_PERIOD_TICKS;
	accelerometerNextRun = HAL_GetTick() + ACCELEROMETER_PERIOD_TICKS;

	struct fir_filter_data fir_filter_data_x = {{0}, 0};
	struct fir_filter_data fir_filter_data_y = {{0}, 0};
	struct fir_filter_data fir_filter_data_z = {{0}, 0};

	HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_3);
	rgb_colour_on(RGB_GREEN);
	buttons_init();
	display_init();
	enable_accelerometer();


	while(1)
	{
		//-- TASK SCHEDULER ----------------------------------------
		uint32_t ticks = HAL_GetTick();

		if(ticks > taskBlinkyNextRun)
		{
			execute_task_blinky();
			taskBlinkyNextRun += TASK_BLINKY_PERIOD_TICKS;
		}
		if (ticks > taskButtonsNextRun)
		{
			execute_task_buttons(ticks);

			taskButtonsNextRun += TASK_BUTTONS_PERIOD_TICKS;
		}
		if (ticks > taskDisplayNextRun)
		{
			//display_joystick_coords();
			adc_update();                   // running the ADC update in this task also
			menu_update(ticks);
			display_menu();
			taskDisplayNextRun += TASK_DISPLAY_PERIOD_TICKS;
		}
		if (ticks > uartOutputNextRun)
		{
			//send_serial_debug_message();
			uartOutputNextRun += UART_OUTPUT_PERIOD_TICKS;
		}
		if (ticks > testModeDoubleTapNextRun)
		{
			check_test_mode_double_tap();
			testModeDoubleTapNextRun += TEST_MODE_DOUBLE_TAP_PERIOD_TICKS;
		}

		if (ticks > taskBuzzerNextRun)
		{
			buzzer_updates(ticks);
			taskBuzzerNextRun += TASK_BUZZER_PERIOD_TICKS;
		}

		if (ticks > accelerometerNextRun)
		{
			int16_t acc_x = fir_filter(read_acc_x(), &fir_filter_data_x);
			int16_t acc_y = fir_filter(read_acc_y(), &fir_filter_data_y);
			int16_t acc_z = fir_filter(read_acc_z(), &fir_filter_data_z);
			uint16_t step_count = read_step_count();
			//usart_output_int16((int16_t)sqrt(acc_x * acc_x + acc_y * acc_y + acc_z * acc_z));
			usart_output_uint16(step_count);
			accelerometerNextRun += ACCELEROMETER_PERIOD_TICKS;
		}

		//----------------------------------------------------------
	}
}

void HAL_GPIO_EXTI_Rising_Callback(uint16_t GPIO_Pin)
{
	if (GPIO_Pin & GPIO_PIN_10)
	{
		uint16_t step_count = read_step_count();
		if (step_count != 0)
		{
			set_step_count(step_count);
		}
	}
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{

}

