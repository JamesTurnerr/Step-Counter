/*  Group 50
 *  James, Mark
 *
 *  STEP MODULE HEAD
 *  last modified: 10/05
 *
 */

#ifndef INC_STEPS_H_
#define INC_STEPS_H_

#include <stdint.h>

// Getter Functions
uint16_t get_step_count(void);
char* get_distance_yards(uint8_t);
char* get_distance_km(uint8_t);

// Interactive Functions
void increase_virtual_steps(uint16_t);
void increase_test_mode_steps(uint16_t);
void decrease_test_mode_steps(uint16_t);


#endif /* INC_STEPS_H_ */
