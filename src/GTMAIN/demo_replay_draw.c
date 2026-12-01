void mc_draw_replay_list(int, int, int, int, int, int, int);
void draw_replay_picture(int, int, int, int, int, int);

int demo_replay_draw(int a0, int a1, int a2, int a3, int a4)
{
    int h;
    mc_draw_replay_list(a0, a1, a2, a3, a4, 3, 0);
    h = a4 >> 1;
    draw_replay_picture(a0 + 8000, a1, a2, h, h, h);
    return 0;
}
