/* Memory-card event handler: HwCARD new card. */
#include "mc_events.h"

void mc_hw_new_card(void)
{
    mc_set_event_flag(8);
}
