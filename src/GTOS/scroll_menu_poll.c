#include "scroll_menu.h"

void menu_play_sfx(int);
int menu_step_value(int, int, int, int, int, int, int);

int scroll_menu_poll(struct ScrollMenu *a0, unsigned short *a1)
{
    register struct ScrollMenu *m __asm__("$17") = a0;
    register unsigned short *p __asm__("$18") = a1;
    register unsigned char cur __asm__("$16") = m->selected;
    int r = -1;
    unsigned short btn;

    m->previous = cur;
    btn = p[2];
    if (btn & 0x9000) {
        r = -2;
    } else {
        if (btn & 0x6000) {
            int idx = (signed char)cur;
            __asm__("" : "=r"(idx) : "0"(idx));
            {
                register char *it __asm__("$2") = (char *)m->items;
                register int off __asm__("$3") = idx << 3;
                if ((*(unsigned char *)(it + off) & 0x40) == 0) {
                    r = idx;
                    goto done;
                }
            }
            menu_play_sfx(6);
        }
        m->selected = menu_step_value(p[2] | p[4], (signed char)cur, m->count, 16, 64, 0, m->wrap);
    }
done:
    return r;
}
