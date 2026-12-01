/* Sets the two packet buffers primitives are allocated from, one per display buffer. */
extern int g_gtmenu_pkt_pool_size;
extern int g_gtmenu_pkt_pool_bases[2];

void prim_buf_init(int buf0, int buf1, int size)
{
    g_gtmenu_pkt_pool_bases[0] = buf0;
    g_gtmenu_pkt_pool_bases[1] = buf1;
    g_gtmenu_pkt_pool_size = size;
}
