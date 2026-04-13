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
void decrease_steps(int32_t count);
void decrease_test_mode_steps(int32_t count);
int32_t get_step_count();
void set_step_count(int32_t count);
int32_t get_goal_count(void);
void set_goal_count(int32_t count);
void check_goal_achieved(void);

#endif /* INC_STEPS_H_ */
