/* The frame loop: calls a FrameLoop's callbacks every second vblank; a root counter 2
   event shortly after vblank starts drawing the finished frame. */
#include <sys/types.h>
#include <libapi.h>
#include "frame_loop.h"

static int s_gtend_draw_timer_pending = 0;
extern int g_gtend_draw_timer_ticks;
extern int g_gtend_draw_timer_event;
extern int g_gtend_frame_loop_vsync_total;
extern FrameLoop *g_gtend_active_frame_loop;
extern int g_gtend_frame_vblank_count;
void disp_draw_ot();
void disp_reset_envs();
void disp_begin_frame();
void disp_swap_buffers();
void vsync_list_add();
int event_open_enable();
void vsync_list_remove();
void event_disable_close();
int DrawSyncCallback();
void DrawSync();
int VSync();

static void frame_loop_draw_sync_noop(void)
{
}

int draw_timer_handler(void)
{
    g_gtend_draw_timer_ticks += 1;
    disp_draw_ot(1);
    StopRCnt(0xf2000002);
#ifdef VERSION_EU
    SetRCnt(0xf2000002, 0x4e20, 0x2000);
#else
    SetRCnt(0xf2000002, 0x1838, 0x2000);
#endif
    return 0;
}

int draw_timer_start(void)
{
#ifdef VERSION_EU
    SetRCnt(0xf2000002, 0x4e20, 0x1000);
#else
    SetRCnt(0xf2000002, 0x1838, 0x1000);
#endif
    ResetRCnt(0xf2000002);
    return StartRCnt(0xf2000002);
}

static void frame_loop_vsync_handler(void)
{
    g_gtend_frame_vblank_count++;
    g_gtend_frame_loop_vsync_total++;
    if (s_gtend_draw_timer_pending != 0) {
        s_gtend_draw_timer_pending--;
        draw_timer_start();
    }
}

int frame_loop_run(FrameLoop *loop)
{
    int v1;
    int vsync_node[4];
    int v3;
    int v2;
    int v4;
    int v5;
    int v6;
    void (*update)(void);
    int done;
    int (*is_done)(void);
    void (*draw)();

    v1 = (int)(char *)&g_gtend_frame_vblank_count;
    g_gtend_active_frame_loop = loop;
    g_gtend_frame_loop_vsync_total = 0;
    *(int *)v1 = 0;
    vsync_node[2] = (int)frame_loop_vsync_handler;
    vsync_node[3] = 0;
    vsync_list_add((int)&vsync_node);
    VSync(0);
    disp_reset_envs();
    DrawSyncCallback((int)frame_loop_draw_sync_noop);
#ifdef VERSION_EU
    SetRCnt(0xf2000002, 0x4e20, 0x2000);
#else
    SetRCnt(0xf2000002, 0x1838, 0x2000);
#endif
    ResetRCnt(0xf2000002);
    StopRCnt(0xf2000002);
    v2 = (int)(char *)&s_gtend_draw_timer_pending;
    *(int *)v2 = 0;
    v3 = event_open_enable(0xf2000002, 2, 0x1000, (int)draw_timer_handler);
    v4 = *(volatile int *)0x1f801814;
    g_gtend_draw_timer_event = v3;
#if defined(VERSION_US) || defined(VERSION_EU)
    if (v4 >= 0) {
        do {
        } while ((*(volatile int *)0x1f801814 & 0x80000000) == 0);
    } else {
        v5 = 0x1f800000;
    }
    do {
    } while ((*(volatile int *)0x1f801814 & 0x80000000) != 0);
#else
    if (v4 < 0) {
        do {
        } while ((*(volatile int *)0x1f801814 & 0x80000000) != 0);
    } else {
        v5 = 0x1f800000;
    }
    do {
    } while ((*(volatile int *)0x1f801814 & 0x80000000) == 0);
#endif
    *(volatile int *)v1 = 0;
    v6 = 2;
    for (;;) {
        disp_begin_frame(0);
        update = loop->update;
        if (update != 0) {
            update();
        }
        is_done = loop->is_done;
        if (is_done != 0) {
            done = is_done();
            if (done == 0) {
                goto L_80010e78;
            }
            break;
        } else {
L_80010e78: ;
            draw = loop->draw;
            if (draw != 0) {
                draw(0);
            }
            disp_swap_buffers(0);
            *(int *)v2 = v6;
            do {
            } while ((unsigned char)(*(volatile int *)v1 < 2) != 0);
            *(int *)v1 = 0;
            continue;
        }
    }
    DrawSync(0);
    vsync_list_remove((int)&vsync_node);
    StopRCnt(0xf2000002);
    event_disable_close(g_gtend_draw_timer_event);
    DrawSyncCallback(0);
    return done;
}
