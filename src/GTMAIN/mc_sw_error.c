/* Memory-card event handler: SwCARD error. */
#include "mc_events.h"

void mc_sw_error(void)
{
    mc_set_event_flag(0x20);
}
