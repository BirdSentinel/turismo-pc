extern int g_gtos_option_xa_active;

static void shell_xa_mark_playing(void)
{
    *(char *)&g_gtos_option_xa_active = 1;
}
