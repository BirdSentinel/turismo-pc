#ifndef VSYNC_LIST_H
#define VSYNC_LIST_H

/* A routine run every VSync; the list is kept in ascending prio order. */
struct VSyncNode {
    struct VSyncNode *prev;
    struct VSyncNode *next;
    void (*fn)(void);
    unsigned int prio;
};

extern struct VSyncNode *g_gtmain_vsync_cb_list_head;

#endif
