#if defined(VERSION_US) || defined(VERSION_EU)
void shell_xa_play();

int language_select_enter(void)
{
    shell_xa_play(6);
    return 0;
}
#endif
