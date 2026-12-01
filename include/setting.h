#ifndef SETTING_H
#define SETTING_H

#define SETTING_SLOTS 120

/* The setting file: SETTING_SLOTS named car settings after a 0x200-byte
   header, then the EDC of everything before it. */
struct SettingEntry {
    char name[18];
    char data[96];
    short used;
};

struct SettingData {
    char header[0x200];
    struct SettingEntry entries[SETTING_SLOTS];
    int edc;
};

/* A setting list row's status: check_car_parts' verdict on a stored setting
   in the load list, the kind of row in the save list. */
#define SETTING_ROW_ENABLE 0
#define SETTING_ROW_OTHER_CAR (-1)
#define SETTING_ROW_NEED_PARTS (-2)
#define SETTING_ROW_OVERWRITE 1
#define SETTING_ROW_EXIT 2
#define SETTING_ROW_NEW 3

#endif
