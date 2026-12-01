extern char g_gtmenu_pad_state_port0[];
extern char g_gtmenu_pad_state_port1[];

int get_pad_state(int port)
{
    int v1;

    v1 = (int)g_gtmenu_pad_state_port1;
    if (port == 0) {
        v1 = (int)g_gtmenu_pad_state_port0;
    }
    return v1;
}
