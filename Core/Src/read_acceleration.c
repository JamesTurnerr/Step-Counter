/*
 * read_acceleration.c
 *
 *  Created on: 27/04/2026
 *      Author: james
 */


#include "read_acceleration.h"
#include "imu_lsm6ds.h"

void enable_accelerometer(void)
{
	imu_lsm6ds_write_byte(CTRL1_XL, CTRL1_XL_HIGH_PERFORMANCE);
}

int16_t read_acc_x(void)
{
	uint8_t acc_x_low = imu_lsm6ds_read_byte(OUTX_L_XL);
	uint8_t acc_x_high = imu_lsm6ds_read_byte(OUTX_H_XL);
	return (int16_t)((acc_x_high < 8) | acc_x_low);
}

int16_t read_acc_y(void)
{
	uint8_t acc_y_low = imu_lsm6ds_read_byte(OUTY_L_XL);
	uint8_t acc_y_high = imu_lsm6ds_read_byte(OUTY_H_XL);
	return (int16_t)((acc_y_high < 8) | acc_y_low);
}

int16_t read_acc_z(void)
{
	uint8_t acc_z_low = imu_lsm6ds_read_byte(OUTZ_L_XL);
	uint8_t acc_z_high = imu_lsm6ds_read_byte(OUTZ_H_XL);
	return (int16_t)((acc_z_high < 8) | acc_z_low);
}
