#include "car_setup.h"

typedef struct {
    char *label;
    short min;
    short max;
    short value;
    short flags;
    short offset;
    short pad;
} SettingItem;

extern unsigned char k_gtmain_car_part_slot_offsets[];
extern int g_gtmain_tune_car_record_ptr;
int car_db_section_ptr();

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_setup_front[];
extern char g_gtmain_str_setup_rear[];
#else
extern char k_gtmain_tune_str_front[];
extern char k_gtmain_tune_str_rear[];
#endif

SettingItem g_gtmain_slider_brake_balance[2] = {
    {
#if defined(VERSION_US) || defined(VERSION_EU)
        g_gtmain_str_setup_front,
#else
        k_gtmain_tune_str_front,
#endif
        200, 600, 200, 20736, 0, 0
    },
    {
#if defined(VERSION_US) || defined(VERSION_EU)
        g_gtmain_str_setup_rear,
#else
        k_gtmain_tune_str_rear,
#endif
        200, 600, 200, 20736, 0, 0
    }
};

void setting_load_brake_balance(void)
{
    BrakePart *parts;
    unsigned int partOff;
    TuneCar *car;
    unsigned short partId;
    unsigned char front;
    int idx;
    unsigned char rear;

    parts = (BrakePart *)car_db_section_ptr(0x11);
    partOff = k_gtmain_car_part_slot_offsets[2];
    car = (TuneCar *)g_gtmain_tune_car_record_ptr;
    partId = *(unsigned short *)((unsigned char *)car + partOff);
    front = car->brake_f_level;
    g_gtmain_slider_brake_balance[0].min = 1;
    idx = partId - 1;
    g_gtmain_slider_brake_balance[0].value = front + 1;
    g_gtmain_slider_brake_balance[0].max = parts[idx].brake_f_levels;
    rear = car->brake_r_level;
    g_gtmain_slider_brake_balance[1].min = 1;
    g_gtmain_slider_brake_balance[1].value = rear + 1;
    g_gtmain_slider_brake_balance[1].max = parts[idx].brake_r_levels;
}
