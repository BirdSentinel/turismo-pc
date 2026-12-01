/* Stores the tuned car and its typed name into a slot of the car-setting
 * save data. */
extern char g_gtmain_setting_name_input_buf[];
extern int g_gtmain_tune_car_record_ptr;
int crt_strcpy();

/* The tuned car as copied into a setting; it begins with the car id. */
struct SettingCar {
    char bytes[0x60];
};

/* A saved car setting, from 0x200 in the save data. */
struct Setting {
    char name[18];
    struct SettingCar car;
    short used;
};

static void mc_setting_save(char *save, int slot)
{
    struct Setting *settings = (struct Setting *)(save + 0x200);

    settings[slot].car = *(struct SettingCar *)g_gtmain_tune_car_record_ptr;
    crt_strcpy(settings[slot].name, g_gtmain_setting_name_input_buf);
    settings[slot].used = 1;
}
asm("\t.globl\tsetting_store_slot\nsetting_store_slot = mc_setting_save\n");
