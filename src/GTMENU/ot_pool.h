#ifndef GTMENU_OT_POOL_H
#define GTMENU_OT_POOL_H

#include "ordering_table.h"

extern struct OtPool g_gtmenu_ot_pool;

void gtmenu_ot_init(u_long *ot0, u_long *ot1, unsigned int limit);
int gtmenu_ot_insert(struct OtNode *node);
void gtmenu_ot_remove(struct OtNode *node);
void gtmenu_ot_reset(int idx);
void gtmenu_ot_set_buffers(u_long *ot0, u_long *ot1, unsigned int limit);
void gtmenu_ot_assign_slices(void);
u_long *gtmenu_ot_last_tag(int idx);

#endif
