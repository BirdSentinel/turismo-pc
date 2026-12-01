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

SettingItem g_gtmain_slider_ride_height[2] = {
    {
#if defined(VERSION_US) || defined(VERSION_EU)
        g_gtmain_str_setup_front,
#else
        k_gtmain_tune_str_front,
#endif
        200, 600, 200, 8448, 0, 0
    },
    {
#if defined(VERSION_US) || defined(VERSION_EU)
        g_gtmain_str_setup_rear,
#else
        k_gtmain_tune_str_rear,
#endif
        200, 600, 200, 8448, 0, 0
    }
};

void setting_load_ride_height(void)
{
    SuspensionPart *parts;
    unsigned int partOff;
    TuneCar *car;
    unsigned char front;
    unsigned short partId;
    unsigned char rear;
    int idx;

    parts = (SuspensionPart *)car_db_section_ptr(0x21);
    partOff = k_gtmain_car_part_slot_offsets[18];
    car = (TuneCar *)g_gtmain_tune_car_record_ptr;
    front = car->ride_height_f;
    partId = *(unsigned short *)((unsigned char *)car + partOff);
    g_gtmain_slider_ride_height[0].value = front;
    rear = car->ride_height_r;
    idx = partId - 1;
    g_gtmain_slider_ride_height[1].value = rear;
    g_gtmain_slider_ride_height[0].min = parts[idx].ride_height_f_range.min;
    g_gtmain_slider_ride_height[0].max = parts[idx].ride_height_f_range.max;
    g_gtmain_slider_ride_height[1].min = parts[idx].ride_height_r_range.min;
    g_gtmain_slider_ride_height[1].max = parts[idx].ride_height_r_range.max;
}

asm("\t.globl g_gtmain_slider_ride_height_front_val\ng_gtmain_slider_ride_height_front_val = g_gtmain_slider_ride_height + 8\n"
    "\t.globl g_gtmain_slider_ride_height_rear_val\ng_gtmain_slider_ride_height_rear_val = g_gtmain_slider_ride_height + 24\n");
