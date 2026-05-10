/*  Group 50
 *  James, Mark
 *
 *  GOAL MODULE HEAD
 *  last modified: 10/05
 *
 */

#ifndef INC_GOAL_H_
#define INC_GOAL_H_

#include <stdint.h>

uint16_t convert_pot_to_goal(void);
void set_new_goal(void);
uint16_t get_goal_count(void);
bool get_goal_complete(void);
uint8_t get_goal_percentage(void);
bool has_goal_changed(void);

#endif /* INC_GOAL_H_ */
