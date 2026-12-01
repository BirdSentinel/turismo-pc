#ifndef GTMENU_SAVE_LOAD_STATE_H
#define GTMENU_SAVE_LOAD_STATE_H

/* The save/load screen: mode 0 shows the load pages, any other mode the save pages. */
typedef struct {
    short wait;
    short cursor;
    short mode;
    short page;
    short slot;
    short card[3]; /* card request: channel, state, status */
    short before_checking_gap;
    short checking;
    int box[2][2];
    short ok_sound;
    short cancel_sound;
} SaveLoadState;

extern SaveLoadState g_gtmenu_saveload_state;

#endif
