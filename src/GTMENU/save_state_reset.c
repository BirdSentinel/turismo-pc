extern char g_gtmenu_gtos_player_state[];
void game_day_set(int);
void garage_set_current_car(int);
#ifdef VERSION_US
void set_player_credits_us(int);
#else
void credits_set(int);
#endif
int crt_memset();

void save_state_reset(void)
{
    char *save;
    short *count;

    /* The North American build uses a separately named setter. */
#ifdef VERSION_US
    set_player_credits_us(0x2710);
#else
    credits_set(0x2710);
#endif
    garage_set_current_car(-1);
    game_day_set(1);
    save = g_gtmenu_gtos_player_state;
    count = (short *)(save + 90);
    *count = 0;
    crt_memset((save + 492), 0, 0x2580);
    crt_memset((save + 10092), 0, 0x425);
    crt_memset((save + 11156), 0, 8);
    crt_memset((save + 11164), 0, 8);
    crt_memset((save + 11172), 0, 8);
}
