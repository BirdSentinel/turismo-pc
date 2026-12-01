/* Part command lists: copies or percentage-scales database fields into a car parameter block
   (bits 0-9 dst, 10-19 src, 20-23 width, 24-31 op: 1 copies, others scale). */
#include "part_table.h"

extern unsigned int part_cmd_tbl36[];
extern unsigned int part_cmd_tbl37[];
void *crt_memcpy();

void apply_part_commands(char *car, char *row, unsigned int *cmds, struct DbHdr *db)
{
    while (*cmds != 0) {
        unsigned int cmd = *cmds;
        char *dst = car + (cmd & 0x3ff);
        char *src = row + ((cmd >> 10) & 0x3ff);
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
                sub = part_cmd_tbl36;
                idx = 36;
                goto do_sub;
            case 10:
                idx = 37;
                sub = part_cmd_tbl37;
            do_sub:
                {
                    struct Tab *tab = (struct Tab *)((char *)db + db->ents[idx].off);
                    int stride = tab->stride;
                    apply_part_commands(car, tab->data + (*(short *)src - 1) * stride, sub, db);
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
        cmds++;
    }
}

unsigned int g_gtos_part_cmd_0[7] = { 0x01000057u, 0x01000488u, 0x01000889u, 0x01500c45u, 0x01003d18u, 0x0100407cu, 0x00000000u };
unsigned int g_gtos_part_cmd_2[4] = { 0x01000060u, 0x01000461u, 0x01000863u, 0x00000000u };
unsigned int g_gtos_part_cmd_3[7] = { 0x0200002bu, 0x0200042cu, 0x02000864u, 0x02000c65u, 0x01001033u, 0x0100148bu, 0x00000000u };
unsigned int g_gtos_part_cmd_4[5] = { 0x0200002bu, 0x0200042cu, 0x02000864u, 0x02000c65u, 0x00000000u };
unsigned int g_gtos_part_cmd_5[2] = { 0x0100002au, 0x00000000u };
unsigned int g_gtos_part_cmd_6[2] = { 0x0210005au, 0x00000000u };
unsigned int g_gtos_part_cmd_7[4] = { 0x0200002cu, 0x02000464u, 0x02000865u, 0x00000000u };
unsigned int g_gtos_part_cmd_8[6] = { 0x01100014u, 0x01100816u, 0x0110100cu, 0x02101c5au, 0x01001862u, 0x00000000u };
unsigned int g_gtos_part_cmd_9[11] = { 0x01000072u, 0x01000476u, 0x01000874u, 0x01000c78u, 0x01001070u, 0x0100147eu, 0x01001882u, 0x01001c80u, 0x01002084u, 0x0100247cu, 0x00000000u };
unsigned int g_gtos_part_cmd_10[5] = { 0x01900086u, 0x01900087u, 0x01a0086au, 0x01a0086bu, 0x00000000u };

static unsigned int part_cmd_tbl36[21] = {
    0x0100008cu, 0x01000486u, 0x0140091au, 0x01402d2cu, 0x0170508eu, 0x018094b0u, 0x0180e0c3u, 0x01612cfcu, 0x0131615eu, 0x01317964u, 0x0101908du, 0x01019487u, 0x01419923u, 0x0141bd35u, 0x0171e09fu, 0x018224d6u, 0x018270e9u, 0x0162bd09u, 0x0132f16au, 0x01330970u, 0x00000000u,
};

static unsigned int part_cmd_tbl37[7] = {
    0x0100006au, 0x01000466u, 0x01000868u, 0x01000c6bu, 0x01001067u, 0x01001469u, 0x00000000u,
};
