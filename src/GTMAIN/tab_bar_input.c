typedef struct {
    unsigned char flags;
    char rest[11];
} MenuItem;

typedef struct {
    char count;
    char selected;
    char before_items_padding[6];
    MenuItem *items;
    unsigned char flags;
    char previous;
    char direction;
    char timer;
} MenuState;

typedef struct {
    unsigned short lead_unused[2];
    unsigned short pressed;
    unsigned short between_pressed_and_held_unused;
    unsigned short held;
} MenuButtons;

#if defined(VERSION_US) || defined(VERSION_EU)
void play_sfx_pan_west(int, int, int, int);
#define MENU_PLAY_SFX play_sfx_pan_west
#else
void play_sfx_pan(int, int, int, int);
#define MENU_PLAY_SFX play_sfx_pan
#endif

int tab_bar_input(MenuState *menu, MenuButtons *buttons)
{
    int mode = menu->flags & 31;
    char index = menu->selected;
    MenuItem *items = menu->items;
    int result = -1;
    unsigned short keys;
    int up, down;

    if (menu->direction) {
        if (++menu->timer >= 12) {
            menu->direction = 0;
            menu->timer = 0;
        }
    } else {
        menu->previous = index;
        keys = buttons->pressed;
        if (keys & 0x6000) {
            result = index;
        } else if (keys & 0x9000) {
            result = -2;
        } else {
            keys |= buttons->held;
            switch (mode) {
            case 1:
                up = keys & 0x10;
                down = keys & 0x40;
                break;
            case 0:
            default:
                up = keys & 0x80;
                down = keys & 0x20;
            }
            if (((up != 0) & (down != 0)) == 0) {
                if (up) {
                    MENU_PLAY_SFX(1, 0x4000, 0x40, 0);
                    switch (mode) {
                    case 0:
                        menu->direction = 1;
                        break;
                    case 1:
                        menu->direction = 3;
                        break;
                    }
                    do {
                        --index;
                        if (index < 0)
                            index = menu->count - 1;
                    } while (items[index].flags & 0x40);
                } else if (down) {
                    MENU_PLAY_SFX(1, 0x4000, 0x40, 0);
                    switch (mode) {
                    case 0:
                        menu->direction = 2;
                        menu->timer = 0;
                        break;
                    case 1:
                        menu->direction = 4;
                        menu->timer = 0;
                        break;
                    }
                    do {
                        ++index;
                        if (index >= menu->count)
                            index = 0;
                    } while (items[index].flags & 0x40);
                }
                menu->selected = index;
                if (menu->previous != index)
                    result = -3;
            }
        }
    }
    return result;
}
