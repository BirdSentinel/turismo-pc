extern int g_gtmenu_return_entry_mode;

void gtmenu_set_return_mode(int return_mode)
{
    *(short *)&g_gtmenu_return_entry_mode = return_mode;
}
