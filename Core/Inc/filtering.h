/*  Group 50
 *  James, Mark
 *
 *  FILTERING MODULE HEAD
 *  last modified: 10/05
 *
 */

#ifndef INC_FILTERING_H_
#define INC_FILTERING_H_

#include <stdint.h>

//Filter Type
typedef struct
{
	int16_t* circ_buffer;              // pointer to buffer memory
	uint8_t write_index;
	uint8_t M;                        //manual window size for application
}  fir_filter_t;


fir_filter_t fir_filter_init(int16_t*, uint8_t);
int16_t fir_filter_read(fir_filter_t*);
void fir_filter_write(fir_filter_t*, int16_t);


#endif /* INC_FILTERING_H_ */
