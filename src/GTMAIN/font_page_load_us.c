/* Loads a page of the game font (gamefont.dat). */
#ifdef VERSION_US
void font_load_gamefont_us(int);

void load_font_page(int page)
{
    font_load_gamefont_us(page);
}
#endif
