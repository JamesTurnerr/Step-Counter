/*
 * steps.h
 *
 *  Created on: 25/03/2026
 *      Author: james
 */

#ifndef INC_STEPS_H_
#define INC_STEPS_H_

#include <stdint.h>

// getters
uint16_t get_step_count(void);
char* get_distance_yards(uint8_t);
char* get_distance_km(uint8_t);

void increase_steps(int32_t);
void set_step_count(uint16_t count);
void increase_test_mode_steps(int32_t);
void decrease_test_mode_steps(int32_t);
void check_goal_achieved(void);

#endif /* INC_STEPS_H_ */
