#ifndef GTEND_FRAME_LOOP_H
#define GTEND_FRAME_LOOP_H

/* The callbacks frame_loop_run calls once per frame; it returns is_done's first
   nonzero result.  The 40-byte record's other words are zeroed and nothing reads them. */
typedef struct {
    int unused_lead_callbacks[2];
    void (*update)(void);
    int (*is_done)(void);
    void (*draw)();
    int unused_tail_callbacks[5];
} FrameLoop;

int frame_loop_run(FrameLoop *loop);

#endif
