/* Frontend pointers into the loaded localisation text. */
extern char g_gtmain_str_cup_spot_race[];
extern char g_gtmain_str_cup_sunday[];
extern char g_gtmain_str_cup_clubman[];
extern char g_gtmain_str_cup_gt[];
extern char g_gtmain_str_cup_gt_i[];
extern char g_gtmain_str_cup_normal_car[];
extern char g_gtmain_str_cup_tuned_car[];
extern char g_gtmain_str_cup_light_weight[];
extern char g_gtmain_str_cup_ff[];
extern char g_gtmain_str_cup_fr[];
extern char g_gtmain_str_cup_4wd[];
extern char g_gtmain_str_cup_mega[];
extern char g_gtmain_str_cup_jp_vs_us[];
extern char g_gtmain_str_cup_jp_vs_uk[];
extern char g_gtmain_str_cup_us_vs_uk[];
extern char g_gtmain_str_cup_g_valley_300[];
extern char g_gtmain_str_cup_all_night_1[];
extern char g_gtmain_str_cup_all_night_2[];
extern const char g_empty_machine_text[];

char g_tune_empty[4] = "";
const char *frontend_label_slots[26] = {
    g_gtmain_str_cup_sunday, g_gtmain_str_cup_clubman, g_gtmain_str_cup_gt, g_gtmain_str_cup_gt_i,
    g_gtmain_str_cup_normal_car, g_gtmain_str_cup_tuned_car, g_gtmain_str_cup_light_weight, g_gtmain_str_cup_ff,
    g_gtmain_str_cup_fr, g_gtmain_str_cup_4wd, g_gtmain_str_cup_spot_race, g_gtmain_str_cup_spot_race,
    g_gtmain_str_cup_spot_race, g_gtmain_str_cup_spot_race, g_gtmain_str_cup_spot_race, g_gtmain_str_cup_mega,
    g_gtmain_str_cup_jp_vs_us, g_gtmain_str_cup_jp_vs_uk, g_gtmain_str_cup_us_vs_uk, g_gtmain_str_cup_g_valley_300,
    g_gtmain_str_cup_all_night_1, g_gtmain_str_cup_all_night_2, g_empty_machine_text, g_empty_machine_text,
    g_empty_machine_text, g_empty_machine_text,
};

char g_gtmain_keyboard_char_measure_buf[4] = " ";
char k_gtmain_machine_get_flash_colors[4] = { 2, 3, 0, 0 };
asm("\t.globl g_gtmain_kb_measure_char_buf\ng_gtmain_kb_measure_char_buf = g_gtmain_keyboard_char_measure_buf\n"
    "\t.globl k_gtmain_empty_text_label\nk_gtmain_empty_text_label = g_tune_empty\n"
    "\t.globl k_gtmain_empty_label_str\nk_gtmain_empty_label_str = g_tune_empty\n");
