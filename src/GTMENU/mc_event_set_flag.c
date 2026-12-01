unsigned short g_gtmenu_mc_event_bits = 0;

void mc_event_set_flag(unsigned short flag_bits)
{
    g_gtmenu_mc_event_bits |= flag_bits;
}
