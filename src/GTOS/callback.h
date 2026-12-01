#ifndef CALLBACK_H
#define CALLBACK_H

/* A per-frame callback, kept in a list ordered by ascending prio. */
typedef struct CbNode {
    struct CbNode *prev;
    struct CbNode *next;
    void (*fn)(void);
    unsigned int prio;
} CbNode;

#endif
