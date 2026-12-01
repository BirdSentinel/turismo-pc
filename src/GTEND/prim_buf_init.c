/* GPU packet buffers: set the two frame buffers' packet areas and their size. */
extern int g_gtend_gpu_pkt_buf_size;
extern int g_gtend_gpu_pkt_bufs_buf[];

void prim_buf_init(int buf0, int buf1, int size)
{
    /* kept: the plain form compiles differently; cause not established */
    int *p = g_gtend_gpu_pkt_bufs_buf;

    *p++ = buf0;
    *p = buf1;
    g_gtend_gpu_pkt_buf_size = size;
}
