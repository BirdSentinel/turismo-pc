extern char g_gtos_pad_mgr_state[];
extern char g_gtos_pad_dma_bufs[];
void PadInitDirect();
void PadStartCom();
void crt_memset();

void pad_sys_init(void)
{
    crt_memset((int)g_gtos_pad_mgr_state, 0, 0x60);
    PadInitDirect((int)g_gtos_pad_dma_bufs, (int)(g_gtos_pad_dma_bufs + 64));
    PadStartCom();
}
