#include <sys/types.h>
#include <stdio.h>
extern int k_gtmain_car_part_field_offsets;
extern int g_gtos_current_car_setting_ptr;
extern int g_gtmain_jp_owned_parts_ptr;
#if defined(VERSION_US)
extern char g_gtos_us_shared_scratch_buf[];
#elif defined(VERSION_EU)
extern char g_gtos_eu_shared_scratch_buf[];
#else
extern char g_gtos_jp_shared_scratch_buf[];
#endif
int part_fits_car();
int part_owned_bitmap();

int check_part(unsigned char *setting, int category)
{
    int result;
    unsigned short part;
    unsigned char *owned;
    int bit;
    int have;

    if (((unsigned char *)g_gtos_current_car_setting_ptr)[0x5f] == 0 || category == 0x22) {
        part = *(unsigned short *)(setting + ((unsigned char *)&k_gtmain_car_part_field_offsets)[category]);
        if (part != 0) {
            owned = (unsigned char *)part_owned_bitmap(g_gtmain_jp_owned_parts_ptr, category);
            bit = part - 1;
            have = owned[bit >> 3] & (1 << (bit & 7));
            printf("\t    check a parts : type %d --- <%d> :", category, part);
            if (!have) {
                printf(" no item\n");
                result = -2;
#if defined(VERSION_US)
            } else if (!part_fits_car(*(unsigned short *)g_gtos_current_car_setting_ptr & 0xfff, category, part, (int)g_gtos_us_shared_scratch_buf)) {
#elif defined(VERSION_EU)
            } else if (!part_fits_car(*(unsigned short *)g_gtos_current_car_setting_ptr & 0xfff, category, part, (int)g_gtos_eu_shared_scratch_buf)) {
#else
            } else if (!part_fits_car(*(unsigned short *)g_gtos_current_car_setting_ptr & 0xfff, category, part, (int)g_gtos_jp_shared_scratch_buf)) {
#endif
                printf(" can't equipment!!! \n");
                result = -3;
            } else {
                printf("\n");
                result = 0;
            }
        } else {
            result = 0;
        }
    } else {
        result = 0;
    }
    return result;
}
