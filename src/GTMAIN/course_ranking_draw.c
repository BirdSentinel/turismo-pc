struct RankingScreenRect {
    short left, top, right, bottom;
} __attribute__((aligned(4)));
static inline struct RankingScreenRect make_rect(short left, short top, short right, short bottom)
{
    struct RankingScreenRect r;
    r.left = left;
    r.top = top;
    r.right = right;
    r.bottom = bottom;
    return r;
}
struct CourseRankingTabState {
    signed char f0;
    signed char f1;
    short f2;
    short f4;
    short f6;
    short f8;
    unsigned char fa;
    unsigned char fb;
    unsigned char pad[4];
};
extern signed char g_gtmain_quick_menu_kind;
extern signed char g_gtmain_records_selected_course;
extern char g_gtmain_sim_time_attack_rankings[];
extern char g_gtmain_arcade_time_attack_rankings[];
extern int k_gtmain_ranking_hifi_course_names;
extern int k_gtmain_ranking_course_names;
extern int g_gtmain_records_course_grid_state;
extern int g_gtos_frontend_scroll_state;
void menu_list_draw(struct CourseRankingTabState *, void *, void *, int, int, int, int);
void scroll_menu_draw(void *, void *, int, int, int, int, int, void *);
void draw_course_ranking(void *, int, int, int, int, void *, void *, void *, int);
int menu_palette_color_gtmain(int, int);
void *draw_rect_poly(unsigned int *, unsigned int *, unsigned int);
void draw_backdrop();

int course_ranking_draw(void *a0, int a1, int a2, int a3, int a4)
{
    struct CourseRankingTabState tab;
    unsigned char buf[152];
    struct RankingScreenRect r;
    char *base;
    void *info;
    int idx;
    if (g_gtmain_quick_menu_kind == 8) {
        base = g_gtmain_sim_time_attack_rankings;
        info = &k_gtmain_ranking_hifi_course_names;
    } else {
        base = g_gtmain_arcade_time_attack_rankings;
        info = &k_gtmain_ranking_course_names;
    }
    menu_list_draw(&tab, a0, &g_gtmain_records_course_grid_state, a1 + 160, a2 + 56, a4, 1);
    idx = tab.f1;
    if (idx >= 0) {
        scroll_menu_draw(a0, &g_gtos_frontend_scroll_state, tab.f6, a2 + 76, a3, tab.fb, 1, buf);
        draw_course_ranking(a0, tab.f6, a2, tab.fb, idx, buf, base + idx * 180 + 20, info, idx == g_gtmain_records_selected_course);
    }
    idx = tab.f0;
    scroll_menu_draw(a0, &g_gtos_frontend_scroll_state, tab.f2, a2 + 76, a3, tab.fa, 1, buf);
    draw_course_ranking(a0, tab.f2, a2, tab.fa, idx, buf, base + idx * 180 + 20, info, idx == g_gtmain_records_selected_course);
    r = make_rect(a1, a2 + 48, a1 + 319, a2 + 64);
    draw_rect_poly((unsigned int *)a0, (unsigned int *)&r, menu_palette_color_gtmain(5, a4 >> 1));
    draw_backdrop(a0, a1, a2, a4);
    return 0;
}
