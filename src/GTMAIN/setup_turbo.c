#include "car_setup.h"

extern short g_gtmain_setup_boost_value;
extern unsigned char g_gtmain_setup_engine_items[];
extern unsigned char k_gtmain_car_part_slot_offsets[];
extern int g_gtmain_tune_car_record_ptr;
int car_db_section_ptr(int);

int setup_load_turbo(void)
{
    TurboPart *parts;
    unsigned int partOff;
    TuneCar *car;
    int value = 0;
    int index;

    parts = (TurboPart *)car_db_section_ptr(0x23);
    partOff = k_gtmain_car_part_slot_offsets[20];
    car = (TuneCar *)g_gtmain_tune_car_record_ptr;
    index = *(unsigned short *)((unsigned char *)car + partOff) - 1;
    if (index >= 0) {
        g_gtmain_setup_engine_items[0] &= 0x1f;
        value = car->wastegate - parts[index].wastegate_range.min + 1;
    } else {
        g_gtmain_setup_engine_items[0] |= 0x20;
    }
    g_gtmain_setup_boost_value = value;
    return 2;
}
