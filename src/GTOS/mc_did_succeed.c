extern int g_gtmain_mc_slot_change_active;

static int mc_did_succeed(void)
{
    return *(char *)&g_gtmain_mc_slot_change_active;
}
