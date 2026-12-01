#ifdef VERSION_US
#include <sys/types.h>
#include <stdio.h>
extern int g_gtmain_us_current_car_ptr;

struct SettingPayload { char bytes[96]; };
struct SettingSlot {
    char header[18];
    struct SettingPayload payload;
    char tail[2];
};
int setting_load_slot_us(char *base, int index)
{
    if (index < 120) {
        struct SettingSlot *slots = (struct SettingSlot *)(base + 512);
        *(struct SettingPayload *)g_gtmain_us_current_car_ptr = slots[index].payload;
        printf("====================== setting %d loaded =========================\n", index);
        return 1;
    }
    return 0;
}
#endif
