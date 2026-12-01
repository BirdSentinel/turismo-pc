#if !defined(VERSION_US) && !defined(VERSION_EU)
static const char s_race_info_htm[16] = "RACE-INFO.HTM";
char k_gtmenu_jp_str_purchase[8] = "\x8dw\x93\xfc";
char k_gtmenu_jp_str_information[20] = "\x83" "C\x83\x93\x83t\x83H\x83\x81\x81[\x83V\x83\x87\x83\x93";
char k_gtmenu_jp_str_drive[8] = "\x82\xcc\x82\xe9";
char k_gtmenu_jp_str_cancel[8] = "\x82\xe2\x82\xdf\x82\xe9";
char k_gtmenu_jp_str_day_suffix[8] = "\x93\xfa\x96\xda";
static const char s_jp_spec_0[12] = "LENGTH=%dmm";
static const char s_jp_spec_1[12] = "WIDTH=%dmm";
static const char s_jp_spec_2[12] = "HEIGHT=%dmm";
static const char s_jp_spec_3[12] = "TRED.F=%dmm";
static const char s_jp_spec_4[12] = "TRED.R=%dmm";
static const char s_jp_spec_5[16] = "WHEELBASE=%dmm";
static const char s_jp_spec_6[12] = "MASS=%dkg";
static const char s_jp_spec_7[20] = "OUTPUT=%dps/%drpm";
static const char s_jp_spec_8[24] = "TORQUE=%3.2tkg-m/%drpm";
static const char s_jp_spec_9[16] = "SUS.STR.F=%s";
static const char s_jp_spec_10[16] = "SUS.STR.R=%s";
static const char s_jp_spec_11[16] = "TIRE.F=%dinch";
static const char s_jp_spec_12[16] = "TIRE.R=%dinch";
static const char s_jp_spec_13[20] = "DISPLACEMENT=%dcc";
static const char s_jp_spec_14[16] = "ENGINETYPE=%s";
static const char s_jp_spec_15[16] = "ASPIRATION=%s";
static const char s_jp_spec_16[16] = "ASPIRATION=NA";
static const char s_jp_spec_17[16] = "*** RESULTS ***";
static const char s_jp_spec_18[16] = "0-400=00:00:00";
static const char s_jp_spec_19[16] = "0-1000=00:00:00";
static const char s_jp_spec_20[20] = "MAX.SPEED=0000km/h";
static const char s_jp_spec_21[24] = "POWERWEIGHT.RATIO=%2.2t";
const char *k_gtmenu_jp_spec_fmt_table[22] = {
    s_jp_spec_0, s_jp_spec_1, s_jp_spec_2, s_jp_spec_3, s_jp_spec_4, s_jp_spec_5,
    s_jp_spec_6, s_jp_spec_7, s_jp_spec_8, s_jp_spec_9, s_jp_spec_10, s_jp_spec_11,
    s_jp_spec_12, s_jp_spec_13, s_jp_spec_14, s_jp_spec_15, s_jp_spec_16, s_jp_spec_17,
    s_jp_spec_18, s_jp_spec_19, s_jp_spec_20, s_jp_spec_21,
};
#endif

extern int g_gtmenu_race_info_page_id;
extern int g_gtmenu_race_info_prev_handler;
extern int g_gtmenu_active_event_handler;
extern unsigned short g_gtmenu_prev_page_id;
extern unsigned short g_gtmenu_cur_page_id;
void page_set_carspec2_hidden();
int load_menu_page();
int race_info_event();

void race_info_open(int page_id)
{
    struct CallbackSlot { int callback; } *v1;
    int v2;
    unsigned short v3;

    v1 = (struct CallbackSlot *)&g_gtmenu_active_event_handler;
    v2 = v1->callback;
    *(short *)&g_gtmenu_race_info_page_id = page_id;
    g_gtmenu_race_info_prev_handler = v2;
    page_set_carspec2_hidden(1);
    v3 = *(unsigned short *)&g_gtmenu_cur_page_id;
    v1->callback = (int)race_info_event;
    *(short *)&g_gtmenu_cur_page_id = 0x297;
    *(short *)&g_gtmenu_prev_page_id = v3;
#if !defined(VERSION_US) && !defined(VERSION_EU)
    load_menu_page((int)s_race_info_htm);
#else
    load_menu_page((int)"RACE-INFO.HTM");
#endif
}
