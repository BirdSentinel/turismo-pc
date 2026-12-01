#ifndef GTEND_CREDITS_H
#define GTEND_CREDITS_H

/* One line of the credits roll: y is its place down the roll, w its text width in
   its font, h the font's line height. */
typedef struct {
    int type, x, y, w, h, font;
    char *str;
} CreditItem;

/* The roll's phase once its last line is up: scrolling, holding, fading out. */
enum { CREDITS_SCROLL, CREDITS_HOLD, CREDITS_FADE };

#endif
