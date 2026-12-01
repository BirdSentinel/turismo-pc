/* Memory-card events: opens the eight HwCARD/SwCARD events with their flag handlers. */
#include <kernel.h>
#include "mc_events.h"

struct CardEventHandler {
    int desc;
    int spec;
    void (*func)(void);
};
static struct CardEventHandler mc_event_handlers[8] = {
    { HwCARD, EvSpIOE, mc_hw_ioe },
    { HwCARD, EvSpERROR, mc_hw_error },
    { HwCARD, EvSpTIMOUT, mc_hw_timeout },
    { HwCARD, EvSpNEW, mc_hw_new_card },
    { SwCARD, EvSpIOE, mc_sw_ioe },
    { SwCARD, EvSpERROR, mc_sw_error },
    { SwCARD, EvSpTIMOUT, mc_sw_timeout },
    { SwCARD, EvSpNEW, mc_sw_new_card },
};
extern int g_gtmain_mc_event_handles[8];
int open_enabled_event(int, int, int, int);

void mc_open_events(void)
{
    int i;
    for (i = 0; i < 8; i++) {
        g_gtmain_mc_event_handles[i] = open_enabled_event(mc_event_handlers[i].desc, mc_event_handlers[i].spec, EvMdINTR, (int)mc_event_handlers[i].func);
    }
}
