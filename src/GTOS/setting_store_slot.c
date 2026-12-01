#include "setting.h"

struct CarSetting {
    char bytes[96];
};

extern char g_gtos_setting_name_buf[];
extern int g_gtos_current_car_setting_ptr;
int crt_strcpy();

void setting_store_slot(struct SettingData *settings, int slot)
{
    struct SettingEntry *entries = settings->entries;

    *(struct CarSetting *)entries[slot].data = *(struct CarSetting *)g_gtos_current_car_setting_ptr;
    crt_strcpy(entries[slot].name, g_gtos_setting_name_buf);
    entries[slot].used = 1;
}
