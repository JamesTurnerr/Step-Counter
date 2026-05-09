/*  Group 50
 *  James, Mark
 *
 *  ALERT MODULE HEAD
 *  last modified: 09/05
 *
 */

#ifndef INC_ALERT_H_
#define INC_ALERT_H_

#include <stdint.h>
#include <stdbool.h>

// Types

typedef enum
{

	OFF = 0,
	ON,
    REST

} buzzerState_t;


void alert_handler(uint32_t);
void register_activity(uint32_t);
void buzzer_updates(uint32_t);
void goal_change(void);
bool get_alert(void);

#endif /* INC_ALERT_H_ */
