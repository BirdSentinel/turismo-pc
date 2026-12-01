#ifndef GTOS_FRAME_LOOP_H
#define GTOS_FRAME_LOOP_H

/* The callbacks frame_loop_exec calls each frame, in field order from begin; a null
   one is skipped.  It returns is_done's first nonzero result. */
typedef struct FrameLoop {
    int (*vsync)(void);             /* called from the vertical-blank callback; null: none */
    void (*begin)(void);
    void (*update)(void);
    int (*is_done)(void);
    void (*draw)();
    void (*after_draw)(void);
    void (*idle)(void);             /* called while wait_vsync waits for the next vertical blank */
    void (*before_swap)(void);
    void (*after_swap)(void);
    unsigned char reset_gpu;        /* nonzero: no DrawSync after draw; ResetGraph(1) before the swap */
    unsigned char wait_vsync;       /* nonzero: wait one more vertical blank before the swap */
    unsigned char no_ot;            /* nonzero: the display's ordering tables are neither cleared nor drawn */
} FrameLoop;

int frame_loop_exec(FrameLoop *loop);

#endif
