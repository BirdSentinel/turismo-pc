/* Memory-card event handler: HwCARD time-out. */
#include "mc_events.h"

void mc_hw_timeout(void)
{
    mc_set_event_flag(4);
}
