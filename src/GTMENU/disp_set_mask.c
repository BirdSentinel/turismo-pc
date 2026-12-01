extern int g_gtmenu_disp_mask_state;
int SetDispMask();

int disp_set_mask(int mask)
{
    g_gtmenu_disp_mask_state = mask;
    return SetDispMask((unsigned char)(mask != 0));
}
