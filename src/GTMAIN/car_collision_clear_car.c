extern unsigned char g_gtmain_coll_corner_valid[2][6][5][4];

void car_collision_clear_car(int idx, int count)
{
    int b, r, i, c;
    for (b = 0; b < 2; b++) {
        r = idx;
        for (i = 0; i < count - 1; i++) {
            for (c = 0; c < 4; c++) {
                g_gtmain_coll_corner_valid[b][r][i][c] = 0;
            }
        }
        for (r = 0; r < count; r++) {
            if (r != idx) {
                i = (idx < r) ? idx : idx - 1;
                for (c = 0; c < 4; c++) {
                    g_gtmain_coll_corner_valid[b][r][i][c] = 0;
                }
            }
        }
    }
}
