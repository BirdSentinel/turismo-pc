#ifndef GTEND_OT_LAYER_H
#define GTEND_OT_LAYER_H

/* An ordering-table layer: the draw list keeps layers sorted by priority and gives
   each ot_len entries of both frame buffers' tables; ot is the one being built. */
typedef struct OtLayer {
    struct OtLayer *prev;
    struct OtLayer *next;
    int priority;
    int ot_len;
    unsigned long *ot_buf[2];
    unsigned long *ot;
} OtLayer;

/* The draw list: its layers, both frame buffers' tables of limit entries,
   and how many entries the layers hold. */
typedef struct OtPool {
    OtLayer *head;
    unsigned long *ot_buf[2];
    unsigned int used;
    unsigned int limit;
} OtPool;

#endif
