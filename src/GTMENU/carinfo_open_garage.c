/* Car-info screen: open it for a car of the player's garage. */
#include "carinfo.h"
#include "garage_car.h"

struct CarPreviewViewportRect {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
} __attribute__((aligned(4)));
extern CarListItem g_gtmenu_carinfo_garage_item;
extern char g_gtmenu_carinfo_color_names[];
extern char g_gtmenu_carinfo_car_record[];
extern struct CarPreviewViewportRect g_gtmenu_carinfo_model_rect;
extern int g_gtmenu_active_event_handler;
extern unsigned short g_gtmenu_prev_page_id;
extern unsigned short g_gtmenu_cur_page_id;
extern char g_gtmenu_carinfo_perf_stats[];
extern char g_gtmenu_carinfo_car_spec[];
GarageCar *garage_get_car();
int car_db_get_base();
void carinfo_event();
#if defined(VERSION_US) || defined(VERSION_EU)
int carinfo_more_unavailable();
#endif
int load_menu_page();
void car_preview_set_color_gtmenu();
void car_preview_open_gtmenu(int, struct CarPreviewViewportRect, int, int);
void car_preview_set_dirt();
int car_logo_load();
unsigned short compute_car_dyno_and_gears();
int find_carcode_index();
void build_tuned_car_spec();
int get_car_color_count_gtmenu();
int get_car_color_table();
int find_car_color_code();
int get_car_color_name();
int crt_memcpy();
int crt_strcpy();

int carinfo_open_garage(int slot, int return_page)
{
    GarageCar *car;
    int entry;
    int base;
    int color;
    unsigned short code;
    int index;
    unsigned short code_again;
    int carcode;
    int color_count;
    int colors;
    int names;
    int name;
    int gear_chart[18];
    unsigned short prev_page;

    car = garage_get_car(slot);
    entry = (int)car_db_get_table(13)->entries;
    base = car_db_get_base();
    code = car->code;
    g_gtmenu_carinfo_garage_item.kind = 0;
    carinfo_item = (int)&g_gtmenu_carinfo_garage_item;
#if defined(VERSION_US) || defined(VERSION_EU)
    carinfo_active = 1;
    carinfo_return_page = return_page;
    g_gtmenu_carinfo_garage_item.index = slot;
    carinfo_mode = 2;
    index = code & 0xfff;
    entry += index * 424;
    g_gtmenu_carinfo_garage_item.entry.car = (struct CarDbEntry *)entry;
    {
        int no_more = carinfo_more_unavailable(entry);
        code_again = car->code;
        carinfo_no_more = no_more;
    }
#else
    carinfo_return_page = return_page;
    g_gtmenu_carinfo_garage_item.index = slot;
    carinfo_active = 1;
    index = code & 0xfff;
    entry += index * 448;
    g_gtmenu_carinfo_garage_item.entry.car = (struct CarDbEntry *)entry;
    code_again = car->code;
    carinfo_mode = 2;
#endif
    car_preview_set_color_gtmenu(0, (unsigned int)code_again >> 0xc);
    carcode = find_carcode_index(entry);
    color_count = get_car_color_count_gtmenu(carcode);
    colors = get_car_color_table(carcode);
    color = 0;
    if (color_count > 0) {
        names = (int)g_gtmenu_carinfo_color_names;
        do {
            name = get_car_color_name((car->code & 0xfff) + 1, (char)find_car_color_code(color, colors), base);
            crt_strcpy((color << 6) + names, name);
            ++color;
        } while (color < color_count);
    }
    crt_memcpy((int)g_gtmenu_carinfo_car_record, car, 0x60);
    *(short *)g_gtmenu_carinfo_car_record += 1;
    build_tuned_car_spec((int)g_gtmenu_carinfo_car_spec, (int)g_gtmenu_carinfo_car_record, base);
    compute_car_dyno_and_gears((int)g_gtmenu_carinfo_car_spec, (int)&gear_chart, (int)g_gtmenu_carinfo_perf_stats);
    prev_page = g_gtmenu_cur_page_id;
    g_gtmenu_active_event_handler = (int)carinfo_event;
    g_gtmenu_cur_page_id = CARINFO_PAGE;
    g_gtmenu_prev_page_id = prev_page;
    load_menu_page("GARAGE-CAR.HTM");
    car_preview_open_gtmenu(carinfo_item, g_gtmenu_carinfo_model_rect, car->racing_modification != 0, 0);
    car_preview_set_dirt(car->dirt);
    return car_logo_load(entry);
}
