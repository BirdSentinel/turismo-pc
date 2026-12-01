extern char g_gtend_disp[];
void ot_pool_draw(int);

void disp_draw_ot(int alternate)
{
    int *state = (int *)g_gtend_disp;
    int value;

    if (!alternate)
        value = state[62];
    else
        value = state[63];
    ot_pool_draw(value);
}
