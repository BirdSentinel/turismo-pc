/* Memory-card event handler: SwCARD end of I/O. */
#include "mc_events.h"

void mc_sw_ioe(void)
{
    mc_set_event_flag(0x10);
}
