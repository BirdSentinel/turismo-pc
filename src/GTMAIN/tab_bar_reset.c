/* Puts a tab bar back on its first tab with no scroll under way. */
void tab_bar_reset(int menu)
{
    *(char *)(menu + 1) = 0;
    *(char *)(menu + 0xd) = 0;
    *(char *)(menu + 0xe) = 0;
}
