/* Time text: draw a formatted time glyph by glyph, spacing each position by table. */
extern char glyph_text[];
static char time_char_dx[12] = { 9, 8, 5, 9, 8, 5, 9, 9, 9, 0, 0, 0 };
static char time_char_dy[12] = { 0, 0, 255, 0, 0, 255, 0, 0, 0, 0, 0, 0 };
static char hours_time_char_dx[12] = { 9, 6, 9, 9, 3, 9, 8, 6, 9, 9, 9, 0 };
#if defined(VERSION_US) || defined(VERSION_EU)
char hours_time_char_dy[12] = { 0, 255, 0, 0, 255, 0, 0, 255, 0, 0, 0, 0 };
#else
char hours_time_char_dy[20] = {
    0x00, 0xff, 0x00, 0x00, 0xff, 0x00, 0x00, 0xff, 0x00, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00,
    0x02, 0x03, 0x00, 0x00,
};
asm("\t.globl g_gtmain_keyboard_char_measure_buf\ng_gtmain_keyboard_char_measure_buf = hours_time_char_dy + 12\n"
    "\t.globl g_gtmain_kb_measure_char_buf\ng_gtmain_kb_measure_char_buf = g_gtmain_keyboard_char_measure_buf\n"
    "\t.globl k_gtmain_machine_get_flash_colors\nk_gtmain_machine_get_flash_colors = hours_time_char_dy + 16\n");
#endif
int time_has_hours();
int font_print_string();
void draw_time(int ot, int x, int y, unsigned char *str)
{
    char *x_offsets = time_char_dx;
    char *y_offsets = time_char_dy;
    char *buf = glyph_text;
    int i;

    if (time_has_hours(str)) {
        x_offsets = hours_time_char_dx;
        y_offsets = hours_time_char_dy;
    }

    for (i = 0; i < 9; i++) {
        if ((*buf = *str++) == 0) {
            break;
        }
        font_print_string(ot, x, y + y_offsets[i], buf);
        x += x_offsets[i];
    }
}
