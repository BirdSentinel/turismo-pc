struct CarPreviewViewportRect {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
} __attribute__((aligned(4)));

short g_gtmenu_showroom_color_idx = 0;
unsigned short g_gtmenu_showroom_car_yaw = 0;
short g_gtmenu_showroom_cam_pitch = -96;
short g_gtmenu_showroom_cam_zoom = 0;

extern int loaded_car_index;
extern char g_gtmenu_showroom_render_active;
extern unsigned short g_gtmenu_car_preview_viewport[4];
extern int g_gtmenu_car_preview_flags;
int get_car_color_count_gtmenu();
int load_car(int, int, int);

void car_preview_rotate_yaw(int yaw_delta)
{
    g_gtmenu_showroom_car_yaw += yaw_delta;
}

void car_preview_set_viewport(unsigned short *viewport)
{
    g_gtmenu_car_preview_viewport[0] = viewport[0];
    g_gtmenu_car_preview_viewport[1] = viewport[1];
    g_gtmenu_car_preview_viewport[2] = viewport[2];
    g_gtmenu_car_preview_viewport[3] = viewport[3];
}

int car_preview_get_color_gtmenu(void)
{
    return g_gtmenu_showroom_color_idx;
}

void car_preview_set_color_gtmenu(int car_slot, int color_idx)
{
    g_gtmenu_showroom_color_idx = color_idx;
}

int car_preview_color_count_gtmenu(void)
{
    return get_car_color_count_gtmenu(loaded_car_index);
}

void car_preview_reset_flags(void)
{
    g_gtmenu_car_preview_flags = 0x10000000;
}

void car_preview_disable_shadow_gtmenu(void)
{
    g_gtmenu_car_preview_flags = 0;
}

void car_preview_set_distance_gtmenu(int distance)
{
    g_gtmenu_showroom_cam_zoom = distance;
}

int car_preview_get_distance_gtmenu(void)
{
    return g_gtmenu_showroom_cam_zoom;
}

int car_preview_prev_color_gtmenu(void)
{
    int v1;
    int v2;

    v1 = get_car_color_count_gtmenu(loaded_car_index);
    v2 = *(unsigned short *)&g_gtmenu_showroom_color_idx - 0x1;
    *(short *)&g_gtmenu_showroom_color_idx = v2;
    if (v2 << 0x10 < 0) {
        *(short *)&g_gtmenu_showroom_color_idx = v1;
    }
    return v1;
}

void car_preview_next_color_gtmenu(void)
{
    int v1;
    int v2;

    v1 = get_car_color_count_gtmenu(loaded_car_index);
    v2 = *(unsigned short *)&g_gtmenu_showroom_color_idx + 1;
    *(short *)&g_gtmenu_showroom_color_idx = v2;
    if ((unsigned char)(v2 << 0x10 >> 0x10 < v1) == 0) {
        *(short *)&g_gtmenu_showroom_color_idx = 0;
    }
}

void car_preview_open_gtmenu(int request, struct CarPreviewViewportRect r, int racing_mod, int load_flags)
{
    register char one __asm__("$3");

    if (r.x & 1) {
        r.x++;
    }
    *(struct CarPreviewViewportRect *)g_gtmenu_car_preview_viewport = r;
    load_car(request, racing_mod, load_flags);
    one = 1;
    g_gtmenu_showroom_render_active = one;
}

void car_preview_set_pitch_gtmenu(int pitch)
{
    g_gtmenu_showroom_cam_pitch = pitch;
}
