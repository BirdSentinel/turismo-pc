#ifdef VERSION_US
/* North American frame loop: runs a FrameLoop's callbacks once per displayed
   frame until its is_done callback returns nonzero. */
#include <sys/types.h>
#include <libetc.h>
#include "video.h"
#include "frame_loop.h"

extern int g_gtmain_loop_vsync_cb;
extern int g_gtmain_loop_total_ticks;
extern int g_gtmain_us_loop_scene_desc;
extern int g_gtmain_loop_frame_ticks;
void frame_loop_noop_vsync_us(void);
int frame_loop_vsync_cb();
void ot_begin_frame();
void video_reset_alias();
void video_flip_alias();
void video_draw_ot_alias();
void vsync_list_add();
void vsync_list_remove();

int run_frame_loop_us(FrameLoop *loop)
{
    volatile int *ticks;
    void (*vsync)();
    DispState *disp;
    int vsync_node[4];
    void (*begin)();
    void (*update)();
    int done;
    int (*is_done)();
    void (*draw)();
    void (*after_sync)();
    int interval;
    void (*idle)();
    void (*before_flip)();
    void (*after_flip)();

    ticks = &g_gtmain_loop_frame_ticks;
    vsync = loop->vsync;
    disp = &g_gtmain_disp_state;
    g_gtmain_us_loop_scene_desc = (int)loop;
    g_gtmain_loop_total_ticks = 0;
    if (vsync == 0) {
        vsync = frame_loop_noop_vsync_us;
    }
    g_gtmain_loop_vsync_cb = (int)vsync;
    *ticks = 0;
    vsync_node[2] = (int)frame_loop_vsync_cb;
    vsync_node[3] = 0;
    vsync_list_add((int)&vsync_node);
    VSync(0);
    video_reset_alias();
    for (;;) {
        begin = loop->begin;
        if (begin != 0) {
            begin();
        }
        if (loop->no_ot == 0) {
            ot_begin_frame(0);
        }
        update = loop->update;
        if (update != 0) {
            update();
        }
        is_done = loop->is_done;
        if (is_done != 0) {
            done = is_done();
            if (done != 0) {
                break;
            }
        }
        draw = loop->draw;
        if (draw != 0) {
            draw(0);
        }
        if (loop->reset_gpu == 0) {
            DrawSync(0);
        }
        after_sync = loop->after_sync;
        if (after_sync != 0) {
            after_sync();
        }
        interval = disp->vsync;
        while (*ticks < interval) {
        }
        if (loop->wait_extra_vsync != 0) {
            *ticks = 0;
            while (*ticks == 0) {
                idle = loop->idle;
                if (idle != 0) {
                    idle();
                }
            }
        }
        *ticks = 0;
        if (loop->reset_gpu != 0) {
            ResetGraph(1);
        }
        before_flip = loop->before_flip;
        if (before_flip != 0) {
            before_flip();
        }
        video_flip_alias(0);
        after_flip = loop->after_flip;
        if (after_flip != 0) {
            after_flip();
        }
        if (loop->no_ot == 0) {
            video_draw_ot_alias(1);
        }
    }
    DrawSync(0);
    vsync_list_remove((int)&vsync_node);
    return done;
}
#endif
