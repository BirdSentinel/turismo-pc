/* Selection and confirmation from the pad in a scroll menu. */
#include "menu_scroll.h"

void menu_play_sfx_gtmain(int);
extern int menu_step_cursor();
int scroll_menu_input(struct ScrollMenu *menu, unsigned short *pad)
{
    /* kept: the plain form compiles differently; cause not established */
    register struct ScrollMenu *m __asm__("$17") = menu;
    register unsigned short *keys __asm__("$18") = pad;
    register unsigned char current __asm__("$16") = m->selected;
    int result = SCROLL_MENU_NONE;
    unsigned short buttons;

    m->previous = current;
    buttons = keys[2];
    if (buttons & 0x9000) {
        result = SCROLL_MENU_CANCEL;
    } else {
        if (buttons & 0x6000) {
            int row = (signed char)current;
            __asm__("" : "=r"(row) : "0"(row));
            {
                register char *items __asm__("$2") = (char *)m->items;
                register int offset __asm__("$3") = row << 3;
                if ((*(unsigned char *)(items + offset) & 0x40) == 0) {
                    result = row;
                    goto done;
                }
            }
            menu_play_sfx_gtmain(6);
        }
        m->selected = menu_step_cursor(keys[2] | keys[4], (signed char)current, m->count, 16, 64, 0, m->wrap);
    }
done:
    return result;
}
asm("\t.globl\tscroll_menu_poll\nscroll_menu_poll = scroll_menu_input\n");
