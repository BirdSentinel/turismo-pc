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

SettingItem g_gtmain_slider_damper[2] = {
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

void setting_load_damper(void)
{
    SuspensionPart *parts;
    unsigned int partOff;
    TuneCar *car;
    unsigned short partId;
    unsigned char front;
    int idx;
    unsigned char rear;

    parts = (SuspensionPart *)car_db_section_ptr(0x21);
    partOff = k_gtmain_car_part_slot_offsets[18];
    car = (TuneCar *)g_gtmain_tune_car_record_ptr;
    partId = *(unsigned short *)((unsigned char *)car + partOff);
    front = car->damper_f_level;
    g_gtmain_slider_damper[0].min = 1;
    idx = partId - 1;
    g_gtmain_slider_damper[0].value = front + 1;
    g_gtmain_slider_damper[0].max = parts[idx].damper_f_levels;
    rear = car->damper_r_level;
    g_gtmain_slider_damper[1].min = 1;
    g_gtmain_slider_damper[1].value = rear + 1;
    g_gtmain_slider_damper[1].max = parts[idx].damper_r_levels;
}

asm("\t.globl g_gtmain_slider_damper_front_val\ng_gtmain_slider_damper_front_val = g_gtmain_slider_damper + 8\n"
    "\t.globl g_gtmain_slider_damper_rear_val\ng_gtmain_slider_damper_rear_val = g_gtmain_slider_damper + 24\n");
