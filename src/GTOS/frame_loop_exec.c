/* The frame loop: runs a FrameLoop's callbacks once per frame, paced by the vertical blank,
   until its is_done returns nonzero. */
#include <sys/types.h>
#include <libetc.h>
#include <libgte.h>
#include <libgpu.h>
#include "display.h"
#include "callback.h"
#include "frame_loop.h"

extern int g_gtos_frame_vsync_cb;
extern int g_gtos_frame_vsync_count;
extern FrameLoop *g_gtos_frame_loop_desc;
extern int g_gtos_frame_total_vsyncs;
#ifdef VERSION_US
void frame_loop_nop_cb_us(void);
#elif defined(VERSION_EU)
void frame_loop_nop_cb_eu(void);
#else
void frame_loop_nop_cb_jp(void);
#endif
int frame_loop_vsync_cb(void);
void disp_reset_graph();
void disp_begin_frame();
void disp_swap_buffers();
void disp_draw_ot();
void vsync_cb_register();
void vsync_cb_unregister();

int frame_loop_exec(FrameLoop *loop)
{
    int *vsyncs;
    int (*vsync)(void);
    DispState *ds;
    CbNode node;
    int vsync_wait;
    int result;

    vsyncs = &g_gtos_frame_total_vsyncs;
    vsync = loop->vsync;
    ds = &g_gtos_disp_state;
    g_gtos_frame_loop_desc = loop;
    g_gtos_frame_vsync_count = 0;
    if (vsync == 0) {
#ifdef VERSION_US
        vsync = (int (*)(void))frame_loop_nop_cb_us;
#elif defined(VERSION_EU)
        vsync = (int (*)(void))frame_loop_nop_cb_eu;
#else
        vsync = (int (*)(void))frame_loop_nop_cb_jp;
#endif
    }
    g_gtos_frame_vsync_cb = (int)vsync;
    *vsyncs = 0;
    node.fn = (void (*)(void))frame_loop_vsync_cb;
    node.prio = 0;
    vsync_cb_register(&node);
    VSync(0);
    disp_reset_graph();
    for (;;) {
        if (loop->begin != 0) {
            loop->begin();
        }
        if (loop->no_ot == 0) {
            disp_begin_frame(DISP_FRONT);
        }
        if (loop->update != 0) {
            loop->update();
        }
        if (loop->is_done != 0 && (result = loop->is_done()) != 0) {
            break;
        }
        if (loop->draw != 0) {
            loop->draw(0);
        }
        if (loop->reset_gpu == 0) {
            DrawSync(0);
        }
        if (loop->after_draw != 0) {
            loop->after_draw();
        }
        vsync_wait = ds->vsync;
        while (*(volatile int *)vsyncs < vsync_wait) {
        }
        if (loop->wait_vsync != 0) {
            *vsyncs = 0;
            /* kept: a while loop's exit test is copied below the body (jump.c duplicate_loop_exit_test); this test is not */
            for (;;) {
                if (*vsyncs == 0) {
                    if (loop->idle != 0) {
                        loop->idle();
                    }
                    continue;
                }
                break;
            }
        }
        *vsyncs = 0;
        if (loop->reset_gpu != 0) {
            ResetGraph(1);
        }
        if (loop->before_swap != 0) {
            loop->before_swap();
        }
        disp_swap_buffers(0);
        if (loop->after_swap != 0) {
            loop->after_swap();
        }
        if (loop->no_ot == 0) {
            disp_draw_ot(DISP_BACK);
        }
    }
    DrawSync(0);
    vsync_cb_unregister(&node);
    return result;
}
