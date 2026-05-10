/*  Group 50
 *  James, Mark
 *
 *  IMU ACCESS MODULE HEAD
 *  last modified: 10/05
 *
 */

#ifndef INC_READ_IMU_H_
#define INC_READ_IMU_H_

#include <stdint.h>

typedef int16_t (*acc_fn_t)(void);

void enable_accelerometer(void);
int16_t read_imu_step_count(void);
int16_t read_net_acc(void);
void update_filters(void);


#endif /* INC_READ_IMU_H_ */
