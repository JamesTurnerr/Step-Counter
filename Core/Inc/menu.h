/*  Group 50
 *  James, Mark
 *
 *  MENU MODULE HEAD
 *  last modified: 09/05
 *
 */

#ifndef INC_MENU_H_
#define INC_MENU_H_

#include <stdbool.h>
#include <stdint.h>


// Types

typedef enum {
	CURRENT_STEPS = 0,
	GOAL_PROGRESS,
	DISTANCE_TRAVELLED,
	SET_GOAL_STATE
} menuState_t;

typedef enum {
	NUMBER_STEPS = 0,
	PERCENT_STEPS
} stepsState_t;

typedef enum {
	DISTANCE_KILOMETERS = 0,
	DISTANCE_YARDS
} distanceState_t;


// Getters Functions
stepsState_t get_current_steps_state(void);
distanceState_t get_distance_travelled_state(void);
menuState_t get_current_menu(void);
bool get_setting_goal(void);

void menu_update(uint32_t);
void alert_menu_set(void);
void new_set_goal_pushed(void);
void revert_set_goal_pushed(void);

#endif /* INC_MENU_H_ */
