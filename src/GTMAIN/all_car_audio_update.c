extern int g_gtmain_car_render_sort_head;
void update_car_audio();

void update_all_car_audio(void)
{
    int v1;
    int v2;
    int v3;
    int v4;

    v1 = g_gtmain_car_render_sort_head;
    v2 = 0;
    v3 = 8;
    v4 = 0x1f800000;
    if (v1 != 0) {
        do {
            update_car_audio(v4, v1, v2, v3);
            v1 = *(int *)v1;
            ++v2;
            v3 += 5;
        } while (v1 != 0);
    }
}
