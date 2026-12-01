extern unsigned char g_gtmain_coll_corner_valid[2][6][5][4];
extern int g_gtmain_coll_local_corners[2][6][5][4][2];
extern short g_gtmain_coll_toi_frac[6][5];
extern signed char g_gtmain_coll_contact_edge[6][5];
extern signed char g_gtmain_coll_contact_face[6][5];
extern int g_gtmain_coll_buf_idx;

void car_collision_reset(void)
{
    int i, j, k, l, m;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 6; j++) {
            for (k = 0; k < 5; k++) {
                for (l = 0; l < 4; l++) {
                    g_gtmain_coll_corner_valid[i][j][k][l] = 0;
                    for (m = 0; m < 2; m++) {
                        g_gtmain_coll_local_corners[i][j][k][l][m] = 0;
                    }
                    g_gtmain_coll_toi_frac[j][k] = 4096;
                    g_gtmain_coll_contact_edge[j][k] = -1;
                    g_gtmain_coll_contact_face[j][k] = -1;
                }
            }
        }
    }
    g_gtmain_coll_buf_idx = 1;
}
