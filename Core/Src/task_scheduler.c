/*  Group 50
 *  James, Mark
 *
 *  TASK SCHEDULING MODULE
 *  last modified: 10/05
 *
 */


#include <stdint.h>
#include <math.h>

#include "read_imu.h"
#include "accelerometer_filter.h"
#include "task_buttons.h"
#include "task_display.h"
#include "progress_ring.h"
#include "joystick.h"
#include "menu.h"
#include "test_mode.h"
#include "uart_output.h"
#include "alert.h"
#include "progress_ring.h"

#define TICK_FREQUENCY_HZ 1000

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

#define TASK_PROGRESS_RING_FREQUENCY_HZ 4
#define TASK_PROGRESS_RING_PERIOD_TICKS (TICK_FREQUENCY_HZ/TASK_PROGRESS_RING_FREQUENCY_HZ)

static uint32_t taskButtonsNextRun = 0;
static uint32_t taskDisplayNextRun = 0;
static uint32_t uartOutputNextRun = 0;
static uint32_t testModeDoubleTapNextRun = 0;
static uint32_t taskBuzzerNextRun = 0;
static uint32_t accelerometerNextRun = 0;
static uint32_t taskProgressRingNextRun = 0;


struct fir_filter_data fir_filter_data_x = {{0}, 0};
struct fir_filter_data fir_filter_data_y = {{0}, 0};
struct fir_filter_data fir_filter_data_z = {{0}, 0};



void task_scheduler_update()
{
	uint32_t ticks = HAL_GetTick();

	if (ticks > taskButtonsNextRun)
	{
		execute_task_buttons(ticks);
		taskButtonsNextRun += TASK_BUTTONS_PERIOD_TICKS;
	}
	if (ticks > taskDisplayNextRun)
	{
		adc_update();
		menu_update(ticks);
		display_menu();
		taskDisplayNextRun += TASK_DISPLAY_PERIOD_TICKS;
	}
	if (ticks > testModeDoubleTapNextRun)
	{
		check_test_mode_double_tap();
		testModeDoubleTapNextRun += TEST_MODE_DOUBLE_TAP_PERIOD_TICKS;
	}

	if (ticks > taskBuzzerNextRun)
	{
		alert_handler(ticks);
		taskBuzzerNextRun += TASK_BUZZER_PERIOD_TICKS;
	}

	if (ticks > accelerometerNextRun)
	{
		int16_t acc_x = fir_filter(read_acc_x(), &fir_filter_data_x);
		int16_t acc_y = fir_filter(read_acc_y(), &fir_filter_data_y);
		int16_t acc_z = fir_filter(read_acc_z(), &fir_filter_data_z);
		usart_output_int16((int16_t)sqrt(acc_x * acc_x + acc_y * acc_y + acc_z * acc_z));
		accelerometerNextRun += ACCELEROMETER_PERIOD_TICKS;
	}
	if (ticks > taskProgressRingNextRun)
	{
		update_ring(ticks);
		taskProgressRingNextRun += TASK_PROGRESS_RING_PERIOD_TICKS;
	}

	// Inactive
	if (ticks > uartOutputNextRun)
	{
		//send_serial_debug_message();
		uartOutputNextRun += UART_OUTPUT_PERIOD_TICKS;
	}
}


void HAL_GPIO_EXTI_Rising_Callback(uint16_t GPIO_Pin)
{
	if (GPIO_Pin & GPIO_PIN_10)
	{
		uint16_t step_count = read_imu_step_count();
		if (step_count != 0)
		{
			set_imu_step_count(step_count);
		}
	}
}
