/*
 * steps.h
 *
 *  Created on: 25/03/2026
 *      Author: james
 */

#ifndef INC_STEPS_H_
#define INC_STEPS_H_

#include <stdint.h>




void increase_steps(int32_t count);
void increase_test_mode_steps(int32_t count);

void decrease_test_mode_steps(int32_t count);
uint16_t get_step_count(void);
void check_goal_achieved(void);
char* get_distance_yards(void);
char* get_distance_km(void);

#endif /* INC_STEPS_H_ */
