#ifndef GTMENU_USED_CAR_LOT_H
#define GTMENU_USED_CAR_LOT_H

/* The used-car lot table: per sale cycle, the offset from the table's start to that cycle's
 * maker lists. */
typedef struct {
    char header_padding[0xe];
    short cycle_count;
    int cycle_offsets[1];
} UsedCarLot;

#endif
