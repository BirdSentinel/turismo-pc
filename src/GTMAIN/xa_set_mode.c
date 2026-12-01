/* XA streaming: the CD mode byte sent by CdlSetmode before the stream is read. */
#include <sys/types.h>
extern u_char g_gtmain_xa_cd_mode;

void xa_set_mode(int mode)
{
    g_gtmain_xa_cd_mode = mode ^ 0x68;
}
