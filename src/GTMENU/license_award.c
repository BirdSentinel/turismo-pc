struct LicenseAwardSlot {
    char pad[7];
    unsigned char val;
};
struct LicenseAwardPlayerState {
    char pad[11156];
    struct LicenseAwardSlot a;
    struct LicenseAwardSlot b;
    struct LicenseAwardSlot c;
};
extern struct LicenseAwardPlayerState g_gtmenu_gtos_player_state;

int license_get_award(int idx)
{
    struct LicenseAwardPlayerState *p = &g_gtmenu_gtos_player_state;
    int res = 0;

    switch (idx) {
    case 1:
        res = p->a.val;
        break;
    case 2:
        res = p->b.val;
        break;
    case 3:
        res = p->c.val;
        break;
    }
    return res;
}
