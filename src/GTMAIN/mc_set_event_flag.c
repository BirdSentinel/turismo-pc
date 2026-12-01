unsigned short g_gtmain_mc_event_flags = 0;

void mc_set_event_flag(unsigned short flag_mask)
{
    g_gtmain_mc_event_flags |= flag_mask;
}
