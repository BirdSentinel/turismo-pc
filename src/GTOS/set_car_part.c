extern int k_gtmain_car_part_field_offsets;
extern int k_gtos_part_cat23_setting_off;
extern int k_gtos_part_paired_setting_off;
extern int g_gtos_current_car_setting_ptr;

static void gtos_set_car_part(int category, int part)
{
    int offset;

    *(short *)(*(int *)(char *)&g_gtos_current_car_setting_ptr + *(unsigned char *)((int)&k_gtmain_car_part_field_offsets + category)) = part;
    if (category != 0x1b) {
        if (category == 0x23) {
            offset = *(unsigned char *)&k_gtos_part_cat23_setting_off;
            *(short *)(*(int *)(char *)&g_gtos_current_car_setting_ptr + offset) = 0;
        }
    } else {
        offset = *(unsigned char *)&k_gtos_part_paired_setting_off;
        *(short *)(*(int *)(char *)&g_gtos_current_car_setting_ptr + offset) = 0;
        return;
    }
}
