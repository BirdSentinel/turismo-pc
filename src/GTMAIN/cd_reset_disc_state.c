extern int g_gtmain_cd_status_code;
extern int g_gtmain_cd_toc_init_state;
extern int g_gtmain_cd_disc_type;
extern unsigned char cd_mode[];
int iso_dir_cache_reset();

int cd_reset_disc_state(void)
{
    *(char *)&g_gtmain_cd_status_code = 4;
    cd_mode[0] = 0;
    *(char *)&g_gtmain_cd_toc_init_state = 1;
    *(char *)&g_gtmain_cd_disc_type = 0;
    return iso_dir_cache_reset();
}
