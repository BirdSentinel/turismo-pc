int font_text_width_spaced_gtos_us();

int west_label_width(int text)
{
    return font_text_width_spaced_gtos_us(2, text, 0);
}
#if defined(VERSION_US) || defined(VERSION_EU)
asm("\t.globl\tkanji_string_width_west\nkanji_string_width_west = west_label_width\n");
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
asm("\t.globl\tkanji_string_width\nkanji_string_width = west_label_width\n");
#endif
