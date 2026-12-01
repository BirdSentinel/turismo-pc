/* Shows (on nonzero) or blanks the display. */
extern int g_gtend_disp_shown;
int SetDispMask();

int disp_set_mask(int on)
{
    g_gtend_disp_shown = on;
    return SetDispMask((unsigned char)(on != 0));
}
