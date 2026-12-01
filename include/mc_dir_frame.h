#ifndef MC_DIR_FRAME_H
#define MC_DIR_FRAME_H

/* Head of a memory card directory frame: sectors 1..15 describe blocks 1..15 (64 sectors each). */
typedef struct {
    int state;      /* 0x51: first block of a file */
    int size;
    short next;     /* next block of the file, -1 after its last */
    char name[22];
} McDirFrame;

#endif
