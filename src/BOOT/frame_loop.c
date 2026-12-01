/* The boot frame loop: runs a FrameLoop's callbacks once per frame, double-buffered,
   paced by a VSync hook that counts vblanks. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "disp_state.h"
#include "frame_loop.h"
#include "vsync_hook.h"

extern DispState g_boot_disp;
void frame_loop_noop(void);
void disp_reset_graph();
void disp_begin_frame();
void disp_swap_buffers();
void disp_draw_ot();
int VSync();

int boot_frame_loop_run(FrameLoop *loop)
{
    int *vblanks;
    void (*vblank)(void);
    DispState *disp;
    struct VSyncNode hook;
    void (*frame_start)(void);
    void (*update)(void);
    int done;
    int (*is_done)(void);
    void (*draw)();
    void (*draw_end)(void);
    int vsync;
    void (*vblank_idle)(void);
    void (*before_swap)(void);
    void (*after_swap)(void);

    vblanks = &g_boot_frame_vsync_wait;
    vblank = loop->vblank;
    disp = &g_boot_disp;
    g_boot_frame_loop = loop;
    g_boot_frame_vblank_count = 0;
    if (vblank == 0) {
        vblank = frame_loop_noop;
    }
    g_boot_frame_vblank_cb = vblank;
    *vblanks = 0;
    hook.fn = frame_loop_vsync_cb;
    hook.prio = 0;
    vsync_add_hook(&hook);
    VSync(0);
    disp_reset_graph();
    for (;;) {
        frame_start = loop->frame_start;
        if (frame_start != 0) {
            frame_start();
        }
        if (loop->no_ot == 0) {
            disp_begin_frame(0);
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
        draw_end = loop->draw_end;
        if (draw_end != 0) {
            draw_end();
        }
        vsync = disp->vsync;
        while (*(volatile int *)vblanks < vsync) {
        }
        if (loop->wait_vblank != 0) {
            *vblanks = 0;
            /* kept: the plain while form compiles differently; cause not established */
            for (;;) {
                if (*vblanks == 0) {
                    vblank_idle = loop->vblank_idle;
                    if (vblank_idle != 0) {
                        vblank_idle();
                    }
                    continue;
                }
                break;
            }
        }
        *vblanks = 0;
        if (loop->reset_gpu != 0) {
            ResetGraph(1);
        }
        before_swap = loop->before_swap;
        if (before_swap != 0) {
            before_swap();
        }
        disp_swap_buffers(0);
        after_swap = loop->after_swap;
        if (after_swap != 0) {
            after_swap();
        }
        if (loop->no_ot == 0) {
            disp_draw_ot(1);
        }
    }
    DrawSync(0);
    vsync_remove_hook(&hook);
    return done;
}
