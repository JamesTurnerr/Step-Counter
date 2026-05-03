/*
 * read_acceleration.h
 *
 *  Created on: 27/04/2026
 *      Author: james
 */

#ifndef INC_READ_ACCELERATION_H_
#define INC_READ_ACCELERATION_H_

#include <stdint.h>
void enable_accelerometer(void);
int16_t read_acc_x(void);
int16_t read_acc_y(void);
int16_t read_acc_z(void);
int16_t read_step_count(void);

#endif /* INC_READ_ACCELERATION_H_ */
