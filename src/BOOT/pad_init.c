extern char g_boot_pad_mgr_state[0x64];
extern char g_boot_pad_dma_buf[0x80];
void PadInitDirect();
void PadStartCom();
int crt_memset();

void pad_init_direct(void)
{
    crt_memset((int)g_boot_pad_mgr_state, 0, 0x60);
    PadInitDirect((int)g_boot_pad_dma_buf, (int)(g_boot_pad_dma_buf + 64));
    PadStartCom();
}
