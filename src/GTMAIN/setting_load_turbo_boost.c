#include "car_setup.h"

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_jp_str_80092E6A[];
#endif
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
extern char g_gtmain_str_setup_boost[];
#endif

SettingItem g_gtmain_slider_turbo_boost = {
#if defined(VERSION_US) || defined(VERSION_EU)
    g_gtmain_str_setup_boost,
#else
    g_jp_str_80092E6A,
#endif
    200, 600, 200, 20736, 0, 0
};

void setting_load_turbo_boost(void)
{
    TurboPart *parts;
    unsigned int partOff;
    TuneCar *car;
    unsigned char boost;
    int idx;
    unsigned char minBoost;

    parts = (TurboPart *)car_db_section_ptr(0x23);
    partOff = k_gtmain_car_part_slot_offsets[20];
    car = (TuneCar *)g_gtmain_tune_car_record_ptr;
    boost = car->wastegate;
    idx = *(unsigned short *)((unsigned char *)car + partOff) - 1;
    g_gtmain_slider_turbo_boost.value = boost;
    minBoost = parts[idx].wastegate_range.min;
    g_gtmain_slider_turbo_boost.min = minBoost;
    g_gtmain_slider_turbo_boost.offset = minBoost - 1;
    g_gtmain_slider_turbo_boost.max = parts[idx].wastegate_range.max;
}

asm("\t.globl g_gtmain_slider_turbo_boost_val\ng_gtmain_slider_turbo_boost_val = g_gtmain_slider_turbo_boost + 8\n");
