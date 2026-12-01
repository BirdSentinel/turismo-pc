/* Open the car-spec page for a car, keeping the page and event handler to return to. */
extern short car_spec_return_page;
extern char car_spec_mode;
extern char car_spec_page;
extern int car_spec_car;
extern int g_gtmenu_car_spec_record;
extern int car_spec_power;
extern int g_gtmenu_car_spec_prev_handler;
extern int g_gtmenu_active_event_handler;
extern unsigned short g_gtmenu_prev_page_id;
extern unsigned short g_gtmenu_cur_page_id;
void page_set_carspec2_hidden();
int load_menu_page();
extern const char g_car_spec_htm[];
void car_spec_event();

void car_spec_open(int car, int record, int power, int return_page, int mode)
{
    int prev_handler;
    unsigned short page_id;

    prev_handler = g_gtmenu_active_event_handler;
    car_spec_return_page = return_page;
    car_spec_car = car;
    g_gtmenu_car_spec_record = record;
    car_spec_power = power;
    car_spec_page = 0;
    car_spec_mode = mode;
    g_gtmenu_car_spec_prev_handler = prev_handler;
    if ((signed char)mode == 2) {
        page_set_carspec2_hidden(0);
    } else {
        page_set_carspec2_hidden(1);
    }
    page_id = g_gtmenu_cur_page_id;
    g_gtmenu_active_event_handler = (int)car_spec_event;
    g_gtmenu_cur_page_id = 0x294;
    g_gtmenu_prev_page_id = page_id;
    load_menu_page((int)g_car_spec_htm);
}
