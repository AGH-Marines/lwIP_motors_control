#ifndef INC_PWM_H_
#define INC_PWM_H_

#include "data_recv.h"

#define NUM_ENGINES 6

#define STOP_ENGINE 1520
#define DELTA 500

void set_pwm_engines(uint8_t *data);
void emergency_stop(uint8_t *data);

void pwm_init(void);

#endif /* INC_PWM_H_ */
