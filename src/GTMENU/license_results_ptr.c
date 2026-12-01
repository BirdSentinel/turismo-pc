struct LicenseResultsPlayerState {
    char pad[11156];
    char a[8];
    char b[8];
    char c[8];
};
extern struct LicenseResultsPlayerState g_gtmenu_gtos_player_state;

char *license_get_results(int idx)
{
    struct LicenseResultsPlayerState *p = &g_gtmenu_gtos_player_state;
    char *res = 0;

    switch (idx) {
    case 1:
        res = p->a;
        break;
    case 2:
        res = p->b;
        break;
    case 3:
        res = p->c;
        break;
    }
    return res;
}
