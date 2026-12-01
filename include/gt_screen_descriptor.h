#ifndef GTMAIN_SCREEN_DESCRIPTOR_H
#define GTMAIN_SCREEN_DESCRIPTOR_H

/*
 * A screen on the menu screen stack: update runs each frame and returns the
 * stack action, init runs when the screen is pushed, resume when a pop
 * uncovers it again.
 */
struct GTScreenDescriptor {
    int flags;
    char *title;
    int (*update)();
    int (*draw)();
    int (*init)();
    int (*resume)();
    char banner_palette;
};

#endif
