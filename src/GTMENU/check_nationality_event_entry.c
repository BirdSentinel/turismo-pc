extern unsigned short g_gtmenu_cur_page_id;
int garage_get_current_car(void);
int garage_get_car(int);
int license_get_award(int);
int car_matches_race_filter(int, int, int);
void menu_play_sfx_gtmenu(int);
void confirm_open(int, int, unsigned short, int);

int check_nationality_event_entry(int event_id)
{
    int ok;
    int car;

    if (garage_get_current_car() < 0) {
        return 0;
    }
    car = garage_get_car(garage_get_current_car());
    switch (event_id) {
    case 3:
        ok = license_get_award(2) != 0;
        if (!ok) {
            menu_play_sfx_gtmenu(6);
            confirm_open(6, 0, g_gtmenu_cur_page_id, 2);
        }
        break;
    case 4:
        ok = license_get_award(2) != 0;
        if (!ok) {
            menu_play_sfx_gtmenu(6);
            confirm_open(6, 0, g_gtmenu_cur_page_id, 2);
        } else {
            ok = ok && (car_matches_race_filter(car, 0, 0) || car_matches_race_filter(car, 0, 1));
            if (!ok) {
                menu_play_sfx_gtmenu(6);
                confirm_open(17, 0, g_gtmenu_cur_page_id, 2);
            }
        }
        break;
    case 5:
        ok = license_get_award(2) != 0;
        if (!ok) {
            menu_play_sfx_gtmenu(6);
            confirm_open(6, 0, g_gtmenu_cur_page_id, 2);
        } else {
            ok = ok && (car_matches_race_filter(car, 0, 0) || car_matches_race_filter(car, 0, 2));
            if (!ok) {
                menu_play_sfx_gtmenu(6);
                confirm_open(18, 0, g_gtmenu_cur_page_id, 2);
            }
        }
        break;
    case 6:
        ok = license_get_award(2) != 0;
        if (!ok) {
            menu_play_sfx_gtmenu(6);
            confirm_open(6, 0, g_gtmenu_cur_page_id, 2);
        } else {
            ok = ok && (car_matches_race_filter(car, 0, 1) || car_matches_race_filter(car, 0, 2));
            if (!ok) {
                menu_play_sfx_gtmenu(6);
                confirm_open(19, 0, g_gtmenu_cur_page_id, 2);
            }
        }
        break;
    case 7:
    case 8:
        ok = license_get_award(3) != 0;
        if (!ok) {
            menu_play_sfx_gtmenu(6);
            confirm_open(7, 0, g_gtmenu_cur_page_id, 2);
        }
        break;
    case 9:
        ok = license_get_award(3) != 0;
        if (!ok) {
            menu_play_sfx_gtmenu(6);
            confirm_open(7, 0, g_gtmenu_cur_page_id, 2);
        } else {
            ok = ok && !car_matches_race_filter(car, 2, 0) && !car_matches_race_filter(car, 4, 0);
            if (!ok) {
                menu_play_sfx_gtmenu(6);
                confirm_open(25, 0, g_gtmenu_cur_page_id, 2);
            }
        }
        break;
    default:
        ok = 1;
        break;
    }
    return ok;
}
