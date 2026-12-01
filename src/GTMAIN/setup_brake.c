extern short g_gtmain_setup_brake_front;
extern short g_gtmain_setup_brake_rear;
extern unsigned char g_gtmain_setup_brake_item[];
extern unsigned char k_gtmain_car_part_slot_offsets[];
extern short g_gtmain_tune_active_part_id;
extern char g_gtmain_tune_car_spec_ptr[];
extern int g_gtmain_tune_car_record_ptr;
int car_db_section_ptr();
int setup_value_to_level();

int setup_load_brake(void)
{
    unsigned short part;
    unsigned char *rec;
    unsigned char **car;

    part = *(unsigned short *)(g_gtmain_tune_car_record_ptr + (k_gtmain_car_part_slot_offsets - 15)[g_gtmain_tune_active_part_id]);
    if (part != 0) {
        rec = (unsigned char *)(part * 28 + car_db_section_ptr(0x11));
        car = (unsigned char **)g_gtmain_tune_car_spec_ptr;
        g_gtmain_setup_brake_front = setup_value_to_level(rec[-0x1a], rec[-0x19], (*car)[0x2e], rec[-0x18]) + 1;
        g_gtmain_setup_brake_rear = setup_value_to_level(rec[-0x17], rec[-0x16], (*car)[0x2f], rec[-0x15]) + 1;
        g_gtmain_setup_brake_item[0] &= 0x1f;
    } else {
        g_gtmain_setup_brake_front = 0;
        g_gtmain_setup_brake_rear = 0;
        g_gtmain_setup_brake_item[0] |= 0x20;
    }
    return 2;
}
