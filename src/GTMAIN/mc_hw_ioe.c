/* Memory-card event handler: HwCARD end of I/O. */
#include "mc_events.h"

void mc_hw_ioe(void)
{
    mc_set_event_flag(1);
}
