#include <sys/types.h>
#include <stdio.h>
extern int g_gtmain_tune_car_record_ptr;

int mc_setting_load(char *data, int slot)
{
    struct setting { char bytes[96]; };
    struct slot { char prefix[18]; struct setting setting; char suffix[2]; };
    struct slot *slots;
    if (slot < 120) {
        slots = (struct slot *)(data + 512);
        *(struct setting *)g_gtmain_tune_car_record_ptr = slots[slot].setting;
        printf("====================== setting %d loaded =========================\n", slot);
        return 1;
    }
    return 0;
}
#ifdef VERSION_US
asm("\t.globl\tsetting_load_slot_us\nsetting_load_slot_us = mc_setting_load\n");
#else
asm("\t.globl\tsetting_load_slot\nsetting_load_slot = mc_setting_load\n");
#endif
