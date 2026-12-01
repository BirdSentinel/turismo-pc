#include "part_table.h"
int crt_memcpy();
struct PartEntry {
    short type;
    short table;
    unsigned int *commands;
};

static unsigned int k_gtmenu_partcmd_chassis[7] = { 0x01000057, 0x01000488, 0x01000889, 0x01500c45, 0x01003d18, 0x0100407c, 0x00000000 };
static unsigned int k_gtmenu_partcmd_brakes[4] = { 0x01000060, 0x01000461, 0x01000863, 0x00000000 };
static unsigned int k_gtmenu_partcmd_clutch[7] = { 0x0200002b, 0x0200042c, 0x02000864, 0x02000c65, 0x01001033, 0x0100148b, 0x00000000 };
static unsigned int k_gtmenu_partcmd_flywheel[5] = { 0x0200002b, 0x0200042c, 0x02000864, 0x02000c65, 0x00000000 };
static unsigned int k_gtmenu_partcmd_gearkit[2] = { 0x0100002a, 0x00000000 };
static unsigned int k_gtmenu_partcmd_weight_red[2] = { 0x0210005a, 0x00000000 };
static unsigned int k_gtmenu_partcmd_propshaft[4] = { 0x0200002c, 0x02000464, 0x02000865, 0x00000000 };
static unsigned int k_gtmenu_partcmd_racemod[6] = { 0x01100014, 0x01100816, 0x0110100c, 0x02101c5a, 0x01001862, 0x00000000 };
static unsigned int k_gtmenu_partcmd_suspension[11] = { 0x01000072, 0x01000476, 0x01000874, 0x01000c78, 0x01001070, 0x0100147e, 0x01001882, 0x01001c80, 0x01002084, 0x0100247c, 0x00000000 };
static unsigned int k_gtmenu_partcmd_tires[5] = { 0x01900086, 0x01900087, 0x01a0086a, 0x01a0086b, 0x00000000 };
unsigned int k_gtmenu_partcmd_tire_grip[21] = {
    16777356, 16778374, 20973850, 20983084, 24137870, 25203888, 25223363, 23145724, 20013406,
    20019556, 16879757, 16880775, 21076259, 21085493, 24240287, 25306326, 25325801, 23248137,
    20115818, 20121968, 0,
};
unsigned int k_gtmenu_partcmd_tire_tread[7] = { 16777322, 16778342, 16779368, 16780395, 16781415, 16782441, 0 };
static unsigned int k_gtmenu_partcmd_turbine[7] = { 16795000, 16796025, 16797050, 16798075, 16799100, 16800125, 0 };
static unsigned char k_gtmenu_partcmd_torque_curve[68] = {
    0x3e, 0x01, 0x10, 0x02, 0x40, 0x05, 0x10, 0x02, 0x42, 0x09, 0x10, 0x02, 0x44, 0x0d, 0x10, 0x02,
    0x46, 0x11, 0x10, 0x02, 0x48, 0x15, 0x10, 0x02, 0x4a, 0x19, 0x10, 0x02, 0x4c, 0x1d, 0x10, 0x02,
    0x4e, 0x21, 0x10, 0x02, 0x50, 0x25, 0x10, 0x02, 0x52, 0x29, 0x10, 0x02, 0x54, 0x2d, 0x10, 0x02,
    0x56, 0x31, 0x10, 0x02, 0x58, 0x35, 0x10, 0x02, 0x5a, 0x39, 0x10, 0x02, 0x5c, 0x3d, 0x10, 0x02,
    0x00, 0x00, 0x00, 0x00,
};
static struct PartEntry k_gtmenu_part_dispatch_table[24] = {
    { 2, 13, 0 },
    { 1, 14, k_gtmenu_partcmd_chassis },
    { 3, 15, (void *)&k_gtmenu_partcmd_torque_curve },
    { 1, 16, k_gtmenu_partcmd_brakes },
    { 4, 17, 0 },
    { 1, 18, k_gtmenu_partcmd_clutch },
    { 1, 19, (void *)&k_gtmenu_partcmd_torque_curve },
    { 1, 20, (void *)&k_gtmenu_partcmd_torque_curve },
    { 1, 21, (void *)&k_gtmenu_partcmd_torque_curve },
    { 1, 22, k_gtmenu_partcmd_flywheel },
    { 5, 23, k_gtmenu_partcmd_gearkit },
    { 1, 24, (void *)&k_gtmenu_partcmd_torque_curve },
    { 1, 25, k_gtmenu_partcmd_weight_red },
    { 6, 26, (void *)&k_gtmenu_partcmd_torque_curve },
    { 7, 27, (void *)&k_gtmenu_partcmd_torque_curve },
    { 1, 28, (void *)&k_gtmenu_partcmd_torque_curve },
    { 1, 29, k_gtmenu_partcmd_propshaft },
    { 8, 30, k_gtmenu_partcmd_racemod },
    { 9, 31, 0 },
    { 10, 32, 0 },
    { 11, 33, k_gtmenu_partcmd_suspension },
    { 1, 34, k_gtmenu_partcmd_tires },
    { 12, 35, (void *)&k_gtmenu_partcmd_torque_curve },
    { 0, 0, 0 },
};
asm("\t.globl\tk_gtmenu_part_carid_off_biased\nk_gtmenu_part_carid_off_biased = k_gtmenu_part_dispatch_table + 0xb1\n");
int copy_car_spec(int, int);
void build_tuned_car_spec(char *dst, char *settings, struct DbHdr *db)
{
    struct PartEntry *part = k_gtmenu_part_dispatch_table;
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
                copy_car_spec((int)dst, (int)data);
                break;
            case 1:
            apply:
                apply_part_commands(dst, data, part->commands, db);
                break;
            case 3:
            case 7:
                {
                    int delta = (unsigned char)data[18];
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
                apply_part_commands(dst, data, k_gtmenu_partcmd_turbine, db);
                goto apply;
            }
        }
        part++;
        selection++;
    } while ((dispatch = (type = part->type)) != 0);
}
asm("\t.rdata\n\t.align\t2\n\t.word\t0\n\t.text\n");
