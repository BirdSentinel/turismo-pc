#ifndef START_KIND_H
#define START_KIND_H

/* Byte 0 of the race start record: what started the race. */
enum {
    START_GTOS = 1,
    START_GTMENU = 2,
    START_REPLAY = 3,
    START_DEMO = 4
};

#endif
