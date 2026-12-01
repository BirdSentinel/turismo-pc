#include "part_table.h"
struct PartEntry {
    short type;
    short table;
    unsigned int *commands;
};

extern struct PartEntry k_gtos_car_part_apply_table[];
extern unsigned int k_gtos_gear_ratio_part_cmds[];
int copy_car_row(int, int);
void crt_memcpy(void *, void *, int);

static void build_car_params(char *dst, char *settings, struct DbHdr *db)
{
    struct PartEntry *part = k_gtos_car_part_apply_table;
    unsigned short *selection = (unsigned short *)settings;

    short type;
    int dispatch;
    int first = (unsigned short)part->type;

    type = first;
    if (first == 0)
        return;
    do {
        register int id __asm__("$6");
        id = *selection;
        if (id != 0) {
            struct Tab *table;
            char *data;
            dispatch = type;
            if (dispatch == 2) {
                id &= 0xfff;
            }
            table = (struct Tab *)((char *)db + db->ents[part->table].off);
            { register int idx __asm__("$2"); idx = id - 1; data = table->data + idx * table->stride; }
            switch (dispatch) {
            case 0:
                return;
            case 2:
                copy_car_row((int)dst, (int)data);
                break;
            case 1:
            apply:
                apply_part_commands(dst, data, part->commands, db);
                break;
            case 3:
            case 7:
                {
                    unsigned char delta = data[18];
                    int i;
                    for (i = 0; i < 16; i++) {
                        (dst + i)[52] += delta;
                    }
                    dst[50] += delta;
                    dst[49] += delta;
                }
                goto apply;
            case 4:
                dst[46] = settings[64];
                dst[47] = settings[77];
                break;
            case 5:
                crt_memcpy(dst + 26, settings + 46, 16);
                goto apply;
            case 6:
                *(short *)(dst + 384) = *(short *)(data + 20);
                goto apply;
            case 8:
                dst[136] = settings[65];
                dst[137] = settings[78];
                goto apply;
            case 9:
                dst[111] = settings[66];
                break;
            case 10:
                dst[123] = settings[79];
                break;
            case 11:
                dst[278] = settings[68];
                dst[108] = settings[67];
                dst[110] = settings[69];
                dst[115] = settings[70];
                dst[119] = settings[71];
                dst[117] = settings[72];
                dst[121] = settings[73];
                dst[279] = settings[81];
                dst[109] = settings[80];
                dst[122] = settings[82];
                dst[127] = settings[83];
                dst[131] = settings[84];
                dst[129] = settings[85];
                dst[133] = settings[86];
                goto apply;
            case 12:
                dst[45] = settings[63];
                apply_part_commands(dst, data, k_gtos_gear_ratio_part_cmds, db);
                goto apply;
            }
        }
        part++;
        selection++;
    } while ((dispatch = (type = part->type)) != 0);
}

static unsigned int k_gtos_gear_ratio_part_cmds[7] = { 0x01004578u, 0x01004979u, 0x01004d7au, 0x0100517bu, 0x0100557cu, 0x0100597du, 0x00000000u };

extern unsigned int g_gtos_part_cmd_0[];
static unsigned int g_gtos_part_cmd_1[17] = { 0x0210013eu, 0x02100540u, 0x02100942u, 0x02100d44u, 0x02101146u, 0x02101548u, 0x0210194au, 0x02101d4cu, 0x0210214eu, 0x02102550u, 0x02102952u, 0x02102d54u, 0x02103156u, 0x02103558u, 0x0210395au, 0x02103d5cu, 0x00000000u };
extern unsigned int g_gtos_part_cmd_2[];
extern unsigned int g_gtos_part_cmd_3[];
extern unsigned int g_gtos_part_cmd_4[];
extern unsigned int g_gtos_part_cmd_5[];
extern unsigned int g_gtos_part_cmd_6[];
extern unsigned int g_gtos_part_cmd_7[];
extern unsigned int g_gtos_part_cmd_8[];
extern unsigned int g_gtos_part_cmd_9[];
extern unsigned int g_gtos_part_cmd_10[];

static struct PartEntry k_gtos_car_part_apply_table[24] = {
    { 2, 13, 0 },
    { 1, 14, g_gtos_part_cmd_0 },
    { 3, 15, g_gtos_part_cmd_1 },
    { 1, 16, g_gtos_part_cmd_2 },
    { 4, 17, 0 },
    { 1, 18, g_gtos_part_cmd_3 },
    { 1, 19, g_gtos_part_cmd_1 },
    { 1, 20, g_gtos_part_cmd_1 },
    { 1, 21, g_gtos_part_cmd_1 },
    { 1, 22, g_gtos_part_cmd_4 },
    { 5, 23, g_gtos_part_cmd_5 },
    { 1, 24, g_gtos_part_cmd_1 },
    { 1, 25, g_gtos_part_cmd_6 },
    { 6, 26, g_gtos_part_cmd_1 },
    { 7, 27, g_gtos_part_cmd_1 },
    { 1, 28, g_gtos_part_cmd_1 },
    { 1, 29, g_gtos_part_cmd_7 },
    { 8, 30, g_gtos_part_cmd_8 },
    { 9, 31, 0 },
    { 10, 32, 0 },
    { 11, 33, g_gtos_part_cmd_9 },
    { 1, 34, g_gtos_part_cmd_10 },
    { 12, 35, g_gtos_part_cmd_1 },
    { 0, 0, 0 },
};
