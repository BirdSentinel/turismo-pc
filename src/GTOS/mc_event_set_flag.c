unsigned short g_gtos_mc_event_mask = 0;

void mc_event_set_flag(unsigned short flag)
{
    g_gtos_mc_event_mask |= flag;
}
