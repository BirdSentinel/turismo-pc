extern int g_gtmain_slider_stabilizer_front_val;
extern int g_gtmain_slider_stabilizer_rear_val;
extern unsigned char k_gtmain_car_part_slot_offsets[];
extern int g_gtmain_tune_car_record_ptr;
int car_db_section_ptr();
int setup_level_to_value();

typedef struct {
    unsigned char before_steps_padding;
    unsigned char steps;
    unsigned char min;
    unsigned char max;
#if defined(VERSION_US) || defined(VERSION_EU)
    unsigned char tail_padding[16];
#else
    unsigned char tail_padding[20];
#endif
} SettingEntry;

void setting_save_stabilizer(void)
{
    SettingEntry *firstTable = (SettingEntry *)car_db_section_ptr(31);
    SettingEntry *secondTable = (SettingEntry *)car_db_section_ptr(32);
    int first = *(unsigned short *)((*(unsigned char **)&g_gtmain_tune_car_record_ptr) + (k_gtmain_car_part_slot_offsets[16])) - 1;
    int second = *(unsigned short *)((*(unsigned char **)&g_gtmain_tune_car_record_ptr) + (k_gtmain_car_part_slot_offsets[17])) - 1;

    int setting;
    if (first >= 0) {
        setting = (*(short *)&g_gtmain_slider_stabilizer_front_val) - 1;
        (*(unsigned char **)&g_gtmain_tune_car_record_ptr)[0x4b] = setting;
        (*(unsigned char **)&g_gtmain_tune_car_record_ptr)[0x42] = setup_level_to_value(((SettingEntry *)(first * sizeof(SettingEntry) + (unsigned char *)firstTable))->min, ((SettingEntry *)(first * sizeof(SettingEntry) + (unsigned char *)firstTable))->max, setting, ((SettingEntry *)(first * sizeof(SettingEntry) + (unsigned char *)firstTable))->steps);
    }
    if (second >= 0) {
        setting = (*(short *)&g_gtmain_slider_stabilizer_rear_val) - 1;
        (*(unsigned char **)&g_gtmain_tune_car_record_ptr)[0x58] = setting;
        (*(unsigned char **)&g_gtmain_tune_car_record_ptr)[0x4f] = setup_level_to_value(((SettingEntry *)(second * sizeof(SettingEntry) + (unsigned char *)secondTable))->min, ((SettingEntry *)(second * sizeof(SettingEntry) + (unsigned char *)secondTable))->max, setting, ((SettingEntry *)(second * sizeof(SettingEntry) + (unsigned char *)secondTable))->steps);
    }
}
