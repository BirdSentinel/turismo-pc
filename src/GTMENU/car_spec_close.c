extern short car_spec_return_page;
extern int g_gtmenu_car_spec_prev_handler;
extern int g_gtmenu_active_event_handler;
void page_open_carinfo();

/* Car-spec page: close it, restoring the previous handler, and return to its page. */
void car_spec_close(void)
{
    int v1;
    int v2;

    v1 = g_gtmenu_car_spec_prev_handler;
    v2 = car_spec_return_page;
    g_gtmenu_active_event_handler = v1;
    page_open_carinfo(v2);
}
