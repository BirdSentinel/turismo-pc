/* Puts the setting slider list back on its first setting. */
void setting_slider_reset(int menu)
{
    *(char *)(menu + 1) = 0;
    *(char *)(menu + 9) = 0;
    *(char *)(menu + 0xa) = 0;
}
