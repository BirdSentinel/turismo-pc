/* Menu poll timing (colour pulse and blink phases) and the kanji cache's enable flag and VRAM rectangle. */
#if !defined(VERSION_US) && !defined(VERSION_EU)
char k_gtmain_podium_rank_color_table[4][4] = {
    { 2, 2, 3, 3 }, { 6, 6, 3, 3 }, { 0, 0, 3, 3 }, { 6, 6, 6, 6 },
};
#endif
char pulse_phase[1] = { 0 };
char kanji_enabled = 0;
int blink_pattern = 0x00ffffff;
char blink_phase[1] = { 0 };
char blink_on = 0;
short kanji_cache_rect[4] = { 0x180, 0x80, 0x40, 0x80 };

#if defined(VERSION_US) || defined(VERSION_EU)
asm("\t.globl g_gtmain_west_pulse_phase\ng_gtmain_west_pulse_phase = pulse_phase\n"
    "\t.globl g_gtmain_eu_kanji_enabled_flag\ng_gtmain_eu_kanji_enabled_flag = kanji_enabled\n"
    "\t.globl g_gtmain_eu_ui_blink_on\ng_gtmain_eu_ui_blink_on = blink_on\n");
#endif

void kanji_enable(void)
{
    kanji_enabled = 1;
}

void kanji_disable(void)
{
    kanji_enabled = 0;
}
asm("\t.globl\tkanji_cache_enable\nkanji_cache_enable = kanji_enable\n");
