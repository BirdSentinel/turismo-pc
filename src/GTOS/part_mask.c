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

extern int CURRENT_CAR;
extern int OWNED_PARTS;
extern char PART_DATA[];
extern int PART_COUNT();
extern int part_fits_car(int car, int category, int part, int data);
extern int part_owned_bitmap(int owned, int category);

int part_mask(unsigned char *categories, int count)
{
    /* kept: the plain form compiles differently; cause not established */
    char scratch[8];
    int car = *(unsigned short *)CURRENT_CAR & 0xfff;
    int i = 0;
    int mask = 0;

    if (count > 0) {
        int bit = 1 << count;
        unsigned char *cursor = categories;
        do {
            int part = 1;
            int category = *cursor;
            int limit;

            part_owned_bitmap(OWNED_PARTS, category);
            limit = PART_COUNT(category);
            for (; part <= limit; part++) {
                if (part_fits_car(car, category, part, (int)PART_DATA)) {
                    mask |= bit;
                    break;
                }
            }
            mask >>= 1;
            ++i;
            ++cursor;
        } while (i < count);
    }
    return mask;
}
