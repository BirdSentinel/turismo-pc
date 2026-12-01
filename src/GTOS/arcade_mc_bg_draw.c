extern signed char g_gtos_mc_bg_tint_mode;
void arcade_xa_poll(void);
void draw_menu_background(int, int, int, int, int, int);

void arcade_mc_bg_draw(int a0, int a1, int a2, int a3)
{
    int g = a3 >> 2;
    int r, b;
    if (g_gtos_mc_bg_tint_mode == 0) {
        r = g;
        b = (a3 >> 1) - (a3 >> 3);
    } else {
        r = (a3 >> 1) - (a3 >> 3);
        b = g;
    }
    arcade_xa_poll();
    draw_menu_background(a0, a1, a2, r, g, b);
}
