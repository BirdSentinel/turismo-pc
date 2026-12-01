/* Nonzero when no CD command is in progress. */
extern unsigned char g_gtend_cd_cmd_state;

int cd_is_idle(void)
{
    return g_gtend_cd_cmd_state == 0;
}
