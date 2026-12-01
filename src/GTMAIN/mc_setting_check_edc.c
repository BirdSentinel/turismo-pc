/* Setting file: 0 when its stored EDC agrees with its contents, -1 when not. */
#include "setting.h"

int compute_edc_checksum();

int mc_setting_check_edc(struct SettingData *settings)
{
    return 0 - (unsigned char)((settings->edc ^ compute_edc_checksum(settings, 0x3860)) != 0);
}
asm("\t.globl\tsetting_verify_edc\nsetting_verify_edc = mc_setting_check_edc\n");
