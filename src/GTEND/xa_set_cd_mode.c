/* Sets the CD mode byte the drive is next sent by CdlSetmode. */

extern unsigned char g_gtend_xa_cd_mode;

void xa_set_cd_mode(int mode)
{
    g_gtend_xa_cd_mode = mode ^ 0x68;
}
