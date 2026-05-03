/*
 * app.c
 *
 *  Created on: 23/02/2026
 *      Author: jnt38
 */
#include "pwm.h"
#include "menu.h"
#include "lcd_screen.h"
#include "buttons.h"
#include "gpio.h"
#include "steps.h"
#include "read_acceleration.h"
#include "rgb.h"
#include "task_scheduler.h"
#include "read_acceleration.h"

int app_main()
{
	HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_3);
	rgb_colour_on(RGB_GREEN);
	buttons_init();
	display_init();
	enable_accelerometer();
	task_scheduler_init();

	while(1)
	{
		task_scheduler_update();
	}
}

void HAL_GPIO_EXTI_Rising_Callback(uint16_t GPIO_Pin)
{
	if (GPIO_Pin & GPIO_PIN_10)
	{
		uint16_t step_count = read_step_count();
		if (step_count != 0)
		{
			set_imu_step_count(step_count);
		}
	}
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{

}

