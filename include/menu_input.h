#ifndef MENU_INPUT_H
#define MENU_INPUT_H

/* Head of the current menu record: its first byte, then from +2 the pad state
   (held, newly pressed, released, auto-repeat). */
struct InputState {
    char active;
    char after_active_padding;
    unsigned short edge_mask;        /* a struct MenuInput begins here */
    unsigned short held;
    unsigned short pressed;
    unsigned short released;
    unsigned short repeated;
};

/* The pad state from +2 of an InputState, as the menu handlers take it. */
struct MenuInput {
    unsigned short edge_mask_and_held[2];
    unsigned short pressed;
    unsigned short released;
    unsigned short repeated;
};

#endif
