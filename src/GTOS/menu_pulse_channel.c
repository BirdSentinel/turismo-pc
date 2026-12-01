#if defined(VERSION_US) || defined(VERSION_EU)
unsigned char k_gtos_ui_cursor_pulse_rgb[21][3] = {
    { 255, 255, 255 },
    { 245, 245, 245 },
    { 238, 238, 238 },
    { 220, 220, 220 },
    { 212, 212, 212 },
    { 204, 204, 204 },
    { 196, 196, 196 },
    { 188, 188, 188 },
    { 180, 180, 180 },
    { 172, 172, 172 },
    { 154, 154, 154 },
    { 140, 140, 140 },
    { 154, 154, 154 },
    { 180, 180, 180 },
    { 204, 204, 204 },
    { 224, 224, 224 },
    { 2, 2, 3 },
    { 3, 6, 6 },
    { 3, 3, 0 },
    { 4, 0, 4 },
    { 6, 6, 6 },
};
#else
unsigned char k_gtos_ui_cursor_pulse_rgb[21][3] = {
    { 255, 255, 255 },
    { 255, 255, 255 },
    { 238, 238, 238 },
    { 220, 220, 220 },
    { 202, 202, 202 },
    { 184, 184, 184 },
    { 166, 166, 166 },
    { 148, 148, 148 },
    { 130, 130, 130 },
    { 112, 112, 112 },
    { 94, 94, 94 },
    { 70, 70, 70 },
    { 116, 116, 116 },
    { 162, 162, 162 },
    { 192, 192, 192 },
    { 224, 224, 224 },
    { 2, 2, 3 },
    { 3, 6, 6 },
    { 3, 3, 0 },
    { 0, 3, 3 },
    { 6, 6, 6 },
};
#endif
static unsigned char g_gtos_ui_pulse_pad_const = 6;
extern signed char g_gtos_ui_pulse_frame;

int menu_pulse_channel(int channel, int scale)
{
    int idx;

    idx = g_gtos_ui_pulse_frame;
    switch (channel) {
    case 0:
        return scale * k_gtos_ui_cursor_pulse_rgb[idx][0] / 255;
    case 1:
        return scale * k_gtos_ui_cursor_pulse_rgb[idx][1] / 255;
    case 2:
    default:
        return scale * k_gtos_ui_cursor_pulse_rgb[idx][2] / 255;
    }
}
