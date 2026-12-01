char g_gtmenu_pad1_input_enabled = 0;

void set_pad2_enabled(int flag)
{
    g_gtmenu_pad1_input_enabled = flag != 0;
}
