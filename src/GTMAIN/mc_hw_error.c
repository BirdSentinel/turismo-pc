/* Memory-card event handler: HwCARD error. */
#include "mc_events.h"

void mc_hw_error(void)
{
    mc_set_event_flag(2);
}
