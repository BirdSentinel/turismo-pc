#ifndef VSYNC_LIST_H
#define VSYNC_LIST_H

/* A routine called every vertical blank; the list runs in ascending prio. */
typedef struct CbNode {
    struct CbNode *prev;
    struct CbNode *next;
    void (*fn)(void);
    unsigned int prio;
} CbNode;

#endif
