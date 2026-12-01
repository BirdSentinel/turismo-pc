extern unsigned short g_gtmenu_cur_page_id;
int garage_get_current_car(void);
void garage_get_car(int);
int license_get_award(int);
int champ_requirement_met(void);
void menu_play_sfx_gtmenu(int);
void confirm_open(int, int, unsigned short, int);

int check_league_entry(int a0)
{
    int ok = 0;

    if (garage_get_current_car() < 0) {
        return 0;
    }
    garage_get_car(garage_get_current_car());
    switch (a0) {
    case 0:
        ok = (license_get_award(1) != 0);
        if (!ok) {
            menu_play_sfx_gtmenu(6);
            confirm_open(5, 0, g_gtmenu_cur_page_id, 2);
        }
        break;
    case 1:
        ok = (license_get_award(2) != 0);
        if (!ok) {
            menu_play_sfx_gtmenu(6);
            confirm_open(6, 0, g_gtmenu_cur_page_id, 2);
        }
        break;
    case 2:
        ok = (license_get_award(2) != 0);
        if (!ok) {
            menu_play_sfx_gtmenu(6);
            confirm_open(6, 0, g_gtmenu_cur_page_id, 2);
        }
        break;
    case 3:
        ok = champ_requirement_met();
        if (!ok) {
            menu_play_sfx_gtmenu(6);
            confirm_open(16, 0, g_gtmenu_cur_page_id, 2);
            break;
        }
        ok = (license_get_award(3) != 0);
        if (!ok) {
            menu_play_sfx_gtmenu(6);
            confirm_open(7, 0, g_gtmenu_cur_page_id, 2);
        }
        break;
    }
    return ok;
}
