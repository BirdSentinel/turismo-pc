extern char g_gtmain_pad_driver_state[];
extern char g_gtmain_pad_dma_buf[];
extern unsigned char g_gtmain_pad_snapshot_buf[];
unsigned char *pad_raw_buffer();
int pad_poll_ports();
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

    crt_memcpy((int)g_gtmain_pad_snapshot_buf, (int)g_gtmain_pad_dma_buf, 0x80);
    state = g_gtmain_pad_driver_state;
    crt_memset((int)(state + 0x50), 0, 0x10);
    connected = pad_poll_ports(state);
    previous = *(int *)state;
    *(int *)state = connected;
    changed = previous ^ connected;
    *(int *)(state + 4) = changed;
    for (slot = 0; slot < 8; slot++) {
        id = 0;
        if ((1 << slot) & connected) {
            id = pad_raw_buffer(slot)[1];
            *(state + (id >> 4) + 0x50) += 1;
        }
        *(state + slot + 8) = id;
    }
    return changed;
}
