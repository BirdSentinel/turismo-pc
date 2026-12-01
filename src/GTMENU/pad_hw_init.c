extern char g_gtmenu_pad_dma_buf[];
extern char g_gtmenu_pad_poll_state[];
void PadInitDirect();
void PadStartCom();
int crt_memset();

void pad_hw_init(void)
{
    crt_memset((int)g_gtmenu_pad_poll_state, 0, 0x60);
    PadInitDirect((int)g_gtmenu_pad_dma_buf, (int)(g_gtmenu_pad_dma_buf + 64));
    PadStartCom();
}
