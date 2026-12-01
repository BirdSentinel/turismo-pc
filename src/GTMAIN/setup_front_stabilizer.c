extern short g_gtmain_setup_stabilizer_front;
extern char g_gtmain_setup_stabilizer_item[];
extern unsigned char k_gtmain_car_part_slot_offsets[];
extern short g_gtmain_tune_active_part_id;
extern char g_gtmain_tune_car_spec_ptr[];
extern int g_gtmain_tune_car_record_ptr;
int car_db_section_ptr();
int setup_value_to_level();

int setup_load_front_stabilizer(void)
{
    unsigned short n;
    int step;
    unsigned char *rec;

    n = *(unsigned short *)(g_gtmain_tune_car_record_ptr + (k_gtmain_car_part_slot_offsets - 15)[g_gtmain_tune_active_part_id]);
    step = 0;
    if (n == 0) {
        g_gtmain_setup_stabilizer_item[0] |= 0x20;
    } else {
        rec = (unsigned char *)(n * 24 + car_db_section_ptr(0x1f));
        step = setup_value_to_level(rec[-0x16], rec[-0x15], (*(unsigned char **)g_gtmain_tune_car_spec_ptr)[0x6f], rec[-0x17]) + 1;
        g_gtmain_setup_stabilizer_item[0] &= 0x1f;
    }
    g_gtmain_setup_stabilizer_front = step;
    return 1;
}
