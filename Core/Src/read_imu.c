/*  Group 50
 *  James, Mark
 *
 *  IMU READING MODULE
 *  last modified: 10/05
 *
 */

#include <stdint.h>

#include "read_imu.h"
#include "imu_lsm6ds.h"
#include "filtering.h"
#include "uart_output.h"


#define X_RESTING_VALUE -475
#define Y_RESTING_VALUE 360
#define Z_RESTING_VALUE 232
#define ALPHA 0.2


static int16_t previous_x = 0;
static int16_t previous_y = 0;
static int16_t previous_z = 0;

static int16_t x_buffer[32] = {0};
static int16_t y_buffer[32] = {0};
static int16_t z_buffer[32] = {0};

static fir_filter_t filters[3];

//Forward Declarations
static int16_t get_acc_x(void);
static int16_t get_acc_y(void);
static int16_t get_acc_z(void);

static acc_fn_t acc_writers[3] =
{
    get_acc_x,
    get_acc_y,
    get_acc_z
};


// Filter Tasks

void update_filters(void)
{
	for (int i = 0; i < 3; i++) {
		fir_filter_write((filters + i), acc_writers[i]());
	}
}
int16_t read_net_acc(void)
{
	int16_t total = 0;
	for (int i = 0; i < 3; i++) {
		total += fir_filter_read(filters + i);
	}
	// x + y + z
	usart_output_int16(total);  // simple math absolute acceleration
	return total;
}


// Initialize Accelerometer and Filters
void enable_accelerometer(void)
{
	imu_lsm6ds_write_byte(CTRL1_XL, CTRL1_XL_HIGH_PERFORMANCE);
	imu_lsm6ds_write_byte(CTRL10_C, ENABLE_PEDOMETER);
	imu_lsm6ds_write_byte(INT1_CTRL, INT1_STEP_DETECTOR_ENABLE);

	filters[0] = fir_filter_init(x_buffer, 32);
    filters[1] = fir_filter_init(y_buffer, 32);
	filters[2] = fir_filter_init(z_buffer, 32);
}


// Access IMU Steps
int16_t read_imu_step_count(void)
{
	uint8_t step_count_low = imu_lsm6ds_read_byte(STEP_COUNTER_L);
	uint8_t step_count_high = imu_lsm6ds_read_byte(STEP_COUNTER_H);
	int16_t step_count = ((int16_t)((step_count_high << 8) | step_count_low));
	return step_count;
}


// Internal Getters for X.Y.Z Accelerations

static int16_t get_acc_x(void)
{
	uint8_t acc_x_low = imu_lsm6ds_read_byte(OUTX_L_XL);
	uint8_t acc_x_high = imu_lsm6ds_read_byte(OUTX_H_XL);
	int16_t acc_x = ((int16_t)((acc_x_high << 8) | acc_x_low));
	acc_x = (ALPHA * acc_x) + ((1 - ALPHA) * previous_x);
	previous_x = acc_x;
	return acc_x;
}
static int16_t get_acc_y(void)
{
	uint8_t acc_y_low = imu_lsm6ds_read_byte(OUTY_L_XL);
	uint8_t acc_y_high = imu_lsm6ds_read_byte(OUTY_H_XL);
	int16_t acc_y = ((int16_t)((acc_y_high << 8) | acc_y_low))-Y_RESTING_VALUE;
	acc_y = (ALPHA * acc_y) + ((1 - ALPHA) * previous_y);
	previous_y = acc_y;
	return acc_y;
}
static int16_t get_acc_z(void)
{
	uint8_t acc_z_low = imu_lsm6ds_read_byte(OUTZ_L_XL);
	uint8_t acc_z_high = imu_lsm6ds_read_byte(OUTZ_H_XL);
	int16_t acc_z = ((int16_t)((acc_z_high << 8) | acc_z_low))-Z_RESTING_VALUE;
	acc_z = (ALPHA * acc_z) + ((1 - ALPHA) * previous_z);
	previous_z = acc_z;
	return acc_z;
}


