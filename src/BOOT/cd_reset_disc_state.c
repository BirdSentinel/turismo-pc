extern int g_boot_cd_err_code;
extern int g_boot_cd_init_phase;
extern int g_boot_cd_disc_type;
extern char g_boot_cd_setmode_param[];
int iso_dir_reset();

int cd_reset_disc_state(void)
{
    *(char *)&g_boot_cd_err_code = 4;
    *(char *)&g_boot_cd_setmode_param = 0;
    *(char *)&g_boot_cd_init_phase = 1;
    *(char *)&g_boot_cd_disc_type = 0;
    return iso_dir_reset();
}
