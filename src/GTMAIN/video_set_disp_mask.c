extern int g_gtmain_disp_mask_state;
int SetDispMask();

int video_set_disp_mask(int mask)
{
    g_gtmain_disp_mask_state = mask;
    return SetDispMask((unsigned char)(mask != 0));
}
