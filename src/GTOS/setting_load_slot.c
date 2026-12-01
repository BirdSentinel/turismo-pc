#ifndef VERSION_US
#include <sys/types.h>
#include <stdio.h>
#include <string.h>
#include "setting.h"

extern int g_gtos_current_car_setting_ptr;

int setting_load_slot(struct SettingData *settings, int index)
{
    if (index < SETTING_SLOTS) {
        const struct SettingEntry *entries = settings->entries;
        memcpy((void *)g_gtos_current_car_setting_ptr, entries[index].data, sizeof(entries[index].data));
        printf("====================== setting %d loaded =========================\n", index);
        return 1;
    } else {
        return 0;
    }
}
#endif
