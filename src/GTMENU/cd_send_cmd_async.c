/* CD: issues a libcd command without waiting, keeping the command and its parameter. */
#include <sys/types.h>
#include <libcd.h>

extern u_char *g_gtmenu_cd_last_cmd_param;
extern u_char g_gtmenu_cd_last_cmd_code;

void cd_send_cmd_async(int com, u_char *param)
{
    g_gtmenu_cd_last_cmd_code = com;
    g_gtmenu_cd_last_cmd_param = param;
    CdControlF(com, param);
}
