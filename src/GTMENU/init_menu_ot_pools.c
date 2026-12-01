#include "ot_pool.h"

extern int g_gtmenu_ot_pool_cfg[];
void alloc_primary_ot_buffers(void);
void alloc_secondary_ot_buffers(void);
void prim_buf_init(int, int, int);

void init_menu_ot_pools(int a0, int a1)
{
    int *p;

    p = g_gtmenu_ot_pool_cfg;
    __asm__("" : "=r"(p) : "0"(p));
    p[0] = a0;
    alloc_primary_ot_buffers();
    gtmenu_ot_init((u_long *)p[1], (u_long *)p[2], p[0]);
    p[3] = a1;
    alloc_secondary_ot_buffers();
    prim_buf_init(p[4], p[5], p[3]);
    p[-18] = 1;
    p[-19] = 0;
    gtmenu_ot_insert((struct OtNode *)&p[-21]);
    p[-11] = 1024;
    p[-12] = 1;
    gtmenu_ot_insert((struct OtNode *)&p[-14]);
    p[-4] = 128;
    p[-5] = 2;
    gtmenu_ot_insert((struct OtNode *)&p[-7]);
}
