/* Memory-card event handler: SwCARD new card. */
#include "mc_events.h"

void mc_sw_new_card(void)
{
    mc_set_event_flag(0x80);
}
