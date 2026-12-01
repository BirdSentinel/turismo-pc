int g_gtmain_ai_handicap_global_scale = 0x1000;

void set_catchup_base_scale(int percent)
{
    g_gtmain_ai_handicap_global_scale = (percent << 12) / 100;
}
