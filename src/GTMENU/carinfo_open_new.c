/* Car-info screen: open it for a car by its database index (colour in the top 4 bits). */
#include "carinfo.h"

struct CarPreviewViewportRect {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
} __attribute__((aligned(4)));
extern CarListItem g_gtmenu_carinfo_dealer_offer;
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
int find_car_color_code();
int get_car_color_name();
int crt_memset();
int crt_strcpy();

void carinfo_open_car(unsigned short car_id, int return_page)
{
    int v4;
    int v2;
    int v7;
    int v8;
    int v9;
    int v10;
    int v13;
    int gear_chart[18];
    unsigned short v14;

    v4 = (int)car_db_get_table(13)->entries;
    v2 = car_db_get_base();
#if defined(VERSION_US) || defined(VERSION_EU)
    v4 += (car_id & 0xfff) * 424;
#else
    v4 += (car_id & 0xfff) * 448;
#endif
    g_gtmenu_carinfo_dealer_offer.kind = 0;
    g_gtmenu_carinfo_dealer_offer.entry.car = (struct CarDbEntry *)v4;
    if (g_gtmenu_carinfo_dealer_offer.entry.car->price == 0) {
        g_gtmenu_carinfo_dealer_offer.not_for_sale = 1;
    } else {
        g_gtmenu_carinfo_dealer_offer.not_for_sale = 0;
    }
    g_gtmenu_carinfo_dealer_offer.index = car_id;
    carinfo_item = (int)&g_gtmenu_carinfo_dealer_offer;
    carinfo_return_page = return_page;
    crt_memset((int)g_gtmenu_carinfo_confirm_text, 0, 0x80);
    carinfo_active = 1;
    carinfo_mode = 0;
    crt_memset((int)g_gtmenu_carinfo_car_record, 0, 0x60);
    *(short *)g_gtmenu_carinfo_car_record = (short)((car_id & 0xfff) + 1);
#if defined(VERSION_US) || defined(VERSION_EU)
    carinfo_no_more = carinfo_more_unavailable(v4);
#endif
    v7 = find_carcode_index(v4);
    v8 = get_car_color_count_gtmenu(v7);
    v9 = get_car_color_table(v7);
    v10 = 0;
    if (v8 > 0) {
        do {
            v13 = get_car_color_name((car_id & 0xfff) + 1, find_car_color_code(v10, v9) << 0x18 >> 0x18, v2);
            crt_strcpy((v10 << 6) + (int)g_gtmenu_carinfo_color_names, v13);
            ++v10;
        } while (v10 < v8);
    }
    car_preview_set_color_gtmenu(0, car_id >> 0xc);
    build_tuned_car_spec((int)g_gtmenu_carinfo_car_spec, (int)g_gtmenu_carinfo_car_record, v2);
    compute_car_dyno_and_gears((int)g_gtmenu_carinfo_car_spec, (int)&gear_chart, (int)g_gtmenu_carinfo_perf_stats);
    v14 = *(unsigned short *)&g_gtmenu_cur_page_id;
    g_gtmenu_active_event_handler = (int)carinfo_event;
    *(short *)&g_gtmenu_cur_page_id = CARINFO_PAGE;
    *(short *)&g_gtmenu_prev_page_id = v14;
    page_open_carinfo(return_page);
    car_preview_open_gtmenu(carinfo_item, g_gtmenu_carinfo_model_rect, 0, 0);
    car_preview_set_dirt(0);
    car_logo_load(v4);
}
