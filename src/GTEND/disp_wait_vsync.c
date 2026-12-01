extern int g_gtend_disp[0x42];
extern int g_gtend_disp_vsync_mode;
void VSync(int);

void disp_wait_vsync(void)
{
    int *ds = g_gtend_disp;
    int m = g_gtend_disp_vsync_mode;

    if (m != 0) {
        if (m == 1) {
            VSync(0);
        } else {
            VSync(ds[0x104 / 4]);
        }
    }
}
