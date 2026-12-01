/* Fitting a part to the tuned car: copy the part row's default settings into
   the car record, set the matching slider levels and print the result. */

#include <sys/types.h>
#include <stdio.h>
#include "car_setup.h"

extern unsigned char k_gtmain_car_part_slot_offsets[];
extern int g_gtmain_tune_active_part_id;
extern int g_gtmain_tune_car_record_ptr;
int car_db_section_ptr(int);
int setup_value_to_level_checked(int, int, int, int);


int setup_apply_suspension(void)
{
    short *category;
    TuneCar **car;
    int table;
    SuspensionPart *part;
    u_short part_no;
    int idx;
    int result;

    category = (short *)&g_gtmain_tune_active_part_id;
    table = car_db_section_ptr(*category);
    car = (TuneCar **)&g_gtmain_tune_car_record_ptr;
    part_no = *(u_short *)((u_char *)*car + k_gtmain_car_part_slot_offsets[*category - 15]);
    idx = part_no - 1;
    if (idx >= 0) {
        part = (SuspensionPart *)(idx * sizeof(SuspensionPart) + table);
        (*car)->spring_f = part->spring_f;
        (*car)->spring_r = part->spring_r;
        (*car)->ride_height_f = part->ride_height_f;
        (*car)->ride_height_r = part->ride_height_r;
        (*car)->camber_f = part->camber_f;
        (*car)->camber_r = part->camber_r;
        (*car)->damper_f_level = setup_value_to_level_checked(part->damper_f_range[0].min, part->damper_f_range[0].max, part->damper_f.f1_bump, part->damper_f_levels);
        (*car)->damper_r_level = setup_value_to_level_checked(part->damper_r_range[0].min, part->damper_r_range[0].max, part->damper_r.f1_bump, part->damper_r_levels);
        (*car)->damper_f.f1_bump = part->damper_f.f1_bump;
        (*car)->damper_f.f2_bump = part->damper_f.f2_bump;
        (*car)->damper_f.f1_rev = part->damper_f.f1_rev;
        (*car)->damper_f.f2_rev = part->damper_f.f2_rev;
        (*car)->damper_r.f1_bump = part->damper_r.f1_bump;
        (*car)->damper_r.f2_bump = part->damper_r.f2_bump;
        (*car)->damper_r.f1_rev = part->damper_r.f1_rev;
        (*car)->damper_r.f2_rev = part->damper_r.f2_rev;
        printf("---------------- CARINFMODIFY parameter -----------------\n");
        printf(" <CARINF___%d> parts No.<%d>  effects  as follows....\n", *category, part_no);
        printf("     Camber     F <%d>\n", (*car)->camber_f);
        printf("                R <%d>\n", (*car)->camber_r);
        printf("     RideHeight F <%d>\n", (*car)->ride_height_f);
        printf("                R <%d>\n", (*car)->ride_height_r);
        printf("     Spring     F <%d>\n", (*car)->spring_f);
        printf("                R <%d>\n", (*car)->spring_r);
        printf("     Damper F1Bump F <%d>\n", (*car)->damper_f.f1_bump);
        printf("            F2Bump F <%d>\n", (*car)->damper_f.f2_bump);
        printf("             F1Rev F <%d>\n", (*car)->damper_f.f1_rev);
        printf("             F2Rev F <%d>\n", (*car)->damper_f.f2_rev);
        printf("     Damper F1Bump R <%d>\n", (*car)->damper_r.f1_bump);
        printf("            F2Bump R <%d>\n", (*car)->damper_r.f2_bump);
        printf("             F1Rev R <%d>\n", (*car)->damper_r.f1_rev);
        printf("             F2Rev R <%d>\n", (*car)->damper_r.f2_rev);
        result = 0;
    } else {
        result = -1;
    }
    return result;
}


int setup_apply_front_stabilizer(void)
{
    short *category;
    TuneCar **car;
    int table;
    StabilizerPart *part;
    u_short part_no;
    int idx;
    int level;
    int result;

    category = (short *)&g_gtmain_tune_active_part_id;
    table = car_db_section_ptr(*category);
    car = (TuneCar **)&g_gtmain_tune_car_record_ptr;
    part_no = *(u_short *)((u_char *)*car + k_gtmain_car_part_slot_offsets[*category - 15]);
    idx = part_no - 1;
    if (idx >= 0) {
        part = (StabilizerPart *)(idx * sizeof(StabilizerPart) + table);
        level = setup_value_to_level_checked(part->range.min, part->range.max, part->stabilizer, part->levels);
        (*car)->stabilizer_f_level = level;
        (*car)->stabilizer_f = part->stabilizer;
        printf("---------------- CARINFMODIFY parameter -----------------\n");
        printf(" <CARINF___%d> parts No.<%d>  effects  as follows....\n", *category, part_no);
        printf("     Stabilizer F <%d> level<%d/%d>\n", (*car)->stabilizer_f, level + 1, part->levels);
        printf("                   min<%d> max<%d>\n", part->range.min, part->range.max);
        result = 1;
    } else {
        result = -1;
    }
    return result;
}


int setup_apply_rear_stabilizer(void)
{
    short *category;
    TuneCar **car;
    int table;
    StabilizerPart *part;
    u_short part_no;
    int idx;
    int level;
    int result;

    category = (short *)&g_gtmain_tune_active_part_id;
    table = car_db_section_ptr(*category);
    car = (TuneCar **)&g_gtmain_tune_car_record_ptr;
    part_no = *(u_short *)((u_char *)*car + k_gtmain_car_part_slot_offsets[*category - 15]);
    idx = part_no - 1;
    if (idx >= 0) {
        part = (StabilizerPart *)(idx * sizeof(StabilizerPart) + table);
        level = setup_value_to_level_checked(part->range.min, part->range.max, part->stabilizer, part->levels);
        (*car)->stabilizer_r_level = level;
        (*car)->stabilizer_r = part->stabilizer;
        printf("---------------- CARINFMODIFY parameter -----------------\n");
        printf(" <CARINF___%d> parts No.<%d>  effects  as follows....\n", *category, part_no);
        printf("     Stabilizer R <%d> level<%d/%d>\n", (*car)->stabilizer_r, level + 1, part->levels);
        printf("                   min<%d> max<%d>\n", part->range.min, part->range.max);
        result = 2;
    } else {
        result = -1;
    }
    return result;
}


int setup_apply_brake(void)
{
    short *category;
    TuneCar **car;
    int table;
    BrakePart *part;
    u_short part_no;
    int idx;
    int level;
    int result;

    category = (short *)&g_gtmain_tune_active_part_id;
    table = car_db_section_ptr(*category);
    car = (TuneCar **)&g_gtmain_tune_car_record_ptr;
    part_no = *(u_short *)((u_char *)*car + k_gtmain_car_part_slot_offsets[*category - 15]);
    idx = part_no - 1;
    if (idx >= 0) {
        printf("---------------- CARINFMODIFY parameter -----------------\n");
        printf(" <CARINF___%d> parts No.<%d>  effects  as follows....\n", *category, part_no);
        part = (BrakePart *)(idx * sizeof(BrakePart) + table);
        level = setup_value_to_level_checked(part->brake_f_range.min, part->brake_f_range.max, part->brake_f, part->brake_f_levels);
        (*car)->brake_f_level = level;
        (*car)->brake_f = part->brake_f;
        printf("     ABS F <%d> level<%d/%d>\n", (*car)->brake_f, level + 1, part->brake_f_levels);
        printf("                   min<%d> max<%d>\n", part->brake_f_range.min, part->brake_f_range.max);
        level = setup_value_to_level_checked(part->brake_r_range.min, part->brake_r_range.max, part->brake_r, part->brake_r_levels);
        (*car)->brake_r_level = level;
        (*car)->brake_r = part->brake_r;
        printf("     ABS R <%d> level<%d/%d>\n", (*car)->brake_r, level + 1, part->brake_r_levels);
        printf("                   min<%d> max<%d>\n", part->brake_r_range.min, part->brake_r_range.max);
        result = 2;
    } else {
        result = -1;
    }
    return result;
}


int setup_apply_turbo(void)
{
    short *category;
    TuneCar **car;
    TurboPart *parts;
    u_short part_no;
    int idx;
    int result;

    category = (short *)&g_gtmain_tune_active_part_id;
    parts = (TurboPart *)car_db_section_ptr(*category);
    car = (TuneCar **)&g_gtmain_tune_car_record_ptr;
    part_no = *(u_short *)((u_char *)*car + k_gtmain_car_part_slot_offsets[*category - 15]);
    idx = part_no - 1;
    if (idx >= 0) {
        (*car)->wastegate = parts[idx].wastegate;
        printf("---------------- CARINFMODIFY parameter -----------------\n");
        printf(" <CARINF___%d> parts No.<%d>  effects  as follows....\n", *category, part_no);
        printf("     WasteGate <%d>\n", (*car)->wastegate);
        result = 3;
    } else {
        result = -1;
    }
    return result;
}


int setup_apply_gear_ratios(void)
{
    short *category;
    TuneCar **car;
    int table;
    GearPart *part;
    TuneCar *tuned;
    u_short part_no;
    int idx;
    int result;

    category = (short *)&g_gtmain_tune_active_part_id;
    table = car_db_section_ptr(*category);
    car = (TuneCar **)&g_gtmain_tune_car_record_ptr;
    part_no = *(u_short *)((u_char *)*car + k_gtmain_car_part_slot_offsets[*category - 15]);
    idx = part_no - 1;
    if (idx >= 0) {
        part = (GearPart *)(idx * sizeof(GearPart) + table);
        (*car)->gear_count = part->gear_count;
        tuned = *car;
        tuned->gear_ratio[0] = part->gear_ratio[0];
        tuned->gear_ratio[1] = part->gear_ratio[1];
        tuned->gear_ratio[2] = part->gear_ratio[2];
        tuned->gear_ratio[3] = part->gear_ratio[3];
        tuned->gear_ratio[4] = part->gear_ratio[4];
        tuned->gear_ratio[5] = part->gear_ratio[5];
        tuned->gear_ratio[6] = part->gear_ratio[6];
        tuned->gear_ratio[7] = part->gear_ratio[7];

        /* kept: the plain form compiles differently; cause not established */
        printf("---------------- CARINFMODIFY parameter -----------------\n", tuned);
        printf(" <CARINF___%d> parts No.<%d>  effects  as follows....\n", *category, part_no);

        printf("          gear <%d>\n", (*car)->gear_count);
        printf("           1st <%d>\n", (*car)->gear_ratio[0]);
        printf("           2nd <%d>\n", (*car)->gear_ratio[1]);
        printf("           3rd <%d>\n", (*car)->gear_ratio[2]);
        printf("           4th <%d>\n", (*car)->gear_ratio[3]);
        printf("           5th <%d>\n", (*car)->gear_ratio[4]);
        printf("           6th <%d>\n", (*car)->gear_ratio[5]);
        printf("           7th <%d>\n", (*car)->gear_ratio[6]);
        printf("         final <%d>\n", (*car)->gear_ratio[7]);
        result = 4;
    } else {
        result = -1;
    }
    return result;
}


int setup_apply_aero(void)
{
    short *category;
    TuneCar **car;
    int table;
    AeroPart *part;
    u_short part_no;
    int idx;
    int result;

    category = (short *)&g_gtmain_tune_active_part_id;
    table = car_db_section_ptr(*category);
    car = (TuneCar **)&g_gtmain_tune_car_record_ptr;
    part_no = *(u_short *)((u_char *)*car + k_gtmain_car_part_slot_offsets[*category - 15]);
    idx = part_no - 1;
    if (idx >= 0) {
        part = (AeroPart *)(idx * sizeof(AeroPart) + table);
        (*car)->downforce_f = part->downforce_f;
        (*car)->downforce_r = part->downforce_r;
        printf("---------------- CARINFMODIFY parameter -----------------\n");
        printf(" <CARINF___%d> parts No.<%d>  effects  as follows....\n", *category, part_no);
        printf("          Cl F <%d>\n", (*car)->downforce_f);
        printf("             R <%d>\n", (*car)->downforce_r);
        result = 5;
    } else {
        result = -1;
    }
    return result;
}
