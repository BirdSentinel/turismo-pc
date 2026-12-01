extern char g_gtmain_setup_gear_ratio_labels[];
extern char g_gtmain_setup_gear_ratios_state[];
extern unsigned char k_gtmain_car_part_slot_offsets[];
extern int g_gtmain_tune_active_part_id;
extern char g_gtmain_tune_car_spec_ptr[];
extern int g_gtmain_tune_car_record_ptr;

struct MenuItems {
    int lead_padding;
    unsigned char count;
    const char *labels[8];
    unsigned short values[12];
    unsigned char flags;
};
struct RaceItems {
    char pad[26];
    unsigned short values[7];
    unsigned short finalValue;
    unsigned char count;
};
asm("\t.extern\tk_gtmain_car_part_slot_offsets, 24\n");
#if defined(VERSION_US) || defined(VERSION_EU)
extern const char g_gtmain_str_results_title[];
#else
extern char g_jp_str_80092F6C[];
#endif
int setup_load_gear_ratios(void)
{
    int pad[2];
    int i;
    int count;
    const char **label;
    unsigned short *value;
    char **src;


    if (*(unsigned short *)(*(unsigned char **)&g_gtmain_tune_car_record_ptr + (k_gtmain_car_part_slot_offsets - 15)[*(short *)&g_gtmain_tune_active_part_id])) {
        unsigned char *flags = &((struct MenuItems *)g_gtmain_setup_gear_ratios_state)->flags;
        *flags &= 0x1f;
    } else {
        unsigned char *flags = &((struct MenuItems *)g_gtmain_setup_gear_ratios_state)->flags;
        *flags |= 0x20;
    }
    count = ((struct RaceItems **)g_gtmain_tune_car_spec_ptr)[0]->count;
    ((struct MenuItems *)g_gtmain_setup_gear_ratios_state)->count = count + 1;
    i = 0;
    if (count) {
        value = ((struct MenuItems *)g_gtmain_setup_gear_ratios_state)->values;
        label = ((struct MenuItems *)g_gtmain_setup_gear_ratios_state)->labels;
        src = (char **)g_gtmain_setup_gear_ratio_labels;
        do {
            const char *text = src[i];
            int offset = i * sizeof(short);
            label[i] = text;
            value[i] = *(unsigned short *)((char *)*(struct RaceItems **)g_gtmain_tune_car_spec_ptr + offset + 26);
            i++;
        } while (i < count);
    }
#if defined(VERSION_US) || defined(VERSION_EU)
    ((struct MenuItems *)g_gtmain_setup_gear_ratios_state)->labels[i] = g_gtmain_str_results_title + 0x8d9;
#else
    ((struct MenuItems *)g_gtmain_setup_gear_ratios_state)->labels[i] = g_jp_str_80092F6C;
#endif
    ((struct MenuItems *)g_gtmain_setup_gear_ratios_state)->values[i] = ((struct RaceItems **)g_gtmain_tune_car_spec_ptr)[0]->finalValue;
    return 3;
}
