#include "cmsis_os2.h"
#include "tasker.h"
#include "fcn_init.h"
#include "data_recv.h"
#include "dispatch.h"


/*START handles/semaphores/flags*/

osSemaphoreId_t initSemaphore;

osThreadId_t initHandle;
osThreadId_t DispatcherHandle;

osMessageQueueId_t packetArrivedQueue;

/*END handles/semaphores/flags*/


/*START tasks attributes*/
const osThreadAttr_t init_attributes = {
  .name = "initTask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

const osThreadAttr_t Dispatcher_attributes = {
  .name = "DispatcherTask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityAboveNormal,
};
/*END tasks attributes*/


/*START initialization of LWIP stack and UDP_socket*/
void initTask(void *argument)
{
	LWIP_init();

	UDP_socket_init();

	osSemaphoreRelease(initSemaphore);

	for (;;)
	{
		osDelay(100);
	}
}
/*END initialization of LWIP stack and UDP_socket*/


/*START packet receiving and processes management (queue)*/
void DispatcherTask(void *argument)
{
	osSemaphoreAcquire(initSemaphore, osWaitForever);

	struct pbuf *p;

	UDP_start_receive();

    for (;;) {
        if (osMessageQueueGet(packetArrivedQueue, &p, NULL, osWaitForever) == osOK) {
        	data_handler(p);
        	pbuf_free(p);
        }
    }
}
/*END packet receiving and processes management (queue)*/


/*System initialization*/
void System_init(void)
{
	const osSemaphoreAttr_t initAttr = { .name = "InitSemaphore" };
	initSemaphore = osSemaphoreNew(1, 0, &initAttr);

	packetArrivedQueue = osMessageQueueNew(10, sizeof(struct pbuf *), NULL);

	initHandle = osThreadNew(initTask, NULL, &init_attributes);
	DispatcherHandle = osThreadNew(DispatcherTask, NULL, &Dispatcher_attributes);
}
