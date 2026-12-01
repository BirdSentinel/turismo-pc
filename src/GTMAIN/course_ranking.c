#include "time_record.h"

char *strip_arcade_course_prefix();
int menu_palette_color_gtmain();
int menu_pulse_channel_gtmain();
int draw_spaced_text();
int font_text_width_spaced_gtos_us();
int draw_record_row();
int font_set_face();
void font_set_mode();
int font_set_tint();
int find_course_by_name();
int course_name_by_index();

typedef struct {
    short scroll_off;
    signed char idx[24];
    unsigned char alpha[24];
    short x[24];
    short y[24];
} MenuLayout;

void draw_course_ranking(void *ot, int x, int y, int bright, int course, MenuLayout *layout, struct TimeRecord *ranks, char **courses, int highlight)
{
    char *title;
    int i;
    int rank;
    struct TimeRecord *entry;
    int row_y;
    int alpha;
    int flag;

    font_set_mode(2);
    font_set_tint(menu_palette_color_gtmain(3, bright >> 1));
    if (highlight != 0) {
        font_set_tint(menu_palette_color_gtmain(6, menu_pulse_channel_gtmain(0, bright >> 1)));
    }
    font_set_face(2);
    title = strip_arcade_course_prefix(course_name_by_index(find_course_by_name(courses[course])));
    draw_spaced_text(ot, x - (font_text_width_spaced_gtos_us(2, title, 0) >> 1), y + 0x30, title, 0);
    for (i = 0; (rank = layout->idx[i]) >= 0; ++i) {
        /* kept: the plain form compiles differently; cause not established */
        flag = 1;
        row_y = layout->y[i];
        alpha = layout->alpha[i];
        entry = &ranks[rank];
        draw_record_row(ot, rank, 8, x - 0x7a, row_y, alpha, entry->name, entry->time, entry->car, 0, flag);
    }
}
