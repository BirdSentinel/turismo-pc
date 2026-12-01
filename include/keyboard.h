#ifndef KEYBOARD_H
#define KEYBOARD_H

enum {
    KEYBOARD_FIRST_CHAR_ROW = 0,
    KEYBOARD_LAST_CHAR_ROW = 5,
    KEYBOARD_DONE_ROW,
    KEYBOARD_ROW_COUNT
};

enum {
    KEYBOARD_TEXT_FONT = 2,
    KEYBOARD_SLOT_FONT = 3
};

typedef struct KbState {
    signed char pos;
    signed char len;
    char before_str_padding[2];
    char *str;
    unsigned short width;
    unsigned short max_len;
    signed char col;
    signed char row;
} KbState;

#endif
