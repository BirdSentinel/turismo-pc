#include "car_setup.h"

extern int g_gtmain_slider_damper_front_val;
extern int g_gtmain_slider_damper_rear_val;
extern unsigned char k_gtmain_car_part_slot_offsets[];
extern int g_gtmain_tune_car_record_ptr;
int car_db_section_ptr();
int setup_level_to_value();

int car_db_section_ptr(int);
int setup_level_to_value(int, int, int, int);

void setting_save_damper(void)
{
    SuspensionPart *parts;
    SuspensionPart *part;
    TuneCar **car;
    unsigned int offset;
    int partId;
    int partOffset;
    int setting;
    int steps;

    parts = (SuspensionPart *)car_db_section_ptr(0x21);
    car = (TuneCar **)&g_gtmain_tune_car_record_ptr;
    offset = k_gtmain_car_part_slot_offsets[18];
    setting = *(short *)&g_gtmain_slider_damper_front_val - 1;
    partId = *(unsigned short *)((unsigned char *)*car + offset);
    (*car)->damper_f_level = setting;
    partOffset = (partId - 1) * (int)sizeof(*part);
    part = (SuspensionPart *)(partOffset + (int)parts);
    steps = part->damper_f_levels;
    (*car)->damper_f.f1_bump = setup_level_to_value(part->damper_f_range[0].min, part->damper_f_range[0].max, setting, steps);
    (*car)->damper_f.f2_bump = setup_level_to_value(part->damper_f_range[2].min, part->damper_f_range[2].max, setting, steps);
    (*car)->damper_f.f1_rev = setup_level_to_value(part->damper_f_range[1].min, part->damper_f_range[1].max, setting, steps);
    (*car)->damper_f.f2_rev = setup_level_to_value(part->damper_f_range[3].min, part->damper_f_range[3].max, setting, steps);
    setting = *(short *)&g_gtmain_slider_damper_rear_val - 1;
    (*car)->damper_r_level = setting;
    steps = part->damper_r_levels;
    (*car)->damper_r.f1_bump = setup_level_to_value(part->damper_r_range[0].min, part->damper_r_range[0].max, setting, steps);
    (*car)->damper_r.f2_bump = setup_level_to_value(part->damper_r_range[2].min, part->damper_r_range[2].max, setting, steps);
    (*car)->damper_r.f1_rev = setup_level_to_value(part->damper_r_range[1].min, part->damper_r_range[1].max, setting, steps);
    (*car)->damper_r.f2_rev = setup_level_to_value(part->damper_r_range[3].min, part->damper_r_range[3].max, setting, steps);
}
