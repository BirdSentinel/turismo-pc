#ifndef ORDERING_TABLE_H
#define ORDERING_TABLE_H

#include <sys/types.h>

/* The two ordering tables have matching slices in list order.
 * Lengths and capacities count ordering-table words. */
struct OtNode {
    struct OtNode *prev;
    struct OtNode *next;
    int prio;
    int len;
    u_long *ot[2];
    u_long *cur;
};

struct OtPool {
    struct OtNode *head;
    u_long *ot[2];
    unsigned int used;
    unsigned int limit;
};

#endif
