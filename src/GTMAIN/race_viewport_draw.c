/* Race screen: draws one viewport from the active camera (sky, course, cars, smoke, rear-view
   mirror); split 1 and 2 are the halves of the split screen, 0 the whole screen. */
#include "race_camera.h"

extern int g_gtmain_active_vis_block_idx;
extern char g_gtmain_dbg_disable_track_pass[2];
extern int g_gtmain_ot_cur_prio5_world;
extern char g_gtmain_mirror_render_enable;
extern int g_gtmain_ot_cur_prio6_bg;
extern int g_gtmain_active_camera_ptr;
extern int g_gtmain_back_buffer_idx;
void draw_sky();
int camera_is_forward_bumper();
void draw_race_cars();
int draw_course_blocks();
int draw_rear_view_mirror();
void draw_smoke_particles();
void draw_course_objects();
void draw_split_hud();
void *gtmain_add_draw_area();
void set_camera();
void set_depth_cue();

void draw_race_viewport(int split)
{
    RaceCamera *cam;
    int track_pos;
    int view;
    int h;
    int ofx;
    int ofy;
    int mask;
    int y;
    int x;

    cam = (RaceCamera *)g_gtmain_active_camera_ptr;
    track_pos = cam->track_pos;
    g_gtmain_active_vis_block_idx = track_pos;
    set_camera(0x1f800000, cam);
    set_depth_cue(0x1f800000, 0, 0x100, 0);
    view = 0x1f800000;
    h = *(unsigned short *)0x1f800020;
    ofx = *(int *)0x1f800018;
    __asm__ volatile ("ctc2 %0, $26" : : "r"(h));
    ofy = *(int *)0x1f80001c;
    __asm__ volatile ("ctc2 %0, $24" : : "r"(ofx));
    __asm__ volatile ("ctc2 %0, $25" : : "r"(ofy));
    draw_sky(0x1f800000, g_gtmain_ot_cur_prio6_bg, split);
    mask = draw_course_blocks(0x1f800000, g_gtmain_ot_cur_prio5_world, 0);
    if (g_gtmain_dbg_disable_track_pass[0] == 0) {
        draw_course_objects(0x1f800000, mask);
    }
    draw_race_cars(view);
    draw_smoke_particles();
    if (split != 0) {
        if (cam->hide_hud == 0) {
            draw_split_hud(split - 1, cam->car);
        }
        y = 0 - (g_gtmain_back_buffer_idx == split - 1) & 0xf0;
        x = y << 0xb;
        if (split == 1) {
            y += 0x78;
            x = y << 0xb;
        }
        gtmain_add_draw_area(g_gtmain_ot_cur_prio6_bg + 4, x, y << 0xa, (y + 0x77 & 0x1ff) << 0xa | 0x13f);
    }
    if (g_gtmain_mirror_render_enable != 0) {
        if (camera_is_forward_bumper() != 0) {
            draw_rear_view_mirror(view);
        }
    }
}
