#include <sys/types.h>
#include <stdio.h>
extern short k_gtos_part_check_categories[16];
extern int g_gtos_current_car_setting_ptr;
int check_part(unsigned char *setting, int category);

int check_car_parts(unsigned short *target)
{
    short *categories;
    int result;
    int match;
    int *current;
    unsigned short targetNum;
    unsigned short currentNum;

    printf("    -- parts check --\n");
    current = &g_gtos_current_car_setting_ptr;
    currentNum = *(unsigned short *)*current & 0xfff;
    targetNum = target[0] & 0xfff;
    printf("\tcurrent car num <%d>    target car <%d>\n", currentNum, targetNum);
    match = 1;
    if ((*(unsigned short *)*current & 0xfff) != (target[0] & 0xfff)) {
        return -1;
    }
    categories = k_gtos_part_check_categories;
    for (;;) {
        int category = *categories;
        if (category < 0)
            break;
        result = check_part((unsigned char *)target, category);
        if (result != 0)
            return result;
        categories++;
    }
    __asm__("" : : "r"(match));
    __asm__("" : : "r"(match));
    if (target[15] != ((unsigned short *)g_gtos_current_car_setting_ptr)[15])
        match = 0;
    if (target[17] != ((unsigned short *)g_gtos_current_car_setting_ptr)[17])
        match = 0;
    if (target[2] != ((unsigned short *)g_gtos_current_car_setting_ptr)[2])
        match = 0;
    if (target[6] != ((unsigned short *)g_gtos_current_car_setting_ptr)[6])
        match = 0;
    if (target[8] != ((unsigned short *)g_gtos_current_car_setting_ptr)[8])
        match = 0;
    if (target[12] != ((unsigned short *)g_gtos_current_car_setting_ptr)[12])
        match = 0;
    return (match == 1) ? 0 : -2;
}
