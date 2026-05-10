/*  Group 50
 *  James, Mark
 *
 *  PROGRESS RING MODULE
 *  last modified: 10/05
 *
 */

#include <stdint.h>
#include <stdbool.h>

#include "progress_ring.h"
#include "rgb.h"
#include "goal.h"
#include "pwm.h"

#define FLASH_PERIOD 5000   // 5 second flash period for a new sector completion

static led_state_t led_states[RGB_NUM_LEDS] = {RGB_OFF};
static bool pwm_active = true;     // for toggling the single PWM LED.
static uint8_t active_duty;


//Forward Declaration
static void adjust_leds(void);
static void toggle_led(rgb_led_t);

// Ring Lights Task

void update_ring(uint32_t ticks)
{
	static uint32_t timestamps[4];
    rgb_led_t led = RGB_RIGHT;
	uint8_t goal_percentage = get_goal_percentage();
	bool setting = true;
	uint8_t duty;

	while (setting) {
		duty = goal_percentage * 4;
		if (goal_percentage >= 25)
		{
			if (led_states[led] == RGB_OFF) {
				led_states[led] = RGB_FLASHING;
				pwm_active = true;               // define in case LED is DS3
				if (led > 0) {
					led_states[led - 1] = RGB_ON;
				}
				timestamps[led] = ticks + FLASH_PERIOD;

			} else {
				if (ticks > timestamps[led])
				{
					led_states[led] = RGB_ON;
				}
			}

			goal_percentage = goal_percentage - 25;

		} else {
			led_states[led] = RGB_OFF;
		}

		if (led == RGB_UP) {
			setting = false;
			active_duty = duty;
		} else {

		    led++;
		}
	}
	adjust_leds();
}


// Internals

static void adjust_leds(void)  // parameters are all statically accessed.
{
	for (rgb_led_t led = RGB_RIGHT; led < RGB_NUM_LEDS; led++)
	{
        if (led_states[led] == RGB_FLASHING) {
	        toggle_led(led);

        } else {
        	// PWM does not care if LED is ON or OFF, it cannot differentiate them
        	// This is why we use a pwm_active flag for toggling.
            if (led == RGB_UP) {
            	pwm_setDutyCycle(&htim2, TIM_CHANNEL_3, active_duty);

            } else {

            	if (led_states[led] == RGB_ON) {
            		rgb_led_on(led);
            	} else {
            		rgb_led_off(led);
            	}
            }
        }
	}
}

static void toggle_led(rgb_led_t led)
{

	if (led == RGB_UP) {
		if (pwm_active)
		{

            pwm_setDutyCycle(&htim2, TIM_CHANNEL_3, 0);

		} else {

			pwm_setDutyCycle(&htim2, TIM_CHANNEL_3, active_duty);
		}

		pwm_active = !pwm_active;

	} else {
		rgb_led_toggle(led);
	}

}





