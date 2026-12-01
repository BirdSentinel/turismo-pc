extern signed char g_gtmain_license_ui_choice;
extern signed char g_gtmain_license_desc_scroll_max;
extern short g_gtmain_finish_phase;
int set_player_transmission(int);
void start_license_test(void);
void reset_license_scroll(void);

void license_screen_confirm(void)
{
    reset_license_scroll();
    g_gtmain_license_desc_scroll_max = 0;
    switch (g_gtmain_finish_phase) {
    case 1:
        g_gtmain_finish_phase = 2;
        set_player_transmission(g_gtmain_license_ui_choice != 0);
        break;
    case 2:
        g_gtmain_finish_phase = 1;
        if (g_gtmain_license_ui_choice == 0) {
            return;
        }
        break;
    default:
        return;
    }
    start_license_test();
}
