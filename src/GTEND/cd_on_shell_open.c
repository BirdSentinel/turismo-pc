/* Called when the CD shell opens: the disc must be probed again. */
extern unsigned char g_gtend_cd_error_code;
extern unsigned char g_gtend_cd_probe_phase;
extern unsigned char g_gtend_cd_disc_type;
extern unsigned char g_gtend_cd_mode_param;
int dir_lookup_reset();

int cd_on_shell_open(void)
{
    g_gtend_cd_error_code = 4;
    g_gtend_cd_mode_param = 0;
    g_gtend_cd_probe_phase = 1;
    g_gtend_cd_disc_type = 0;
    return dir_lookup_reset();
}
