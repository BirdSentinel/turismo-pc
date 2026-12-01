void replay_list_draw(int, int, int, int, int, int, int);
void draw_menu_background(int, int, int, int, int, int);

int demo_replay_draw(int a0, int a1, int a2, int a3, int a4)
{
    int h;
    replay_list_draw(a0, a1, a2, a3, a4, 3, 0);
    h = a4 >> 1;
    draw_menu_background(a0 + 8000, a1, a2, h, h, h);
    return 0;
}
