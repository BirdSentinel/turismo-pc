#ifndef MDEC_SLICE_H
#define MDEC_SLICE_H

/* A picture the MDEC decodes one 16-pixel column (slice) at a time.  x, y,
   w, h are the RECT each slice is loaded to, in VRAM halfwords. */
typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
    unsigned char state;        /* 0 decoding, 1 idle, 2 stop requested */
    unsigned char is24;
    unsigned short slice_words;
    unsigned short slices;
    unsigned short slices_left;
    int slice_buf[2];
    void (*callback)(void);
} MdecSlice;

#endif
