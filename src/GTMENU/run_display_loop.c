/* The menu's frame loop: calls a LoopHooks table's routines around each
   frame's draw and flip until its is_done hook returns nonzero. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libetc.h>
#include "disp_state.h"
#include "vsync_list.h"
#include "display_loop.h"

extern char g_gtmenu_disp_state[];
extern int g_gtmenu_loop_vsync_hook;
extern int g_gtmenu_loop_vblank_count;
extern LoopHooks *g_gtmenu_loop_hooks_ptr;
extern int g_gtmenu_loop_frame_ticks;
void disp_draw_ot();
void disp_swap_buffers();
void disp_reset_and_apply();
void disp_begin_frame();
void loop_default_vsync_hook(void);
int loop_vsync_trampoline(void);
void vsync_cb_register();
void vsync_cb_unregister();

#if defined(VERSION_US)
void loop_idle_hook_us(void);
#elif defined(VERSION_EU)
void loop_idle_hook_eu(void);
#else
#endif

int run_display_loop(LoopHooks *hooks)
{
    volatile int *ticks;
    void (*vsync_hook)(void);
    DispState *disp;
    struct VSyncNode node;
    int ret;

    ticks = (volatile int *)&g_gtmenu_loop_frame_ticks;
    vsync_hook = hooks->vsync;
    disp = (DispState *)g_gtmenu_disp_state;
    g_gtmenu_loop_hooks_ptr = hooks;
    g_gtmenu_loop_vblank_count = 0;
    if (vsync_hook == 0) {
#if defined(VERSION_US)
        vsync_hook = loop_idle_hook_us;
#elif defined(VERSION_EU)
        vsync_hook = loop_idle_hook_eu;
#else
        vsync_hook = loop_default_vsync_hook;
#endif
    }
    g_gtmenu_loop_vsync_hook = (int)vsync_hook;
    *ticks = 0;
    node.fn = (void (*)(void))loop_vsync_trampoline;
    node.prio = 0;
    vsync_cb_register(&node);
    VSync(0);
    disp_reset_and_apply();
    for (;;) {
        if (hooks->begin != 0) {
            hooks->begin();
        }
        if (hooks->no_ot == 0) {
            disp_begin_frame(0);
        }
        if (hooks->tick != 0) {
            hooks->tick();
        }
        if (hooks->is_done != 0) {
            ret = hooks->is_done();
            if (ret != 0) {
                break;
            }
        }
        if (hooks->draw != 0) {
            hooks->draw(0);
        }
        if (hooks->reset_gpu == 0) {
            DrawSync(0);
        }
        if (hooks->drawn != 0) {
            hooks->drawn();
        }
        do {
        } while (*ticks < disp->vsync);
        if (hooks->wait_vblank != 0) {
            *ticks = 0;
            while (*ticks == 0) {
                if (hooks->idle != 0) {
                    hooks->idle();
                }
            }
        }
        *ticks = 0;
        if (hooks->reset_gpu != 0) {
            ResetGraph(1);
        }
        if (hooks->pre_flip != 0) {
            hooks->pre_flip();
        }
        disp_swap_buffers(0);
        if (hooks->post_flip != 0) {
            hooks->post_flip();
        }
        if (hooks->no_ot == 0) {
            disp_draw_ot(1);
        }
    }
    DrawSync(0);
    vsync_cb_unregister(&node);
    return ret;
}
