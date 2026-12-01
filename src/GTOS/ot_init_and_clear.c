/* Ordering tables: gives the pool its two tables and clears both. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "display.h"

void ot_pool_init(u_long *ot0, u_long *ot1, unsigned int limit);
void disp_clear_ot(int which);

void ot_init_and_clear(u_long *ot0, u_long *ot1, unsigned int limit)
{
    ot_pool_init(ot0, ot1, limit);
    disp_clear_ot(DISP_BOTH);
}
