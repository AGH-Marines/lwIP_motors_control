#include <stdint.h>
#include "main.h"
#include "dispatch.h"
#include "fcn_init.h"
#include "processes.h"

typedef struct {
    uint8_t id;
    callback handler;
} Process;

static const Process processesTable[] = {
    {SET_PWM, set_pwm_engines},
	{EMERGENCY_STOP, emergency_stop},
};

static int iwdg = 0;

void data_handler(struct pbuf *p)
{
	uint8_t *data = (uint8_t *)p->payload;

	printf("ID: %d\n", data[0]);

	if (iwdg == 0)
	{
		iwdg++;
		IWDG_init();
	}

	if (data[1] != p->len - 2)
	{
		pbuf_free(p);
		return;
	}

	for (size_t i = 0; i < NUM_PROC-1 ; ++i) {
    	if (processesTable[i].id == data[0])
    	{
            processesTable[i].handler(data);
            return;
        }
    }
}
