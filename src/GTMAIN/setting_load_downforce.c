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

SettingItem g_gtmain_slider_downforce[2] = {
    {
#if defined(VERSION_US) || defined(VERSION_EU)
        g_gtmain_str_setup_front,
#else
        k_gtmain_tune_str_front,
#endif
        200, 600, 200, 258, 0, 0
    },
    {
#if defined(VERSION_US) || defined(VERSION_EU)
        g_gtmain_str_setup_rear,
#else
        k_gtmain_tune_str_rear,
#endif
        200, 600, 200, 258, 0, 0
    }
};

void setting_load_downforce(void)
{
    AeroPart *parts;
    unsigned int partOff;
    TuneCar *car;
    unsigned short partId;
    unsigned char front;
    int idx;

    parts = (AeroPart *)car_db_section_ptr(0x1e);
    partOff = k_gtmain_car_part_slot_offsets[15];
    car = (TuneCar *)g_gtmain_tune_car_record_ptr;
    partId = *(unsigned short *)((unsigned char *)car + partOff);
    front = car->downforce_f;
    idx = partId - 1;
    g_gtmain_slider_downforce[0].value = front;
    g_gtmain_slider_downforce[0].min = parts[idx].downforce_f_range.min;
    g_gtmain_slider_downforce[0].max = parts[idx].downforce_f_range.max;
    g_gtmain_slider_downforce[1].value = car->downforce_r;
    g_gtmain_slider_downforce[1].min = parts[idx].downforce_r_range.min;
    g_gtmain_slider_downforce[1].max = parts[idx].downforce_r_range.max;
}

asm("\t.globl g_gtmain_slider_downforce_front_val\ng_gtmain_slider_downforce_front_val = g_gtmain_slider_downforce + 8\n"
    "\t.globl g_gtmain_slider_downforce_rear_val\ng_gtmain_slider_downforce_rear_val = g_gtmain_slider_downforce + 24\n");
