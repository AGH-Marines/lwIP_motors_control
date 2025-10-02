#ifndef INC_TASKER_H_
#define INC_TASKER_H_

#include "cmsis_os2.h"

extern osMessageQueueId_t packetArrivedQueue;

void System_init(void);

#endif /* INC_TASKER_H_ */
