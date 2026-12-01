/* Loads a page of the game font (gamefont.dat). */
#ifdef VERSION_EU
void font_load_gamefont_eu(int);

void load_font_page(int page)
{
    font_load_gamefont_eu(page);
}
#endif
