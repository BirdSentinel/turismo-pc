extern char k_gtmain_empty_text_label[];
extern char k_gtmain_mc_other_car_file_txt[];
extern char k_gtmain_mc_missing_parts_txt[];
extern char k_gtmain_mc_can_load_txt[];
extern char k_gtmain_eu_mc_overwrite_txt[];
extern char k_gtmain_eu_mc_cancel_txt[];
extern char k_gtmain_eu_mc_new_file_txt[];
extern char k_gtmain_mc_delete_txt[];
extern char g_gtos_setting_delete_mode;
void draw_kanji_string(void *, int, int, unsigned char *);
int kanji_string_width(int);

void setting_list_draw_status(int ot, int x, int y, int status)
{
    char *message;

    switch (status) {
    case -2:
        message = k_gtmain_mc_missing_parts_txt;
        break;
    case -1:
        message = k_gtmain_mc_other_car_file_txt;
        break;
    case 0:
        message = k_gtmain_mc_can_load_txt;
        break;
    case 1:
        message = k_gtmain_eu_mc_overwrite_txt;
        if (g_gtos_setting_delete_mode)
#if defined(VERSION_US) || defined(VERSION_EU)
            message += 53;
#else
            message = k_gtmain_mc_delete_txt;
#endif
        break;
    case 2:
        message = k_gtmain_eu_mc_cancel_txt;
        break;
    case 3:
    default:
        message = k_gtmain_eu_mc_new_file_txt;
        if (g_gtos_setting_delete_mode)
            message = k_gtmain_empty_text_label;
        break;
    }
#if defined(VERSION_US) || defined(VERSION_EU)
    y -= 2;
#endif
    draw_kanji_string((void *)ot, x - (kanji_string_width((int)message) >> 1), y, (unsigned char *)message);
}
