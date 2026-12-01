#include "car_setup.h"

extern int g_gtmain_slider_stabilizer_front_min;
extern int g_gtmain_slider_stabilizer_front_max;
extern int g_gtmain_slider_stabilizer_front_val;
extern int g_gtmain_slider_stabilizer_rear_min;
extern int g_gtmain_slider_stabilizer_rear_max;
extern int g_gtmain_slider_stabilizer_rear_val;
extern unsigned char k_gtmain_car_part_slot_offsets[];
extern int g_gtmain_tune_car_record_ptr;
int car_db_section_ptr();

void setting_load_stabilizer(void)
{
    StabilizerPart *frontParts;
    StabilizerPart *rearParts;
    unsigned int frontOffset;
    TuneCar *car;
    unsigned int rearOffset;
    unsigned short frontId;
    unsigned short rearId;
    int frontIndex;
    int rearIndex;
    int value;
    int enabled;
    int max;

    frontParts = (StabilizerPart *)car_db_section_ptr(0x1f);
    rearParts = (StabilizerPart *)car_db_section_ptr(0x20);
    frontOffset = k_gtmain_car_part_slot_offsets[16];
    car = (TuneCar *)g_gtmain_tune_car_record_ptr;
    rearOffset = k_gtmain_car_part_slot_offsets[17];
    frontId = *(unsigned short *)((unsigned char *)car + frontOffset);
    rearId = *(unsigned short *)((unsigned char *)car + rearOffset);
    frontIndex = frontId - 1;
    rearIndex = rearId - 1;
    if (frontIndex >= 0) {
        value = car->stabilizer_f_level;
        max = frontParts[frontIndex].levels;
        enabled = 1;
    } else {
        value = -1;
        enabled = 0;
        max = 0;
    }
    *(short *)&g_gtmain_slider_stabilizer_front_val = value + 1;
    *(short *)&g_gtmain_slider_stabilizer_front_min = enabled;
    *(short *)&g_gtmain_slider_stabilizer_front_max = max;
    if (rearIndex >= 0) {
        value = ((TuneCar *)g_gtmain_tune_car_record_ptr)->stabilizer_r_level;
        max = rearParts[rearIndex].levels;
        enabled = 1;
    } else {
        value = -1;
        enabled = 0;
        max = 0;
    }
    *(short *)&g_gtmain_slider_stabilizer_rear_val = value + 1;
    *(short *)&g_gtmain_slider_stabilizer_rear_min = enabled;
    *(short *)&g_gtmain_slider_stabilizer_rear_max = max;
}

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_setup_front[], g_gtmain_str_setup_rear[];
#define DAMPER_FRONT g_gtmain_str_setup_front
#define DAMPER_REAR g_gtmain_str_setup_rear
#else
extern char k_gtmain_tune_str_front[], k_gtmain_tune_str_rear[];
#define DAMPER_FRONT k_gtmain_tune_str_front
#define DAMPER_REAR k_gtmain_tune_str_rear
#endif
struct DamperAdjustment {
    char *label;
    short min, max, value, flags, offset, pad;
};
struct DamperAdjustment g_gtmain_slider_stabilizer[2] = {
    { DAMPER_FRONT, 200, 600, 200, 0x5100, 0, 0 },
    { DAMPER_REAR, 200, 600, 200, 0x5100, 0, 0 },
};
asm("\t.globl g_gtmain_slider_stabilizer_front_min\ng_gtmain_slider_stabilizer_front_min = g_gtmain_slider_stabilizer + 4\n"
    "\t.globl g_gtmain_slider_stabilizer_front_max\ng_gtmain_slider_stabilizer_front_max = g_gtmain_slider_stabilizer + 6\n"
    "\t.globl g_gtmain_slider_stabilizer_front_val\ng_gtmain_slider_stabilizer_front_val = g_gtmain_slider_stabilizer + 8\n"
    "\t.globl g_gtmain_slider_stabilizer_rear_min\ng_gtmain_slider_stabilizer_rear_min = g_gtmain_slider_stabilizer + 20\n"
    "\t.globl g_gtmain_slider_stabilizer_rear_max\ng_gtmain_slider_stabilizer_rear_max = g_gtmain_slider_stabilizer + 22\n"
    "\t.globl g_gtmain_slider_stabilizer_rear_val\ng_gtmain_slider_stabilizer_rear_val = g_gtmain_slider_stabilizer + 24\n");
