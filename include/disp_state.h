#ifndef DISP_STATE_H
#define DISP_STATE_H

/* The double-buffered display: disp[front] is shown while the GPU draws with
   draw[back]; a flip swaps the two. */
typedef struct {
    int mode;
    int flag;
    RECT rect[2];
    DISPENV disp[2];
    DRAWENV draw[2];
    int front;
    int back;
    int disp_mask;          /* nonzero while SetDispMask shows the display */
    int vsync;              /* a flip's wait: 0 none, 1 VSync(0), else VSync(vsync) */
} DispState;

#endif
