/* Car-info screen: open it for a list page's car offer; also the screen's state. */
#include "carinfo.h"

struct CarPreviewViewportRect {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
} __attribute__((aligned(4)));
#if defined(VERSION_US) || defined(VERSION_EU)
char carinfo_no_more = 0;
#endif
extern const char k_gtmenu_drivetrain_rr_str[];
extern const char k_gtmenu_drivetrain_mr_str[];
extern const char k_gtmenu_drivetrain_4wd_str[];
extern const char k_gtmenu_drivetrain_ff_str[];
extern const char k_gtmenu_drivetrain_fr_str[];
char carinfo_active = 0;
char carinfo_mode = 0;
short carinfo_return_page = 0;
int carinfo_item = 0;
int carinfo_car_spin = 5;   /* model turn per frame */
char *drive_type_names[5] = {
    (char *)k_gtmenu_drivetrain_fr_str, (char *)k_gtmenu_drivetrain_ff_str, (char *)k_gtmenu_drivetrain_4wd_str, (char *)k_gtmenu_drivetrain_mr_str,
    (char *)k_gtmenu_drivetrain_rr_str,
};
int carinfo_blink_timer = 0;   /* frames, 0..55 */
extern char g_gtmenu_carinfo_confirm_text[];
extern char g_gtmenu_carinfo_color_names[];
extern char g_gtmenu_carinfo_car_record[];
extern struct CarPreviewViewportRect g_gtmenu_carinfo_model_rect;
extern int g_gtmenu_active_event_handler;
extern unsigned short g_gtmenu_prev_page_id;
extern unsigned short g_gtmenu_cur_page_id;
extern char g_gtmenu_carinfo_perf_stats[];
extern char g_gtmenu_carinfo_car_spec[];
int car_db_get_base();
int page_open_carinfo();
void carinfo_event();
#if defined(VERSION_US) || defined(VERSION_EU)
int carinfo_more_unavailable();
#endif
void car_preview_set_color_gtmenu();
void car_preview_open_gtmenu(int, struct CarPreviewViewportRect, int, int);
void car_preview_set_dirt();
int car_logo_load();
int compute_car_dyno_and_gears();
int find_carcode_index();
void build_tuned_car_spec();
int get_car_color_count_gtmenu();
int get_car_color_table();
int find_car_color_by_key();
int find_car_color_code();
int get_car_color_name();
int crt_memset();
int crt_strcpy();

int carinfo_open_list(CarListItem *item, int return_page)
{
    int v1;
    int v2;
    int v3;
    int v4;
    int v5;
    int v6;
    int v9;
    int v8;
    int v10;
    int gear_chart[18];
    unsigned short v11;

    v1 = car_db_get_base();
    v2 = (int)item->entry.car;
    carinfo_return_page = return_page;
    carinfo_item = (int)item;
    crt_memset((int)g_gtmenu_carinfo_confirm_text, 0, 0x80);
    carinfo_active = 1;
    carinfo_mode = 1;
    crt_memset((int)g_gtmenu_carinfo_car_record, 0, 0x60);
#if defined(VERSION_US) || defined(VERSION_EU)
    {
        int unavailable = carinfo_more_unavailable(v2);
        int car = (int)item->entry.car;
        carinfo_no_more = unavailable;
        v3 = find_carcode_index(car);
    }
#else
    v3 = find_carcode_index((int)item->entry.car);
#endif
    v4 = get_car_color_count_gtmenu(v3);
    v5 = get_car_color_table(v3);
    v6 = find_car_color_by_key(item->color, v5);
    if (v6 >= v4 || v6 < 0) {
        v6 = 0;
    }
    car_preview_set_color_gtmenu(0, v6);
    *(short *)g_gtmenu_carinfo_car_record = (short)(item->index + 1 | v6 << 0xc);
    v8 = 0;
    if (v4 > 0) {
        v9 = (int)g_gtmenu_carinfo_color_names;
        do {
            v10 = get_car_color_name(*(unsigned short *)g_gtmenu_carinfo_car_record & 0xfff, find_car_color_code(v8, v5) << 0x18 >> 0x18, v1);
            crt_strcpy((v8 << 6) + v9, v10);
            ++v8;
        } while (v8 < v4);
    }
    build_tuned_car_spec((int)g_gtmenu_carinfo_car_spec, (int)g_gtmenu_carinfo_car_record, v1);
    compute_car_dyno_and_gears((int)g_gtmenu_carinfo_car_spec, (int)&gear_chart, (int)g_gtmenu_carinfo_perf_stats);
    v11 = *(unsigned short *)&g_gtmenu_cur_page_id;
    g_gtmenu_active_event_handler = (int)carinfo_event;
    *(short *)&g_gtmenu_cur_page_id = CARINFO_PAGE;
    *(short *)&g_gtmenu_prev_page_id = v11;
    page_open_carinfo(return_page);
    car_preview_open_gtmenu(carinfo_item, g_gtmenu_carinfo_model_rect, 0, 0);
    car_preview_set_dirt(0);
    return car_logo_load(v2);
}
