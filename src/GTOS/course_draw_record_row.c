typedef union {
    struct { short x0, y0, x1, y1; } s;
    int words[2];
} RecordLine;

struct TimeRecord {
    char driver[4];
    unsigned int time;
    unsigned short car;
};

int menu_palette_color(int, int);
int pack_gray_rgb(int);
void draw_time(int, int, int, unsigned char *);
int draw_text_kerned(int, int, int, int, int);
int font_text_width_spaced(int, int, int);
int car_display_name(int);
void bmp_font_set_color(unsigned int);
char *format_lap_time(char *, unsigned int);
void *add_rect_outline();

#if defined(VERSION_US)
extern char g_gtos_us_no_records_label[];
int machine_name(int);
#elif defined(VERSION_EU)
extern char g_gtos_eu_no_records_label[];
int machine_name(int);
#else
extern char k_gtos_jp_record_none_label[];
#endif

void course_draw_record_row(int screen, int x, int y, int brightness, struct TimeRecord *record, int color)
{
    RecordLine line;
    unsigned char time[16];
    RecordLine bounds;

    bmp_font_set_color(menu_palette_color(0, brightness));
    if (record->time == 0) {
#if defined(VERSION_US)
        draw_text_kerned(screen, x - 40, y, (int)g_gtos_us_no_records_label, 0);
#elif defined(VERSION_EU)
        draw_text_kerned(screen, x - 40, y, (int)g_gtos_eu_no_records_label, 0);
#else
        draw_text_kerned(screen, x - 40, y, (int)k_gtos_jp_record_none_label, 0);
#endif
    } else {
        int car;
        int carWidth, driverWidth, width, row, right;

        format_lap_time((char *)time, record->time);
        draw_time(screen, x - 40, y, time);
        bmp_font_set_color(pack_gray_rgb(brightness));
        row = y + 10;
#if defined(VERSION_US)
        car = machine_name(record->car);
#elif defined(VERSION_EU)
        car = machine_name(record->car);
#else
        car = car_display_name(record->car);
#endif
        carWidth = font_text_width_spaced(1, car, 0);
        driverWidth = font_text_width_spaced(1, (int)record, 1);
        right = carWidth - 128;
        draw_text_kerned(screen, x - right, row, car, 0);
        draw_text_kerned(screen, x - 120, row, (int)record, 1);
        width = 246 - carWidth - driverWidth;
        if (width - 2 > 0) {
            short yy;
            short x0, x1;
            int offset = driverWidth - 120;
            int left = x + offset;
            x0 = left + 2;
            yy = y + 17;
            x1 = left + width - 1;
            bounds.s.x0 = x0;
            bounds.s.y0 = yy;
            bounds.s.x1 = x1;
            bounds.s.y1 = yy;
            line = bounds;
            add_rect_outline(screen, &line, color);
        }
    }
}
