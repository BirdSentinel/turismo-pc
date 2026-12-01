extern char g_gtend_pad_mgr_buf[];
extern char g_gtend_pad_dma_bufs[];
extern unsigned char g_gtend_pad_packets[][64];
unsigned char *pad_get_raw_packet();
int pad_scan_ports();
int crt_memset();
int crt_memcpy();

int pad_update(void)
{
    char *state;
    unsigned int connected;
    int slot;
    int previous;
    int changed;
    unsigned char id;

    crt_memcpy((int)g_gtend_pad_packets, (int)g_gtend_pad_dma_bufs, 0x80);
    state = g_gtend_pad_mgr_buf;
    crt_memset((int)(state + 0x50), 0, 0x10);
    connected = pad_scan_ports(state);
    previous = *(int *)state;
    *(int *)state = connected;
    changed = previous ^ connected;
    *(int *)(state + 4) = changed;
    for (slot = 0; slot < 8; slot++) {
        id = 0;
        if ((1 << slot) & connected) {
            id = pad_get_raw_packet(slot)[1];
            *(state + (id >> 4) + 0x50) += 1;
        }
        *(state + slot + 8) = id;
    }
    return changed;
}
