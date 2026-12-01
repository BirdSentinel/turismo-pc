/* GPU packet buffers: sets the two buffers' bases and the size each may fill. */
extern int g_gtos_gpu_pkt_pool_size;
extern char *g_gtos_gpu_pkt_bases[2];

void prim_buf_init(char *pool0, char *pool1, int size)
{
    char **bases = g_gtos_gpu_pkt_bases;

    *bases++ = pool0;
    *bases = pool1;
    g_gtos_gpu_pkt_pool_size = size;
}
