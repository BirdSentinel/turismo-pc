/* The Western builds' setup screen: loads the front and rear stabilizer
   levels from the fitted stabilizer part. */
extern short g_gtmain_west_setup_stab_front;
extern unsigned char g_gtmain_west_setup_stab_flags[];
extern unsigned char k_gtmain_part_category_offset_alias[];
extern short g_gtmain_tune_active_slot_index;
extern unsigned char *g_gtmain_tune_car_setup_ptr;
extern int g_gtmain_tune_car_parts_ptr;
int car_db_section_ptr();
int setup_value_to_level();

int setup_load_front_stabilizer_west(void)
{
    unsigned short part;
    int step;
    unsigned char *rec;

    part = *(unsigned short *)(g_gtmain_tune_car_parts_ptr + k_gtmain_part_category_offset_alias[g_gtmain_tune_active_slot_index]);
    step = 0;
    if (part == 0) {
        g_gtmain_west_setup_stab_flags[0] |= 0x20;
    } else {
        rec = (unsigned char *)(part * 20 + car_db_section_ptr(0x1f));
        step = setup_value_to_level(rec[-0x12], rec[-0x11], g_gtmain_tune_car_setup_ptr[0x6f], rec[-0x13]) + 1;
        g_gtmain_west_setup_stab_flags[0] &= 0x1f;
    }
    g_gtmain_west_setup_stab_front = step;
    return 1;
}

extern short g_gtmain_west_setup_stab_rear;

int setup_load_rear_stabilizer(void)
{
    unsigned short part;
    int step;
    unsigned char *rec;

    part = *(unsigned short *)(g_gtmain_tune_car_parts_ptr + k_gtmain_part_category_offset_alias[g_gtmain_tune_active_slot_index]);
    if (part != 0) {
        rec = (unsigned char *)(part * 20 + car_db_section_ptr(0x20));
        step = setup_value_to_level(rec[-0x12], rec[-0x11], g_gtmain_tune_car_setup_ptr[0x7b], rec[-0x13]) + 1;
        g_gtmain_west_setup_stab_flags[0] &= 0x1f;
    } else {
        step = 0;
    }
    g_gtmain_west_setup_stab_rear = step;
    return 1;
}
