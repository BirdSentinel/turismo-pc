#ifndef REPLAY_H
#define REPLAY_H

/* A held replay: header fields, then the recording; its stored
   size is 0x356 + length rounded up to 4.  A 2P battle keeps one per player. */
typedef struct {
    unsigned char header_before_mode[0x331];
    unsigned char mode;         /* game mode */
    unsigned char between_mode_and_length[0x34c - 0x332];
    unsigned short length;
    unsigned char recording_body[0x2354 - 0x34e];
} Replay;

extern Replay replays[2];
extern Replay ghost_replay;     /* replays[1] under its own symbol: a loaded ghost, or player 2's replay */

int replay_size(Replay *replay);
void replay_copy_in(Replay *replay, char *src, int size);

#endif
