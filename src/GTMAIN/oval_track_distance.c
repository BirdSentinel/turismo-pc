extern int g_gtmain_oval_frame_origin[3];
extern unsigned short g_gtmain_oval_frame_axis_x[4];
extern unsigned short g_gtmain_oval_frame_axis_y[4];

void oval_track_frame_set(int *a0, unsigned short *a1, unsigned short *a2)
{
    int i;
    for (i = 0; i < 3; i++) {
        g_gtmain_oval_frame_origin[i] = a0[i];
        g_gtmain_oval_frame_axis_x[i] = a1[i];
        g_gtmain_oval_frame_axis_y[i] = a2[i];
    }
}

int atan2_long(int, int);

int oval_track_distance(int *a0)
{
    int diff[3];
    int i;
    int x, y, r;
    long long tx, ty;

    for (i = 0; i < 3; i++)
        diff[i] = a0[i] - g_gtmain_oval_frame_origin[i];
    y = 0;
    x = 0;
    for (i = 0; i < 3; i++) {
        tx = (long long)(short)g_gtmain_oval_frame_axis_x[i] * diff[i];
        if (tx < 0)
            tx += 4095;
        x += tx >> 12;
        ty = (long long)(short)g_gtmain_oval_frame_axis_y[i] * diff[i];
        if (ty < 0)
            ty += 4095;
        y += ty >> 12;
    }
    if (x > 0x9fff)
        r = atan2_long(x - 0xa000, y) * 84 + 0xa000;
    else if (x <= -0xa000)
        r = (atan2_long(-(x + 0xa000), -y) + 2048) * 84 + 0x1e000;
    else if (y > 0) {
        r = x;
        if (r < 0)
            r += 0x7c000;
    } else
        r = 0x3e000 - x;
    return r << 4;
}
