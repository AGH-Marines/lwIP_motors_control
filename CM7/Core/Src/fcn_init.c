#include "lwip.h"
#include "lwip/udp.h"
#include "lwip/ip_addr.h"
#include "fcn_init.h"


struct udp_pcb *udp_pcb_handle;

void LWIP_init(void) {
	MX_LWIP_Init();
}

void UDP_socket_init(void)
{
    err_t err;

    udp_pcb_handle = udp_new();
    if (udp_pcb_handle == NULL) {
        return;
    }

    err = udp_bind(udp_pcb_handle, IP_ADDR_ANY, 55555);
    if (err != ERR_OK) {
        udp_remove(udp_pcb_handle);
        return;
    }
}
