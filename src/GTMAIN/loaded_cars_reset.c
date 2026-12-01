static struct RaceDisplayState {
    short frame;
    short timing[3];
} race_display = { 0, { 0, 0, 0 } };

void reset_loaded_cars(void)
{
    race_display.timing[0] = 0;
}

asm("\t.globl g_gtmain_race_display_frame\ng_gtmain_race_display_frame = race_display\n"
    "\t.globl g_gtmain_race_display_timing_0\ng_gtmain_race_display_timing_0 = race_display + 2\n"
    "\t.globl g_gtmain_race_display_img_ready\ng_gtmain_race_display_img_ready = race_display + 4\n");
extern const char k_gtmain_license_ia_demo_id[], k_gtmain_license_a_demo_id[], k_gtmain_license_b_demo_id[];
const char *k_gtmain_license_demo_id_table[3] = { k_gtmain_license_b_demo_id, k_gtmain_license_a_demo_id, k_gtmain_license_ia_demo_id };
