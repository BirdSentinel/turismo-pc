/* Arcade entry unlock: the first four are always open, the rest once all three of their
   results are set. */
#include "arcade_unlock.h"

extern unsigned char g_gtmain_arcade_records_bss[];

int arcade_entry_unlocked(int idx)
{
    int base;
    int flag, end;
    if (idx < 4) {
        return 1;
    }
    goto loop;
ret0:
    return 0;
loop:
    base = (int)(g_gtmain_arcade_records_bss + (idx << 2));
    flag = base + 2284;
    end = base + 2287;
    do {
        if (*(unsigned char *)flag == 0) {
            goto ret0;
        }
        flag++;
    } while (flag < end);
    return 1;
}
