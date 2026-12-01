#include <sys/types.h>
#include <stdio.h>

#if defined(VERSION_US)
#define CURRENT_CAR g_gtmain_us_current_car_ptr
#define OWNED_PARTS g_gtmain_us_owned_parts_ptr
#define PART_DATA g_gtos_us_shared_scratch_buf
#define PART_COUNT part_count_stub_us
#elif defined(VERSION_EU)
#define CURRENT_CAR g_gtmain_eu_current_car_ptr
#define OWNED_PARTS g_gtmain_eu_owned_parts_ptr
#define PART_DATA g_gtos_eu_shared_scratch_buf
#define PART_COUNT part_count_stub_eu
#else
#define CURRENT_CAR g_gtos_current_car_setting_ptr
#define OWNED_PARTS g_gtmain_jp_owned_parts_ptr
#define PART_DATA g_gtos_jp_shared_scratch_buf
#define PART_COUNT get_part_count
#endif

extern char k_gtmain_empty_text_label[];
#define DEFAULT_LABEL k_gtmain_empty_text_label
extern signed char k_gtmain_tire_compound_slot_order[12];
#define PART_ORDER k_gtmain_tire_compound_slot_order
extern int CURRENT_CAR;
extern int OWNED_PARTS;
extern char PART_DATA[];
extern int PART_COUNT();
extern int part_owned_bitmap();
extern int part_fits_car();
extern int part_get_type();
extern void get_part_name();

struct PartSlotState {
    unsigned char flags;
    char *label;
};
struct PartSlot {
    short part;
    char *label;
};

void tune_populate_part_slots(struct PartSlotState *state, struct PartSlot *slots, int slotCount, int category)
{
    int i;
    int car;
    int count;
    char name[256];
    unsigned char *owned;
    int type;
    int slot;

    car = *(unsigned short *)CURRENT_CAR & 0xfff;
    for (i = 0; i < slotCount; i++) {
        state[i].flags |= 0x40;
        slots[i].part = 0;
        slots[i].label = DEFAULT_LABEL;
    }
    state[0].flags &= 0x3f;
    if (((unsigned char *)CURRENT_CAR)[0x5f]) {
        printf("special model : disable 0\n");
        state[0].flags |= 0x40;
    }
    owned = (unsigned char *)part_owned_bitmap(OWNED_PARTS, category);
    count = PART_COUNT(category);
    for (i = 1; i <= count; i++) {
        if (part_fits_car(car, category, i, (int)PART_DATA))
            goto havePart;
    }
    printf("not exist : disable 0\n");
    state[0].flags |= 0x40;
havePart:
    for (i = 1; i <= count; i++) {
        int byte = owned[(i - 1) >> 3];
        int mask = 1 << ((i - 1) & 7);
        if (byte & mask) {
            type = part_get_type(category, i, (int)PART_DATA);
#if !defined(VERSION_US) && !defined(VERSION_EU)
            get_part_name(category, i, name);
#endif
            slot = type + 1;
            if (part_fits_car(*(unsigned short *)CURRENT_CAR & 0xfff, category, i, (int)PART_DATA)) {
#if defined(VERSION_US) || defined(VERSION_EU)
                printf("ENABLE  number<%-3.3d> type<%d> name<%s>\n", i, type, "test");
#else
                printf("ENABLE  number<%-3.3d> type<%d> name<%s>\n", i, type, name);
#endif
                if ((slot < slotCount) & (slot > 0)) {
                    int index = category == 0x22 ? PART_ORDER[slot] : slot;
                    slots[index].part = i;
                    state[index].flags &= 0x3f;
                }
            } else {
                printf("        number<%-3.3d> type<%d> name<%s>\n", i, type, name);
            }
        }
    }
}
