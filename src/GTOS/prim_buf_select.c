/* GPU packet buffers: start filling buffer idx, from its base up to base + size. */
extern int g_gtos_gpu_pkt_pool_size;
extern unsigned int *g_gtos_gpu_pkt_ptr;
extern char *g_gtos_gpu_pkt_end;
extern char *g_gtos_gpu_pkt_bases[2];
extern int g_gtos_gpu_pkt_buf_idx;

void prim_buf_select(int idx)
{
    char *base;
    int size;

    base = g_gtos_gpu_pkt_bases[idx];
    size = g_gtos_gpu_pkt_pool_size;
    g_gtos_gpu_pkt_buf_idx = idx;
    g_gtos_gpu_pkt_ptr = (unsigned int *)base;
    g_gtos_gpu_pkt_end = base + size;
}
