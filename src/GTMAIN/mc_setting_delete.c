struct SettingEntry {
    char data[0x72];
    short used;
};

struct SettingData {
    char header[0x200];
    struct SettingEntry entries[120];
};

void mc_setting_delete(struct SettingData *settings, int slot)
{
    int i;
    struct SettingEntry *entries = settings->entries;

    for (i = 0; i < 120; i++) {
        if (i == slot) {
            entries[i].used = 0;
        }
        if (i > slot) {
            entries[i - 1] = entries[i];
            entries[i].used = 0;
        }
    }
}
#ifdef VERSION_US
asm("\t.globl\tsetting_delete_slot_us\nsetting_delete_slot_us = mc_setting_delete\n");
#endif
#ifdef VERSION_EU
asm("\t.globl\tsetting_delete_slot_eu\nsetting_delete_slot_eu = mc_setting_delete\n");
#endif
#if !defined(VERSION_US) && !defined(VERSION_EU)
asm("\t.globl\tsetting_delete_slot\nsetting_delete_slot = mc_setting_delete\n");
#endif
