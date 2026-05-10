/*  Group 50
 *  James, Mark
 *
 *  FILTERING MODULE
 *  last modified: 10/05
 *
 */

#include <stdint.h>
#include "filtering.h"


#define ACCELRATION_BUFFER_M 32
#define JOYSTICK_BUFFER_M 32 //TBC!!

 fir_filter_t fir_filter_init(int16_t* data_buffer, uint8_t M)
{
	fir_filter_t new_filter =
	{
		.circ_buffer = data_buffer,
		.write_index = 0,
		.M = M
	};
	return new_filter;
}

int16_t fir_filter_read(fir_filter_t* filter)//moving average filter
{
	uint32_t output = 0;   //need a 32bit integer to sum N (up to 65538) 16 bit integers

	for(int i = 0; i < filter->M; i++)
	{
	    // unity taps
		output += 1 * filter->circ_buffer[(filter->write_index + i) % filter->M];  // sum the buffer
	}

	output /= filter->M;
	return (uint16_t)output;  // cast for the output
}

void fir_filter_write(fir_filter_t* filter, int16_t input)
{
	filter->circ_buffer[filter->write_index] = input;
	filter->write_index = (filter->write_index + 1) % filter->M;  // move pointer
}

