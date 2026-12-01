#include "setting.h"

int calc_edc();

int setting_verify_edc(struct SettingData *settings)
{
    return 0 - (unsigned char)((settings->edc ^ calc_edc(settings, 0x3860)) != 0);
}
