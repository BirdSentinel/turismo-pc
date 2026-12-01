/* Setting file: stores the EDC of its contents. */
#include "setting.h"

int compute_edc_checksum();

static void mc_setting_set_edc(struct SettingData *settings)
{
    settings->edc = compute_edc_checksum(settings, 0x3860);
}
asm("\t.globl\tsetting_update_edc\nsetting_update_edc = mc_setting_set_edc\n");
