/*  Group 50
 *  James, Mark
 *
 *  JOYSTICK MODULE HEAD
 *  last modified: 10/05
 *
 */

#ifndef INC_JOYSTICK_H_
#define INC_JOYSTICK_H_

#include <stdint.h>
#include "adc.h"

typedef enum
{
	JOYSTICK_LEFT = 0,
	JOYSTICK_RIGHT,
	JOYSTICK_UP,
	JOYSTICK_DOWN,
	JOYSTICK_REST
} joystick_direction;

#define JOYSTICK_MIN_X 340
#define JOYSTICK_REST_LOW_X 2040
#define JOYSTICK_REST_HIGH_X 2200
#define JOYSTICK_MAX_X 3910

#define JOYSTICK_MIN_Y 255
#define JOYSTICK_REST_LOW_Y 2155
#define JOYSTICK_REST_HIGH_Y 2290
#define JOYSTICK_MAX_Y 4090


void adc_update();
joystick_direction get_joystick_x_direction_enum(void);
joystick_direction get_joystick_y_direction_enum(void);
uint16_t get_joystick_x(void);
uint16_t get_joystick_y(void);
uint16_t get_pot(void);
char* get_joystick_x_direction(void);
char* get_joystick_y_direction(void);
uint16_t calculate_joystick_x_percent(void);
uint16_t calculate_joystick_y_percent(void);


#endif /* INC_JOYSTICK_H_ */
