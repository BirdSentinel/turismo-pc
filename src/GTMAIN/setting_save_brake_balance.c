typedef struct {
    unsigned char lead_padding[2];
    unsigned char front_min;
    unsigned char front_max;
    unsigned char front_steps;
    unsigned char rear_min;
    unsigned char rear_max;
    unsigned char rear_steps;
    unsigned char tail_padding[20];
} Part11Entry;

typedef struct {
    char *label;
    short min;
    short max;
    short value;
    short flags;
    short offset;
    short pad;
} SettingItem;

extern SettingItem g_gtmain_slider_brake_balance[2];
extern unsigned char k_gtmain_car_part_slot_offsets[];
extern int g_gtmain_tune_car_record_ptr;
int car_db_section_ptr(int);
int setup_level_to_value(int, int, int, int);

void setting_save_brake_balance(void)
{
    Part11Entry *parts;
    Part11Entry *part;
    unsigned char **car;
    unsigned int offset;
    int partIndex;
    int setting;
    int partOffset;

    parts = (Part11Entry *)car_db_section_ptr(17);
    car = (unsigned char **)&g_gtmain_tune_car_record_ptr;
    offset = k_gtmain_car_part_slot_offsets[2];
    partIndex = *(unsigned short *)(*car + offset) - 1;
    setting = g_gtmain_slider_brake_balance[0].value - 1;
    (*car)[0x4a] = setting;
    partOffset = partIndex * (int)sizeof(*part);
    part = (Part11Entry *)(partOffset + (int)parts);
    (*car)[0x40] = setup_level_to_value(part->front_min, part->front_max, setting, part->front_steps);
    setting = g_gtmain_slider_brake_balance[1].value - 1;
    (*car)[0x57] = setting;
    (*car)[0x4d] = setup_level_to_value(part->rear_min, part->rear_max, setting, part->rear_steps);
}
