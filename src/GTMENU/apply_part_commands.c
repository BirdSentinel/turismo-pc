#include "part_table.h"
extern unsigned int k_gtmenu_partcmd_tire_grip[];
extern unsigned int k_gtmenu_partcmd_tire_tread[];
void crt_memcpy(void *, void *, int);

void apply_part_commands(char *a0, char *a1, unsigned int *a2, struct DbHdr *a3)
{
    while (*a2 != 0) {
        unsigned int cmd = *a2;
        char *dst = a0 + (cmd & 0x3ff);
        char *src = a1 + ((cmd >> 10) & 0x3ff);
        if ((cmd >> 24) == 1) {
            int len;
            switch ((cmd >> 20) & 0xf) {
            case 0:
                *dst = *src;
                len = 1;
                break;
            case 1:
                *(unsigned short *)dst = *(unsigned short *)src;
                len = 2;
                break;
            case 2:
                *(unsigned int *)dst = *(unsigned int *)src;
                len = 4;
                break;
            case 3:
                len = 6;
                break;
            case 5:
                len = 12;
                break;
            case 6:
                len = 13;
                break;
            case 7:
                len = 17;
                break;
            case 8:
                len = 19;
                break;
            case 9:
            {
                int idx;
                unsigned int *sub;
                sub = k_gtmenu_partcmd_tire_grip;
                idx = 36;
                goto do_sub;
            case 10:
                idx = 37;
                sub = k_gtmenu_partcmd_tire_tread;
            do_sub:
                {
                    struct Tab *tab = (struct Tab *)((char *)a3 + a3->ents[idx].off);
                    int stride = tab->stride;
                    apply_part_commands(a0, tab->data + (*(short *)src - 1) * stride, sub, a3);
                }
            }
            case 4:
            default:
                len = 0;
                break;
            }
            if (len >= 5) {
                crt_memcpy(dst, src, len);
            }
        } else {
            unsigned int mult = *(unsigned char *)src;
            if (((cmd >> 20) & 0xf) == 0) {
                *(unsigned char *)dst = (unsigned int)(*(unsigned char *)dst * mult) / 100;
            } else {
                *(unsigned short *)dst = (unsigned int)(*(unsigned short *)dst * mult) / 100;
            }
        }
        a2++;
    }
}
asm("\t.rdata\n\t.align\t2\n\t.word\t0\n\t.text\n");
