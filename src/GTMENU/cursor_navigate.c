typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
} CursorNavRect;

extern int g_gtmenu_cursor_gliding;
static short k_gtmenu_nav_dir_vectors[10][2] = {
    { 0, 0 },
    { -2896, 2896 },
    { 0, 4096 },
    { 2896, 2896 },
    { -4096, 0 },
    { 0, 0 },
    { 4096, 0 },
    { -2896, -2896 },
    { 0, -4096 },
    { 2896, -2896 },
};
extern int g_gtmenu_cursor_cur_x;
extern int g_gtmenu_nav_rect_count;
extern int g_gtmenu_cursor_cur_y;
extern CursorNavRect *g_gtmenu_nav_rects;

void cursor_move_to_rect(int);
int fixed_sqrt();

int cursor_navigate_dir_gtmenu(int direction)
{
    CursorNavRect *rects = g_gtmenu_nav_rects;
    int count = g_gtmenu_nav_rect_count;
    short *dir = k_gtmenu_nav_dir_vectors[direction];
    int best_idx = -1;
    int dx_dir = dir[0];
    int cur_x = g_gtmenu_cursor_cur_x;
    int cur_y = g_gtmenu_cursor_cur_y;
    int best_score = 0;
    int dy_dir = dir[1];
    int i;
    int res;

    for (i = 0; i < count; i++, rects++) {
        int rx = rects->x;
        int rw = rects->w;
        int ry = rects->y;
        int rh = rects->h;
        if ((unsigned int)(cur_x - rx) >= (unsigned int)rw || (unsigned int)(cur_y - ry) >= (unsigned int)rh) {
            int dx = rx + (rw >> 1) - cur_x;
            int dy = ry + (rh >> 1) - cur_y;
            int dist = fixed_sqrt(dx * dx + dy * dy, 0);
            if (dist != 0) {
                int nx = (dx << 12) / dist;
                int ny = (dy << 12) / dist;
                int dot = ((dx_dir * nx) >> 12) + ((dy_dir * ny) >> 12);
                int inv = 0x1000000 / dist;
                if (dot >= 0) {
                    int j;
                    int score;
                    for (j = 1; j < 2; j++) {
                        dot = (dot * dot) >> 12;
                    }
                    score = (int)(((long long)inv * (long long)dot) >> 12);
                    if (best_score < score) {
                        best_score = score;
                        best_idx = i;
                    }
                }
            }
        }
    }
    res = best_idx;
    if (res >= 0) {
        cursor_move_to_rect(res);
    } else {
        g_gtmenu_cursor_gliding = 1;
        g_gtmenu_cursor_cur_x += (dir[0] * 16) >> 12;
        g_gtmenu_cursor_cur_y += (dir[1] * 16) >> 12;
    }
    return res;
}
