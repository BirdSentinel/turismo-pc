#include <sys/types.h>
#include <stdio.h>
extern unsigned char k_gtmain_car_part_slot_offsets[];
extern int g_gtmain_tune_car_record_ptr;
extern int g_gtmain_tune_owned_parts_ptr;
extern char g_gtmain_car_param_db_buf[];
int gtmain_part_fits_car(int arg0, int arg1, int arg2, int arg3);
int part_owned_bits(int arg0, int arg1);

int check_part(char *setting, int category)
{
    unsigned short part;
    int owned;
    int bit;
    int have;
    int result;
    int byte;

    if (*(unsigned char *)(g_gtmain_tune_car_record_ptr + 0x5f) != 0 && category != 0x22)
        return 0;
    part = *(unsigned short *)(setting + (k_gtmain_car_part_slot_offsets - 15)[category]);
    if (part == 0)
        return 0;
    owned = part_owned_bits(g_gtmain_tune_owned_parts_ptr, category);
    bit = part - 1;
    byte = *(unsigned char *)(owned + (bit >> 3));
    have = byte & (1 << (bit & 7));
    printf("\t    check a parts : type %d --- <%d> :", category, part);
    if (!have) {
        printf(" no item\n");
        result = -2;
    } else if (gtmain_part_fits_car(*(unsigned short *)g_gtmain_tune_car_record_ptr & 0xfff, category, part, (int)g_gtmain_car_param_db_buf) == 0) {
        printf(" can't equipment!!! \n");
        result = -3;
    } else {
        printf("\n");
        result = 0;
    }
    return result;
}
