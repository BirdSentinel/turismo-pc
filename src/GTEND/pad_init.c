/* Starts the controllers: clears the pad state and has the BIOS receive
   each port's packets into its own 64-byte buffer. */

extern char g_gtend_pad_mgr_buf[];
extern char g_gtend_pad_dma_bufs[];
void PadInitDirect();
void PadStartCom();
int crt_memset();

void pad_init(void)
{
    crt_memset(g_gtend_pad_mgr_buf, 0, 0x60);
    PadInitDirect(g_gtend_pad_dma_bufs, g_gtend_pad_dma_bufs + 64);
    PadStartCom();
}
