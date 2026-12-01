#ifndef GTMENU_MENU_EVENT_H
#define GTMENU_MENU_EVENT_H

/* What the menu loop hands the current screen's event handler. */
typedef struct MenuEvent {
    int type;
    int param;   /* MENU_EVENT_DRAW: the ordering table; pad events: the port */
    int after_param_reserved;
    int buttons; /* inverted pad halfword: 0x1000 triangle, 0x2000 circle, 0x4000 cross, 0x8000 square */
} MenuEvent;

typedef enum {
    MENU_EVENT_DRAW = 3,
    MENU_EVENT_PAD_PRESS = 24,
    MENU_EVENT_PAD_RELEASE = 25,
    MENU_EVENT_PAD_REPEAT = 26
} MenuEventType;

#endif
