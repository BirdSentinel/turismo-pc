#include "part_table.h"
unsigned int k_gtmain_part_cmd_body_spec[7] = { 0x01000057, 0x01000488, 0x01000889, 0x01500c45, 0x01003d18, 0x0100407c, 0x00000000 };
unsigned int k_gtmain_part_cmd_brakes[4] = { 0x01000060, 0x01000461, 0x01000863, 0x00000000 };
unsigned int k_gtmain_part_cmd_clutch[7] = { 0x0200002b, 0x0200042c, 0x02000864, 0x02000c65, 0x01001033, 0x0100148b, 0x00000000 };
unsigned int k_gtmain_part_cmd_flywheel[5] = { 0x0200002b, 0x0200042c, 0x02000864, 0x02000c65, 0x00000000 };
unsigned int k_gtmain_part_cmd_gearbox[2] = { 0x0100002a, 0x00000000 };
unsigned int k_gtmain_part_cmd_lightweight[2] = { 0x0210005a, 0x00000000 };
unsigned int k_gtmain_part_cmd_driveshaft[4] = { 0x0200002c, 0x02000464, 0x02000865, 0x00000000 };
unsigned int k_gtmain_part_cmd_racing_mod[6] = { 0x01100014, 0x01100816, 0x0110100c, 0x02101c5a, 0x01001862, 0x00000000 };
unsigned int k_gtmain_part_cmd_suspension[11] = { 0x01000072, 0x01000476, 0x01000874, 0x01000c78, 0x01001070, 0x0100147e, 0x01001882, 0x01001c80, 0x01002084, 0x0100247c, 0x00000000 };
unsigned int k_gtmain_part_cmd_tires[5] = { 0x01900086, 0x01900087, 0x01a0086a, 0x01a0086b, 0x00000000 };
static unsigned int k_gtmain_part_cmd_tire_compound[21] = {
    16777356, 16778374, 20973850, 20983084, 24137870, 25203888, 25223363, 23145724, 20013406,
    20019556, 16879757, 16880775, 21076259, 21085493, 24240287, 25306326, 25325801, 23248137,
    20115818, 20121968, 0,
};
static unsigned int k_gtmain_part_cmd_tire_load[7] = { 16777322, 16778342, 16779368, 16780395, 16781415, 16782441, 0 };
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
                sub = k_gtmain_part_cmd_tire_compound;
                idx = 36;
                goto do_sub;
            case 10:
                idx = 37;
                sub = k_gtmain_part_cmd_tire_load;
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
