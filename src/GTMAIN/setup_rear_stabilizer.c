extern int g_gtmain_setup_stabilizer_rear;
extern char g_gtmain_setup_stabilizer_item[];
extern unsigned char k_gtmain_car_part_slot_offsets[];
extern int g_gtmain_tune_active_part_id;
extern char g_gtmain_tune_car_spec_ptr[];
extern int g_gtmain_tune_car_record_ptr;
int car_db_section_ptr();
int setup_value_to_level();

int setup_load_rear_stabilizer(void)
{
    int category;
    unsigned short part;
    int step;
    int rec_end;
    int scaled;
    unsigned char flags;

    category = *(short *)&g_gtmain_tune_active_part_id;
    part = *(unsigned short *)(g_gtmain_tune_car_record_ptr + *(unsigned char *)(((int)k_gtmain_car_part_slot_offsets - 15) + category));
    if (part != 0) {
        rec_end = ((part << 1) + part << 3) + car_db_section_ptr(0x20);
        scaled = setup_value_to_level(*(unsigned char *)(rec_end - 0x16), *(unsigned char *)(rec_end - 0x15), *(unsigned char *)(*(int *)&g_gtmain_tune_car_spec_ptr + 0x7b), *(unsigned char *)(rec_end - 0x17));
        flags = *(unsigned char *)g_gtmain_setup_stabilizer_item;
        step = scaled + 1;
        *(char *)g_gtmain_setup_stabilizer_item = (char)(flags & 0x1f);
    } else {
        step = 0;
    }
    *(short *)&g_gtmain_setup_stabilizer_rear = step;
    return 1;
}
