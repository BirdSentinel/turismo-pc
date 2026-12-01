#include "car_view.h"

struct OtNode {
    struct OtNode *prev;
    struct OtNode *next;
    int prio;
    int len;
    int *ot[2];
    int *cur;
};

extern struct OtNode g_gtmain_ot_node_prio1_overlay, g_gtmain_ot_node_prio5_world, g_gtmain_ot_node_prio2_hud, g_gtmain_ot_node_prio4_mirror, g_gtmain_ot_node_prio6_bg;
extern int replay_mode, frame_rate_mode;
extern char g_gtmain_split_screen_flag;
extern signed char g_gtmain_prestart_gear_select;
extern unsigned char g_gtmain_mirror_render_enable;
extern char g_gtmain_session_settings[];
extern unsigned char g_gtmain_active_event_kind;
extern char g_gtmain_p1_camera_state[];
extern char g_gtmain_car_slots[];
extern char g_gtmain_p1_pad_state[], g_gtmain_p2_pad_state[];

int ot_register();
extern void ot_begin_frame(int);
extern void font_init_alias(int);
extern void load_font_page(int);
extern void load_race_tims();
extern void choice_box_init_transmission(void);
extern void camera_set_mode(void *, void *, unsigned int);
extern void set_license_orbit_camera(void);

void init_race_display(void)
{
    int mode;

    g_gtmain_ot_node_prio1_overlay.prio = 1;
    g_gtmain_ot_node_prio1_overlay.len = 1;
    ot_register((int)&g_gtmain_ot_node_prio1_overlay);
    g_gtmain_ot_node_prio2_hud.prio = 2;
    g_gtmain_ot_node_prio2_hud.len = 2;
    ot_register((int)&g_gtmain_ot_node_prio2_hud);
    g_gtmain_ot_node_prio4_mirror.prio = 4;
    g_gtmain_ot_node_prio4_mirror.len = 0x1062;
    ot_register((int)&g_gtmain_ot_node_prio4_mirror);
    g_gtmain_ot_node_prio5_world.prio = 5;
    g_gtmain_ot_node_prio5_world.len = 0x1060;
    ot_register((int)&g_gtmain_ot_node_prio5_world);
    g_gtmain_ot_node_prio6_bg.prio = 6;
    g_gtmain_ot_node_prio6_bg.len = 2;
    ot_register((int)&g_gtmain_ot_node_prio6_bg);
    ot_begin_frame(2);
#if defined(VERSION_US) || defined(VERSION_EU)
    load_font_page(5);
#else
    font_init_alias(5);
#endif
    load_race_tims();

    g_gtmain_split_screen_flag = 0;
    g_gtmain_mirror_render_enable = 1;
    g_gtmain_prestart_gear_select = 0;
    if (!replay_mode) {
        switch (g_gtmain_active_event_kind) {
        case 1:
            if ((unsigned char)g_gtmain_session_settings[0] == 1)
                break;
        case 5:
            g_gtmain_prestart_gear_select = 1;
            choice_box_init_transmission();
            break;
        case 2:
            g_gtmain_split_screen_flag = 1;
            break;
        }
    }

    switch (g_gtmain_active_event_kind) {
    case 1:
        if (frame_rate_mode >= 2)
            break;
    case 2:
    case 4:
    case 5:
        g_gtmain_mirror_render_enable = 0;
        break;
    }

    {
        char *p0 = g_gtmain_p1_camera_state;
        char *q0 = g_gtmain_car_slots;
        char *p1, *q1;
        init_camera(p0, q0, g_gtmain_p1_pad_state);
        p1 = p0 + 276;
        q1 = q0 + 3380;
        init_camera(p1, q1, g_gtmain_p2_pad_state);
        mode = 2;
        if (replay_mode) {
#if defined(VERSION_US) || defined(VERSION_EU)
            if (g_gtmain_active_event_kind != 2) {
#endif
                *(short *)(p0 + 248) = 1;
                *(short *)(g_gtmain_p1_camera_state + 276 + 248) = 1;
#if defined(VERSION_US) || defined(VERSION_EU)
            }
#endif
            mode = 1;
        }
        camera_set_mode(q0, p0, mode);
        camera_set_mode(q1, p1, mode);
    }
    set_license_orbit_camera();
}
