#ifndef BOOT_FRAME_LOOP_H
#define BOOT_FRAME_LOOP_H

/* The callbacks and flags boot_frame_loop_run works through once per frame; each
   callback may be null.  The loop returns is_done's first nonzero result. */
typedef struct {
    void (*vblank)(void);       /* called from the VSync hook every vblank */
    void (*frame_start)(void);
    void (*update)(void);
    int (*is_done)(void);
    void (*draw)();
    void (*draw_end)(void);
    void (*vblank_idle)(void);  /* called while wait_vblank waits for a vblank */
    void (*before_swap)(void);
    void (*after_swap)(void);
    unsigned char reset_gpu;    /* nonzero: ResetGraph(1) instead of DrawSync */
    unsigned char wait_vblank;  /* nonzero: also wait for the next vblank before the swap */
    unsigned char no_ot;        /* nonzero: no primitive buffer reset or OT draw */
} FrameLoop;

extern FrameLoop *g_boot_frame_loop;          /* the loop boot_frame_loop_run is running */
extern void (*g_boot_frame_vblank_cb)(void);  /* its vblank callback, or frame_loop_noop */
extern int g_boot_frame_vblank_count;         /* vblanks since the loop started */
extern int g_boot_frame_vsync_wait;           /* vblanks since the last swap */

int boot_frame_loop_run(FrameLoop *loop);
void frame_loop_vsync_cb(void);

#endif
