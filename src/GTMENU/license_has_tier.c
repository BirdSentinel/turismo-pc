struct LicenseTierEntry {
    char pad[7];
    unsigned char val;
};
struct LicenseTierPlayerState {
    char pad[11156];
    struct LicenseTierEntry a;
    struct LicenseTierEntry b;
    struct LicenseTierEntry c;
};
extern struct LicenseTierPlayerState g_gtmenu_gtos_player_state;

int license_has_tier(int idx)
{
    struct LicenseTierPlayerState *p = &g_gtmenu_gtos_player_state;
    int v;

    __asm__("" : "=r"(p) : "0"(p));
    switch (idx) {
    case 2:
        v = p->a.val;
        break;
    case 3:
        v = p->b.val;
        break;
    case 4:
        v = p->c.val;
        break;
    default:
        v = 1;
        break;
    }
    return v != 0;
}
