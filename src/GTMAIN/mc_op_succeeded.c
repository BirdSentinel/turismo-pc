extern int g_gtmain_mc_prompt_active_flag;

static int mc_get_op_succeeded(void)
{
    int v1;

    v1 = *(char *)&g_gtmain_mc_prompt_active_flag;
    return v1;
}
