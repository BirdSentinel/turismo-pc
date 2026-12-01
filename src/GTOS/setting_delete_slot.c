#include "setting.h"

#if !defined(VERSION_US) && !defined(VERSION_EU)
void setting_delete_slot(struct SettingData *settings, int slot)
{
    int i;
    struct SettingEntry *entries = settings->entries;

    for (i = 0; i < SETTING_SLOTS; i++) {
        if (i == slot) {
            entries[i].used = 0;
        }
        if (i > slot) {
            entries[i - 1] = entries[i];
            entries[i].used = 0;
        }
    }
}
#endif
