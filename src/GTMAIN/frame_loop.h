#ifndef GTMAIN_FRAME_LOOP_H
#define GTMAIN_FRAME_LOOP_H

/* The callbacks run_frame_loop calls each frame, in field order, until is_done
   returns nonzero; any may be null.  vsync runs from the VSync interrupt. */
typedef struct {
    void (*vsync)();
    void (*begin)();
    void (*update)();
    int (*is_done)();
    void (*draw)();
    void (*after_sync)();       /* after the frame's drawing has finished */
    void (*idle)();             /* while wait_extra_vsync waits */
    void (*before_flip)();
    void (*after_flip)();
    unsigned char reset_gpu;    /* ResetGraph(1) after the wait instead of DrawSync */
    unsigned char wait_extra_vsync;
    unsigned char no_ot;        /* the loop neither opens nor draws an ordering table */
} FrameLoop;

int run_frame_loop(FrameLoop *loop);
int run_frame_loop_us(FrameLoop *loop);
int run_frame_loop_eu(FrameLoop *loop);

#endif
