/*
 * accelerometer_filter.h
 *
 *  Created on: 27/04/2026
 *      Author: james
 */

#ifndef INC_ACCELEROMETER_FILTER_H_
#define INC_ACCELEROMETER_FILTER_H_

#include <stdint.h>
#define FIR_FILTER_N 32

struct fir_filter_data
{
	int16_t circ_buffer[FIR_FILTER_N];
	uint8_t buffer_index;
};

int16_t fir_filter(int16_t input, struct fir_filter_data *data);

#endif /* INC_ACCELEROMETER_FILTER_H_ */
