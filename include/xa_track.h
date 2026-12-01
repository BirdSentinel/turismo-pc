#ifndef XA_TRACK_H
#define XA_TRACK_H

/* One XA track of the music file: its first sector, counted from the file's
   own, and its length in 2048-byte sectors. */
struct XaTrack {
    int offset;
    int sectors;
};

#endif
