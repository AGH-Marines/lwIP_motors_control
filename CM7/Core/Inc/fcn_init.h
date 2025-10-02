#ifndef INC_FCN_INIT_H_
#define INC_FCN_INIT_H_

#include "lwip.h"
#include "lwip/udp.h"


extern struct udp_pcb *udp_pcb_handle;

void LWIP_init(void);
void UDP_socket_init(void);

#endif /* INC_FCN_INIT_H_ */
