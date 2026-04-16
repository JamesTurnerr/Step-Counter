/*
 * goal.h
 *
 *  Created on: 16/04/2026
 *      Author: markw
 */

#ifndef INC_GOAL_H_
#define INC_GOAL_H_

#include <stdint.h>

uint16_t convert_pot_to_goal(void);
uint16_t set_new_goal(void);
int16_t get_goal_count(void);


#endif /* INC_GOAL_H_ */
