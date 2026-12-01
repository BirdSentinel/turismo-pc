#include "part_table.h"
extern void * crt_memcpy();
struct PartEntry {
    short type;
    short table;
    unsigned int *commands;
};

extern unsigned int k_gtmain_part_cmd_body_spec[7];
extern unsigned int k_gtmain_part_cmd_brakes[4];
extern unsigned int k_gtmain_part_cmd_clutch[7];
extern unsigned int k_gtmain_part_cmd_flywheel[5];
extern unsigned int k_gtmain_part_cmd_gearbox[2];
extern unsigned int k_gtmain_part_cmd_lightweight[2];
extern unsigned int k_gtmain_part_cmd_driveshaft[4];
extern unsigned int k_gtmain_part_cmd_racing_mod[6];
extern unsigned int k_gtmain_part_cmd_suspension[11];
extern unsigned int k_gtmain_part_cmd_tires[5];
static unsigned int k_gtmain_part_cmd_turbo_boost[7] = { 16795000, 16796025, 16797050, 16798075, 16799100, 16800125, 0 };
static unsigned char k_gtmain_part_cmd_torque_curve[68] = {
    0x3e, 0x01, 0x10, 0x02, 0x40, 0x05, 0x10, 0x02, 0x42, 0x09, 0x10, 0x02, 0x44, 0x0d, 0x10, 0x02,
    0x46, 0x11, 0x10, 0x02, 0x48, 0x15, 0x10, 0x02, 0x4a, 0x19, 0x10, 0x02, 0x4c, 0x1d, 0x10, 0x02,
    0x4e, 0x21, 0x10, 0x02, 0x50, 0x25, 0x10, 0x02, 0x52, 0x29, 0x10, 0x02, 0x54, 0x2d, 0x10, 0x02,
    0x56, 0x31, 0x10, 0x02, 0x58, 0x35, 0x10, 0x02, 0x5a, 0x39, 0x10, 0x02, 0x5c, 0x3d, 0x10, 0x02,
    0x00, 0x00, 0x00, 0x00,
}; /* fallback: no type evidence */
static struct PartEntry k_gtmain_part_dispatch_table[24] = {
    { 2, 13, 0 },
    { 1, 14, k_gtmain_part_cmd_body_spec },
    { 3, 15, (void *)&k_gtmain_part_cmd_torque_curve },
    { 1, 16, k_gtmain_part_cmd_brakes },
    { 4, 17, 0 },
    { 1, 18, k_gtmain_part_cmd_clutch },
    { 1, 19, (void *)&k_gtmain_part_cmd_torque_curve },
    { 1, 20, (void *)&k_gtmain_part_cmd_torque_curve },
    { 1, 21, (void *)&k_gtmain_part_cmd_torque_curve },
    { 1, 22, k_gtmain_part_cmd_flywheel },
    { 5, 23, k_gtmain_part_cmd_gearbox },
    { 1, 24, (void *)&k_gtmain_part_cmd_torque_curve },
    { 1, 25, k_gtmain_part_cmd_lightweight },
    { 6, 26, (void *)&k_gtmain_part_cmd_torque_curve },
    { 7, 27, (void *)&k_gtmain_part_cmd_torque_curve },
    { 1, 28, (void *)&k_gtmain_part_cmd_torque_curve },
    { 1, 29, k_gtmain_part_cmd_driveshaft },
    { 8, 30, k_gtmain_part_cmd_racing_mod },
    { 9, 31, 0 },
    { 10, 32, 0 },
    { 11, 33, k_gtmain_part_cmd_suspension },
    { 1, 34, k_gtmain_part_cmd_tires },
    { 12, 35, (void *)&k_gtmain_part_cmd_torque_curve },
    { 0, 0, 0 },
};
int copy_car_base_spec(int, int);
void build_car_spec_from_parts(char *dst, char *settings, struct DbHdr *db)
{
    struct PartEntry *part = k_gtmain_part_dispatch_table;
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
                copy_car_base_spec((int)dst, (int)data);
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
                apply_part_commands(dst, data, k_gtmain_part_cmd_turbo_boost, db);
                goto apply;
            }
        }
        part++;
        selection++;
    } while ((dispatch = (type = part->type)) != 0);
}
