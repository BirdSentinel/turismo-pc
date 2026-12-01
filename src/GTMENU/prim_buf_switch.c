extern int g_gtmenu_pkt_pool_size;
extern int g_gtmenu_pkt_ptr;
extern int g_gtmenu_pkt_end;
extern int g_gtmenu_pkt_pool_bases;
extern int g_gtmenu_pkt_pool_idx;

void prim_buf_switch(int pool_index)
{
    int v1;
    int v2;

    v1 = ((int *)&g_gtmenu_pkt_pool_bases)[pool_index];
    v2 = g_gtmenu_pkt_pool_size;
    g_gtmenu_pkt_pool_idx = pool_index;
    g_gtmenu_pkt_ptr = v1;
    g_gtmenu_pkt_end = v1 + v2;
}
