/*
 * accelerometer_filter.c
 *
 *  Created on: 27/04/2026
 *      Author: james
 */

#include "accelerometer_filter.h"

int16_t fir_filter(int16_t input, struct fir_filter_data *data)//moving average filter
{
	int32_t output = 0;//need a 32bit integer to sum N (up to 65538) 16bit integers
	data->circ_buffer[data->buffer_index] = input;
	for(int i = 0; i < FIR_FILTER_N; i++)
	{
		output += 1 * data->circ_buffer[(data->buffer_index - i + FIR_FILTER_N) % FIR_FILTER_N];
	}
	data->buffer_index = (data->buffer_index + 1) % FIR_FILTER_N;
	return (int16_t)(output/FIR_FILTER_N);
}
