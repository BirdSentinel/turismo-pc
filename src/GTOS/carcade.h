#ifndef CARCADE_H
#define CARCADE_H

#include <sys/types.h>

/* Index of carcade.dat ("@(#)GT-ARC"). Entry offsets are sector-aligned;
   size and f8 are the packed and unpacked byte counts. */
typedef struct {
    u_long offset;
    int size;
    int f8;
} CarcadeEntry;

typedef struct {
    char tag[12];
    char after_tag_gap[2];
    short count;
    CarcadeEntry entries[1];
} CarcadeIndex;

enum {
    CARCADE_IDLE,
    CARCADE_START,
    CARCADE_READING,
    CARCADE_DONE
};

extern CarcadeIndex *g_gtos_carcade_index;
extern signed char g_gtos_carcade_read_state;

void carcade_read_index(void);
void carcade_read_entry(int entry, int buf);

#endif
