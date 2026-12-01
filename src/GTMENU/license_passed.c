extern char g_gtmenu_gtos_player_state[];

int license_all_tests_passed(int a0)
{
    int ret;
    int cnt;
    char *base;
    char *p;
    int i;

    ret = 1;
    cnt = 1;
    base = g_gtmenu_gtos_player_state;
    __asm__("" : "=r"(base) : "0"(base));
    p = 0;
    switch (a0) {
    case 1:
        cnt = 7;
        p = base + 11156;
        break;
    case 2:
        cnt = 7;
        p = base + 11164;
        break;
    case 3:
        cnt = 7;
        p = base + 11172;
        break;
    }
    for (i = 0; ret != 0 && i < cnt; i++) {
        if (p[i] == 0) {
            ret = 0;
        }
    }
    return ret;
}
