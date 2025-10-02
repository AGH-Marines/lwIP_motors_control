#ifndef INC_DISPATCH_H_
#define INC_DISPATCH_H_

#include "data_recv.h"
#include "fcn_init.h"

//Number of processes | MAKE SURE TO UPDATE AFTER ADDING NEW FUNCTIONALITY !!!
#define NUM_PROC 2

/*START id's defining processes*/

#define SET_PWM			0x01
#define EMERGENCY_STOP	0x02

/*END id's defining processes*/

typedef void (*callback)(uint8_t *data);

void data_handler(struct pbuf *p);

#endif /* INC_DISPATCH_H_ */
