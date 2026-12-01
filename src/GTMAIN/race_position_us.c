extern char *g_gtmain_ordinal_suffix_table[];
void font_set_face();
void font_set_tint();
int font_print_string();
void *draw_rect_poly();

void draw_race_position(int ot, int x, int y, short *box, char *car)
{
    int position;
    char *ordinal;
    char text[2];

    position = car[0x6c9];
    if (position != 0) {
        position -= 1;
    }
    ordinal = g_gtmain_ordinal_suffix_table[position];
    text[0] = position + '1';
    text[1] = 0;
    font_set_tint(0x4080);
    font_set_face(3);
    font_print_string(ot, x + 3, y, text);
    font_set_face(2);
    font_print_string(ot, x + 16, y + 7, ordinal + 1);
    draw_rect_poly(ot, box, 0);
}
#ifdef VERSION_EU
asm("\t.globl\tcd_dir_cache_lookup\ncd_dir_cache_lookup = draw_race_position\n");
#endif
