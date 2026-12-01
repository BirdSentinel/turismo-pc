/* Memory-card event handler: SwCARD time-out. */
#include "mc_events.h"

void mc_sw_timeout(void)
{
    mc_set_event_flag(0x40);
}
