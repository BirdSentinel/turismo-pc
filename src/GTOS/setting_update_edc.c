#include "setting.h"

int calc_edc();

void setting_update_edc(struct SettingData *settings)
{
    settings->edc = calc_edc(settings, 0x3860);
}
