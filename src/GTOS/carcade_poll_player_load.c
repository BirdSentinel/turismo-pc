extern char g_gtos_carcade_stream_owner;
extern char g_gtos_carcade_bank_status[];
extern char g_gtos_menu_cmd_maker_p1[];
int carcade_begin_read(void);
int carcade_read_maker_step(int, int);

int carcade_poll_player_load(int player)
{
    char *p = &g_gtos_carcade_bank_status[player];

    if (*p == 1) {
        char *q = &g_gtos_carcade_stream_owner;
        if (*q == player + 1) {
            if (carcade_read_maker_step(g_gtos_menu_cmd_maker_p1[player], player) == 1) {
                *q = 0;
                *p = 2;
                return 1;
            }
        } else if (*q == 0) {
            *q = player + 1;
            carcade_begin_read();
        }
    }
    return 0;
}

void carcade_abort_read();

void carcade_cancel_player_load(int player)
{
    int v1;
    int v2;

    v1 = (int)(char *)&g_gtos_carcade_stream_owner;
    v2 = *(char *)v1;
    if (v2 == player + 1) {
        carcade_abort_read();
        *(char *)v1 = 0;
    }
    *(char *)((int)&g_gtos_carcade_bank_status + player) = 0;
}

void carcade_cancel_all_loads(void)
{
    carcade_abort_read();
    *(char *)&g_gtos_carcade_stream_owner = 0;
}
