#include "data_recv.h"
#include "fcn_init.h"
#include "tasker.h"

extern IWDG_HandleTypeDef hiwdg1;

void udp_receive_callback(void *arg, struct udp_pcb *pcb, struct pbuf *p, const ip_addr_t *addr, u16_t port)
{
	if (p != NULL && p->payload != NULL)
	{
		osMessageQueuePut(packetArrivedQueue, &p, 0, 0);

		HAL_IWDG_Refresh(&hiwdg1);
	}
	else
	{
		pbuf_free(p);
		return;
	}
}

void UDP_start_receive(void)
{
    if (udp_pcb_handle != NULL) {
        udp_recv(udp_pcb_handle, udp_receive_callback, NULL);
    }
}

