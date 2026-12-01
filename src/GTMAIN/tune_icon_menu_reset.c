/* Puts a tune icon menu cursor back on its first icon. */
void tune_icon_menu_reset(int menu)
{
    *(char *)(menu + 0xd) = 0;
    *(char *)(menu + 0xe) = 0;
    *(char *)(menu + 0xf) = 0;
}
