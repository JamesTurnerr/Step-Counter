/*
 * app.c
 *
 *  Created on: 23/02/2026
 *      Author: jnt38
 */
#include "gpio.h"
#include "rgb.h"
#include "buttons.h"
#include "adc.h"

static uint16_t raw_adc[2];

#define TICK_FREQUENCY_HZ 1000
#define HZ_TO_TICKS(FREQUENCY_HZ) (TICK_FREQUENCY_HZ/FREQUENCY_HZ)

#define TASK_ONE_FREQUENCY_HZ 2
#define TASK_TWO_FREQUENCY_HZ 67

#define TASK_ONE_PERIOD_TICKS (TICK_FREQUENCY_HZ/TASK_ONE_FREQUENCY_HZ)
#define TASK_TWO_PERIOD_TICKS (TICK_FREQUENCY_HZ/TASK_TWO_FREQUENCY_HZ)

static uint32_t taskOneNextRun = 0;
static uint32_t taskTwoNextRun = 0;

void task_one_execute(void);
void task_two_execute(void);



app_main()
{
	taskOneNextRun = HAL_GetTick() + TASK_ONE_PERIOD_TICKS;
	taskTwoNextRun = HAL_GetTick() + TASK_TWO_PERIOD_TICKS;

	rgb_colour_on(RGB_GREEN);
	buttons_init();
	while(1)
	{
		uint32_t ticks = HAL_GetTick();
		if(ticks > taskOneNextRun)
		{
			task_one_execute();
			taskOneNextRun += TASK_ONE_PERIOD_TICKS;
		}

		if (ticks > taskTwoNextRun)
		{
			task_two_execute();
			HAL_ADC_Start_DMA(&hadc1, (uint32_t*)raw_adc, 2);
			taskTwoNextRun += TASK_TWO_PERIOD_TICKS;
		}

	}
}

void task_one_execute(void)
{
	HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
}

void task_two_execute(void)
{
	buttons_update();
	enum butNames start = UP;

	for (int i = 0; i < NUM_BUTTONS; i++)
	{
		if (buttons_checkButton(start + i) == PUSHED)
		{
			rgb_led_toggle(i);
		}
	}
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{

}
