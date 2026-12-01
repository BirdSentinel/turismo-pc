extern int g_gtmain_crt_atexit_initialized;
extern char g_system_dat_buf[];

void crt_env_init(void)
{
    *(char *)&g_system_dat_buf = 0;
    g_gtmain_crt_atexit_initialized = 1;
}
