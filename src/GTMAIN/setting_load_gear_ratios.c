/* Gear-ratio sliders of the tuning screen: the tuned car's ratios within its transmission part's limits. */
#include "car_setup.h"

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_jp_str_80092F50[];
extern char g_jp_str_80092F54[];
extern char g_jp_str_80092F58[];
extern char g_jp_str_80092F5C[];
extern char g_jp_str_80092F60[];
extern char g_jp_str_80092F64[];
extern char g_jp_str_80092F68[];
extern char g_jp_str_80092F6C[];
#endif
typedef struct {
    char *label;
    short min, max, value;
    short flags, offset, pad;
} SettingItem;

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_ordinal_1st_base[];
#define GEAR_LABEL(i, text) (g_gtmain_str_ordinal_1st_base + (i) * 4)
#else
#define GEAR_LABEL(i, text) (text)
#endif

SettingItem g_gtmain_slider_gear_ratios[8] = {
    { GEAR_LABEL(0, g_jp_str_80092F50), 0, 600, 200, 259, 0, 0 },
    { GEAR_LABEL(1, g_jp_str_80092F54), 200, 600, 200, 259, 0, 0 },
    { GEAR_LABEL(2, g_jp_str_80092F58), 200, 600, 200, 259, 0, 0 },
    { GEAR_LABEL(3, g_jp_str_80092F5C), 200, 600, 200, 259, 0, 0 },
    { GEAR_LABEL(4, g_jp_str_80092F60), 200, 600, 200, 259, 0, 0 },
    { GEAR_LABEL(5, g_jp_str_80092F64), 200, 600, 200, 259, 0, 0 },
    { GEAR_LABEL(6, g_jp_str_80092F68), 200, 600, 200, 259, 0, 0 },
    { GEAR_LABEL(7, g_jp_str_80092F6C), 200, 600, 200, 259, 0, 0 }
};
extern int g_gtmain_active_slider_menu;
extern unsigned char k_gtmain_car_part_slot_offsets[];
extern int g_gtmain_tune_car_record_ptr;
int car_db_section_ptr(int);

void setting_load_gear_ratios(void)
{
    GearPart *parts;
    unsigned int slot_offset;
    unsigned char *car;
    unsigned short part_id;
    unsigned short ratio_1st;
    int index;
    unsigned short max_1st, max_2nd, max_3rd, max_4th, max_5th, max_6th;
    unsigned char gears;
    SettingItem *sliders = g_gtmain_slider_gear_ratios;

    parts = (GearPart *)car_db_section_ptr(0x17);
    slot_offset = k_gtmain_car_part_slot_offsets[8];
    car = (unsigned char *)g_gtmain_tune_car_record_ptr;
    part_id = *(unsigned short *)(car + slot_offset);
    g_gtmain_slider_gear_ratios[0].label = GEAR_LABEL(0, g_jp_str_80092F50);
    ratio_1st = *(unsigned short *)(car + 0x2e);
    index = part_id - 1;
    g_gtmain_slider_gear_ratios[0].value = ratio_1st;
    g_gtmain_slider_gear_ratios[0].min = parts[index].gear_range[0].min;
    max_1st = parts[index].gear_range[0].max;
    g_gtmain_slider_gear_ratios[1].label = GEAR_LABEL(1, g_jp_str_80092F54);
    g_gtmain_slider_gear_ratios[0].max = max_1st;
    g_gtmain_slider_gear_ratios[1].value = *(short *)(car + 0x30);
    g_gtmain_slider_gear_ratios[1].min = parts[index].gear_range[1].min;
    max_2nd = parts[index].gear_range[1].max;
    g_gtmain_slider_gear_ratios[2].label = GEAR_LABEL(2, g_jp_str_80092F58);
    g_gtmain_slider_gear_ratios[1].max = max_2nd;
    g_gtmain_slider_gear_ratios[2].value = *(short *)(car + 0x32);
    g_gtmain_slider_gear_ratios[2].min = parts[index].gear_range[2].min;
    max_3rd = parts[index].gear_range[2].max;
    g_gtmain_slider_gear_ratios[3].label = GEAR_LABEL(3, g_jp_str_80092F5C);
    g_gtmain_slider_gear_ratios[2].max = max_3rd;
    g_gtmain_slider_gear_ratios[3].value = *(short *)(car + 0x34);
    g_gtmain_slider_gear_ratios[3].min = parts[index].gear_range[3].min;
    max_4th = parts[index].gear_range[3].max;
    g_gtmain_slider_gear_ratios[4].label = GEAR_LABEL(4, g_jp_str_80092F60);
    g_gtmain_slider_gear_ratios[3].max = max_4th;
    g_gtmain_slider_gear_ratios[4].value = *(short *)(car + 0x36);
    g_gtmain_slider_gear_ratios[4].min = parts[index].gear_range[4].min;
    max_5th = parts[index].gear_range[4].max;
    g_gtmain_slider_gear_ratios[5].label = GEAR_LABEL(5, g_jp_str_80092F64);
    g_gtmain_slider_gear_ratios[4].max = max_5th;
    g_gtmain_slider_gear_ratios[5].value = *(short *)(car + 0x38);
    g_gtmain_slider_gear_ratios[5].min = parts[index].gear_range[5].min;
    max_6th = parts[index].gear_range[5].max;
    g_gtmain_slider_gear_ratios[6].label = GEAR_LABEL(6, g_jp_str_80092F68);
    g_gtmain_slider_gear_ratios[5].max = max_6th;
    g_gtmain_slider_gear_ratios[6].value = *(short *)(car + 0x3a);
    g_gtmain_slider_gear_ratios[6].min = parts[index].gear_range[6].min;
    g_gtmain_slider_gear_ratios[6].max = parts[index].gear_range[6].max;
    gears = parts[index].gear_count;
    *(char *)&g_gtmain_active_slider_menu = gears + 1;
    sliders[gears].label = GEAR_LABEL(7, g_jp_str_80092F6C);
    sliders[gears].value = *(short *)(car + 0x3c);
    sliders[gears].min = parts[index].gear_range[7].min;
    sliders[gears].max = parts[index].gear_range[7].max;
}
