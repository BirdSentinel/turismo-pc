#ifdef VERSION_EU
struct SettingEntry {
    char data[0x72];
    short used;
};
struct SettingData {
    char header[0x200];
    struct SettingEntry entries[120];
};
void setting_delete_slot_eu(struct SettingData *settings, int slot)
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
#endif
