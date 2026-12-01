typedef struct {
    unsigned int mask;
    unsigned int diff;
    unsigned char types[8];
    unsigned char before_counts_padding[64];
    unsigned char counts[16];
} ControllerPortPollState;

extern char g_gtmenu_pad_dma_buf[];
extern char g_gtmenu_pad_latched_buf[];
extern ControllerPortPollState g_gtmenu_pad_poll_state;
void crt_memcpy(void *, void *, int);
void crt_memset(void *, int, int);
unsigned int pad_scan_ports(ControllerPortPollState *);
unsigned char *pad_get_raw_buf(int);

unsigned int pad_poll_all(void)
{
    register ControllerPortPollState *st __asm__("$18");
    register unsigned int cur __asm__("$17");
    unsigned int diff;
    int i;

    crt_memcpy(g_gtmenu_pad_latched_buf, g_gtmenu_pad_dma_buf, 128);
    st = &g_gtmenu_pad_poll_state;
    __asm__("" : "=r"(st) : "0"(st));
    crt_memset(st->counts, 0, 16);
    cur = pad_scan_ports(st);
    diff = st->mask ^ cur;
    st->mask = cur;
    g_gtmenu_pad_poll_state.diff = diff;
    for (i = 0; i < 8; i++) {
        unsigned char t = 0;
        if (((1 << i) & cur) != 0) {
            register unsigned int idx __asm__("$3");
            t = pad_get_raw_buf(i)[1];
            idx = t >> 4;
            __asm__("" : "=r"(idx) : "0"(idx));
            st->counts[idx]++;
        }
        st->types[i] = t;
    }
    return diff;
}
