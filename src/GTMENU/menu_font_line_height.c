int menu_font_line_height(int font_id)
{
    if (!(font_id != 1)) {
        return 0x18;
    }
    if (font_id == 0) {
        return 0x10;
    } else if (font_id == 2) {
        return 0x12;
    } else {
        return 0 - (unsigned char)((font_id ^ 3) == 0) & 0x12;
    }
}
