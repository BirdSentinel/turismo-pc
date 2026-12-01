#ifndef GTZIP_H
#define GTZIP_H

/* A 12-byte NUL-padded "@(#)GT-ZIP" tag, the unpacked size, then the LZ77 stream. */
typedef struct {
    char tag[12];
    int size;
    unsigned char data[1];
} GtZip;

#endif
