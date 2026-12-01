extern int g_gtmenu_game_day;

int game_day_advance(int days)
{
    int v1;

    v1 = g_gtmenu_game_day;
    g_gtmenu_game_day = days + v1;
    return v1;
}
