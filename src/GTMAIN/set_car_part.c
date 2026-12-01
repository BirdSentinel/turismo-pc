extern unsigned char k_gtmain_car_part_slot_offsets[];
extern int g_gtmain_tune_car_record_ptr;

void set_car_part(int category, int part)
{
    int offset;

    *(short *)(*(int *)(char *)&g_gtmain_tune_car_record_ptr + (k_gtmain_car_part_slot_offsets - 15)[category]) = part;
    if (category != 0x1b) {
        if (category == 0x23) {
            offset = k_gtmain_car_part_slot_offsets[12];
            *(short *)(*(int *)(char *)&g_gtmain_tune_car_record_ptr + offset) = 0;
        }
    } else {
        offset = k_gtmain_car_part_slot_offsets[20];
        *(short *)(*(int *)(char *)&g_gtmain_tune_car_record_ptr + offset) = 0;
    }
}
