/* Display: shows or masks the display and records which. */
extern int g_boot_disp_mask_state;
int SetDispMask();

int disp_set_mask(int on)
{
    g_boot_disp_mask_state = on;
    return SetDispMask((unsigned char)(on != 0));
}
