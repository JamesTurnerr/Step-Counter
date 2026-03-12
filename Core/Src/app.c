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
#include "task_buttons.h"
#include "task_blinky.h"

static uint16_t raw_adc[2];

#define TICK_FREQUENCY_HZ 1000
#define HZ_TO_TICKS(FREQUENCY_HZ) (TICK_FREQUENCY_HZ/FREQUENCY_HZ)


int app_main()
{
	toggleLedNextRun = HAL_GetTick() + TOGGLE_LED_PERIOD_TICKS;
	checkButtonsNextRun = HAL_GetTick() + CHECK_BUTTONS_PERIOD_TICKS;

	rgb_colour_on(RGB_GREEN);
	buttons_init();
	while(1)
	{
		//-- TASK SCHEDULER ----------------------------------------
		uint32_t ticks = HAL_GetTick();
		task_blinky(ticks);
		task_buttons(ticks);
		HAL_ADC_Start_DMA(&hadc1, (uint32_t*)raw_adc, 2);//movethis
		//----------------------------------------------------------
	}
}





void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{

}
