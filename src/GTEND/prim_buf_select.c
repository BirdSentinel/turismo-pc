/* GPU packet buffers: start filling buffer idx, from its base up to base + size. */
extern int g_gtend_gpu_pkt_buf_size;
extern int g_gtend_prim_buf_cur;
extern int g_gtend_gpu_pkt_limit;
extern int g_gtend_gpu_pkt_bufs_buf[];
extern int g_gtend_gpu_pkt_buf_idx;

void prim_buf_select(int idx)
{
    int base;
    int size;

    base = g_gtend_gpu_pkt_bufs_buf[idx];
    size = g_gtend_gpu_pkt_buf_size;
    g_gtend_gpu_pkt_buf_idx = idx;
    g_gtend_prim_buf_cur = base;
    g_gtend_gpu_pkt_limit = base + size;
}
