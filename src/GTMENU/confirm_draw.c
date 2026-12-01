#include "menu_overlays.h"

const char k_gtmenu_confirm_htm_false_racing[20] = "FALSE-RACING.HTM";
const char k_gtmenu_confirm_htm_need_lightweight[24] = "NEED-LIGHTWEIGHT.HTM";
const char k_gtmenu_confirm_htm_need_4wd[16] = "NEED-4WD.HTM";
const char k_gtmenu_confirm_htm_need_fr[12] = "NEED-FR.HTM";
const char k_gtmenu_confirm_htm_need_ff[12] = "NEED-FF.HTM";
const char k_gtmenu_confirm_htm_need_normal[16] = "NEED-NORMAL.HTM";
const char k_gtmenu_confirm_htm_need_ba[12] = "NEED-BA.HTM";
const char k_gtmenu_confirm_htm_need_jb[12] = "NEED-JB.HTM";
const char k_gtmenu_confirm_htm_need_ja[12] = "NEED-JA.HTM";
const char k_gtmenu_confirm_htm_need_champ[16] = "NEED-CHAMP.HTM";
const char k_gtmenu_confirm_htm_more_money[16] = "MORE-MONEY.HTM";
const char k_gtmenu_confirm_htm_save_complete[20] = "save-complete.htm";
const char k_gtmenu_confirm_htm_empty[4] = "";
const char k_gtmenu_confirm_htm_regulation[16] = "REGURATION.HTM";
const char k_gtmenu_confirm_htm_get_license[16] = "GET-LICENSE.HTM";
const char k_gtmenu_confirm_htm_need_ia[12] = "NEED-IA.HTM";
const char k_gtmenu_confirm_htm_need_a[12] = "NEED-A.HTM";
const char k_gtmenu_confirm_htm_need_b[12] = "NEED-B.HTM";
const char k_gtmenu_confirm_htm_machine[12] = "MACHINE.HTM";
const char k_gtmenu_confirm_htm_change[12] = "CHANGE.HTM";
const char k_gtmenu_confirm_htm_sell_confirm[20] = "SELL-CONFIRM.HTM";
const char k_gtmenu_confirm_htm_buy_parts_conf2[20] = "buy-parts-conf2.htm";
const char k_gtmenu_confirm_htm_buy_confirm[16] = "BUY-CONFIRM.HTM";

int confirm_active = 0;
#ifdef VERSION_US
asm("\t.globl\tg_gtmenu_eu_logo_idx_us_confirm\ng_gtmenu_eu_logo_idx_us_confirm = confirm_active\n");
#elif defined(VERSION_EU)
asm("\t.globl\tg_gtmenu_eu_confirm_open_flag\ng_gtmenu_eu_confirm_open_flag = confirm_active\n");
#endif
short confirm_return_page = 0;
unsigned short g_gtmenu_confirm_saved_item_id = 0;
int g_gtmenu_confirm_subject_text = 0;
char g_gtmenu_confirm_subject_kind = 0;
char confirm_kind = 0;
char g_gtmenu_confirm_show_power_diff = 0;
void menu_font_select();
void menu_font_set_color();
int menu_font_measure_text();
int menu_font_draw_text();
int darken_box();
int get_power_before_part();
int get_power_after_part();
int get_front_ot();
void draw_logo();
int draw_game_day();
void crt_sprintf_gtos_alias();
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmenu_loc_power_unit_label[];
#endif

#define CONVERT_VALUES(left, right, lv, rv) do {     (lv) = (left) * 1000 / 1014;     (rv) = (right) * 1000 / 1014; } while (0)

int draw_game_day_us();
int draw_game_day_eu();

void confirm_draw(void)
{
    int v1;
    short v2;
    int v3;
    int v4;
    int v5;
    int v6;
    int v7;
    int v8;
    int power_text[8];
    union {
        struct {
            short x0;
            short y0;
            short x1;
            short y1;
        } s;
        int w[2];
    } rect, mask_bounds;
    int v11;
#if defined(VERSION_US) || defined(VERSION_EU)
    int y;
    int n7;
    int n8;
    char *unit;
    int w1;
    int w2;
#endif

    v1 = get_front_ot();
    v2 = *(char *)&g_gtmenu_confirm_subject_kind;
    v3 = g_gtmenu_confirm_subject_text;
    if (v2 == 0) {
#ifdef VERSION_EU
        draw_logo(v1, 0xc0, 0xb0);
#else
        draw_logo(v1, 0xc0, 0xa0);
#endif
    } else {
        v4 = *(char *)&g_gtmenu_confirm_subject_kind;
        if (v4 == 1) {
            menu_font_select(0);
            menu_font_set_color(0x808080);
            if (v3 != 0) {
                v5 = 0x280 - menu_font_measure_text(0, v3);
#ifdef VERSION_EU
                menu_font_draw_text(v1, (short)(v5 / 2), 0xc4, v3);
#else
                menu_font_draw_text(v1, (short)(v5 / 2), 0xb4, v3);
#endif
            }
        }
    }
    v6 = *(char *)&g_gtmenu_confirm_show_power_diff;
    if (v6 != 0) {
        v7 = get_power_before_part();
        v8 = get_power_after_part();
#if defined(VERSION_US) || defined(VERSION_EU)
        /* kept: the plain form compiles differently; cause not established */
        __asm__ volatile ("");
#ifdef VERSION_EU
        y = 0x130;
#else
        y = 0x120;
#endif
        if (v7 == v8) {
#ifdef VERSION_EU
            mask_bounds.s.y0 = 0x122;
#else
            mask_bounds.s.y0 = 0x112;
#endif
            mask_bounds.s.x1 = 0x27f;
            mask_bounds.s.x0 = 0;
#ifdef VERSION_EU
            mask_bounds.s.y1 = 0x152;
#else
            mask_bounds.s.y1 = 0x142;
#endif
            rect = mask_bounds;
            darken_box(v1, (int)&rect, 0xff);
        } else {
            n7 = v7 * 1000 / 1014;
            unit = g_gtmenu_loc_power_unit_label;
            n8 = v8 * 1000 / 1014;
            /* kept: the plain form compiles differently; cause not established */
            __asm__ ("" : "=r" (unit) : "0" (unit));
            /* kept: the plain form compiles differently; cause not established */
            if (v7 != v8) {
                crt_sprintf_gtos_alias((int)&power_text, (int)"%d%s", n7, unit);
                menu_font_set_color(0x347500);
                menu_font_select(1);
                w1 = y;
                menu_font_draw_text(v1, 0xe5, w1, (int)&power_text);
                crt_sprintf_gtos_alias((int)&power_text, (int)"%d%s", n8, unit);
                menu_font_set_color(0x8080);
                menu_font_select(1);
                menu_font_draw_text(v1, 0x160, w1, (int)&power_text);
            } else {
                crt_sprintf_gtos_alias((int)&power_text, (int)"%d%s", n7, unit);
                menu_font_set_color(0x347500);
                menu_font_select(1);
                w2 = y;
                menu_font_draw_text(v1, 0xe5, w2, (int)&power_text);
                crt_sprintf_gtos_alias((int)&power_text, (int)"%d%s", n8, unit);
                menu_font_set_color(0x8080);
                menu_font_select(1);
                menu_font_draw_text(v1, 0x160, w2, (int)&power_text);
            }
            /* kept: the plain form compiles differently; cause not established */
            w1 = 0;
            w2 = 0;
        }
#else
        if (v7 == v8) {
            mask_bounds.s.y0 = 0x112;
            mask_bounds.s.x1 = 0x27f;
            mask_bounds.s.x0 = 0;
            mask_bounds.s.y1 = 0x12f;
            rect = mask_bounds;
            darken_box(v1, (int)&rect, 0xff);
        } else {
            crt_sprintf_gtos_alias((int)&power_text, (int)"%dps", v7);
            menu_font_set_color(0x347500);
            menu_font_select(1);
            menu_font_draw_text(v1, 0xc0, 0x116, (int)&power_text);
            crt_sprintf_gtos_alias((int)&power_text, (int)"%dps", v8);
            menu_font_set_color(0x8080);
            menu_font_select(1);
            menu_font_draw_text(v1, 0x150, 0x116, (int)&power_text);
        }
#endif
    }
    v11 = *(char *)&confirm_kind;
    if (v11 == 0xe) {
        draw_current_car_name(v1);
        draw_credit_balance(v1);
#ifdef VERSION_US
        draw_game_day_us(v1);
#elif defined(VERSION_EU)
        draw_game_day_eu(v1);
#else
        draw_game_day(v1);
#endif
    }
}

extern int g_gtmenu_confirm_prev_handler;
extern int g_gtmenu_active_event_handler;
extern unsigned short g_gtmenu_prev_page_id;
extern unsigned short g_gtmenu_cur_page_id;
extern char *g_gtmenu_hovered_link_cmd;

int garage_car_count(void);
void *garage_get_car(int);
void garage_set_current_car(int);
int garage_get_current_car(void);
void bgm_stop(void);
void bgm_start_fade(int);
void menu_play_sfx_gtmenu(int);
int carinfo_buy_car(void);
void load_menu_page(const char *);
int buy_part(void);
void put_on_part(unsigned short *);
void compute_car_spec_summary(void *);
void confirm_close(void);
int used_sell_car(void);
int strcmp(char *, const char *);
int strncmp(char *, char *, int);

static void confirm_accept_close(void)
{
    menu_play_sfx_gtmenu(5);
    confirm_close();
}

static void confirm_cancel_close(void)
{
    menu_play_sfx_gtmenu(3);
    confirm_close();
}

int confirm_command(void)
{
    int ret = 0;
    char *cmd = g_gtmenu_hovered_link_cmd;

    if (strcmp(cmd, "SELL_OK") == 0) {
        menu_play_sfx_gtmenu(5);
        if (used_sell_car() == 0) {
            menu_play_sfx_gtmenu(6);
        } else {
            load_menu_page("SELL.HTM");
            bgm_stop();
            menu_play_sfx_gtmenu(10);
        }
    } else if (strcmp(cmd, "BUY_OK") == 0) {
        if (g_gtmenu_confirm_subject_kind == 0) {
            switch (carinfo_buy_car()) {
            case 0:
                menu_play_sfx_gtmenu(5);
                load_menu_page("BUY-CAR-CONF.HTM");
                bgm_stop();
                menu_play_sfx_gtmenu(8);
                break;
            case 1:
                menu_play_sfx_gtmenu(5);
                load_menu_page("BUY.HTM");
                bgm_stop();
                menu_play_sfx_gtmenu(8);
                break;
            case 2:
                menu_play_sfx_gtmenu(6);
                load_menu_page(k_gtmenu_confirm_htm_more_money);
                break;
            case 3:
                menu_play_sfx_gtmenu(6);
                load_menu_page("MORE-LAND.HTM");
                break;
            }
        } else if (g_gtmenu_confirm_subject_kind == 1) {
            switch (buy_part()) {
            case 0:
                menu_play_sfx_gtmenu(5);
                load_menu_page("BUY-PARTS-CONF.HTM");
                bgm_stop();
                menu_play_sfx_gtmenu(8);
                break;
            case 1:
                menu_play_sfx_gtmenu(5);
                load_menu_page("BUY.HTM");
                bgm_stop();
                menu_play_sfx_gtmenu(8);
                break;
            case 2:
                menu_play_sfx_gtmenu(6);
                load_menu_page(k_gtmenu_confirm_htm_more_money);
                break;
            case 8:
                menu_play_sfx_gtmenu(6);
                load_menu_page("ALREADY.HTM");
                break;
            case 7:
                menu_play_sfx_gtmenu(6);
                load_menu_page("ALREADYOFRACE.HTM");
                break;
            case 4:
                menu_play_sfx_gtmenu(6);
                load_menu_page("NEEDST1.HTM");
                break;
            case 5:
                menu_play_sfx_gtmenu(6);
                load_menu_page("NEEDST2.HTM");
                break;
            case 6:
                menu_play_sfx_gtmenu(6);
                load_menu_page("NEEDST3.HTM");
                break;
            }
        }
    } else if (strcmp(cmd, "DO_OK") == 0) {
        switch (buy_part()) {
        case 0:
        case 1:
            menu_play_sfx_gtmenu(5);
            g_gtmenu_confirm_show_power_diff = 1;
            load_menu_page("puton2.HTM");
            bgm_stop();
            menu_play_sfx_gtmenu(8);
            break;
        case 2:
            menu_play_sfx_gtmenu(6);
            load_menu_page(k_gtmenu_confirm_htm_more_money);
            break;
        case 8:
            menu_play_sfx_gtmenu(6);
            load_menu_page("ALREADY.HTM");
            break;
        case 7:
            menu_play_sfx_gtmenu(6);
            load_menu_page("ALREADYOFRACE.HTM");
            break;
        case 4:
            menu_play_sfx_gtmenu(6);
            load_menu_page("NEEDST1.HTM");
            break;
        case 5:
            menu_play_sfx_gtmenu(6);
            load_menu_page("NEEDST2.HTM");
            break;
        case 6:
            menu_play_sfx_gtmenu(6);
            load_menu_page("NEEDST3.HTM");
            break;
        }
    } else if (strcmp(cmd, "OK") == 0) {
        menu_play_sfx_gtmenu(5);
        bgm_start_fade(5000);
        if (g_gtmenu_confirm_show_power_diff != 0) {
            compute_car_spec_summary(garage_get_car(garage_get_current_car()));
        }
        confirm_close();
    } else if (strcmp(cmd, "CANCEL") == 0) {
        menu_play_sfx_gtmenu(3);
        bgm_start_fade(5000);
        g_gtmenu_confirm_show_power_diff = 0;
        confirm_close();
        ret = 0;
    } else if (strcmp(cmd, "BUY_CHANGE_OK") == 0) {
        menu_play_sfx_gtmenu(5);
        bgm_start_fade(5000);
        g_gtmenu_confirm_show_power_diff = 0;
        garage_set_current_car(garage_car_count() - 1);
        g_gtmenu_prev_page_id = g_gtmenu_cur_page_id;
        g_gtmenu_cur_page_id = 0x292;
        load_menu_page(k_gtmenu_confirm_htm_change);
    } else if (strcmp(cmd, "BUY_PUTON_OK") == 0) {
        menu_play_sfx_gtmenu(5);
        bgm_start_fade(5000);
        g_gtmenu_confirm_show_power_diff = 1;
        put_on_part(garage_get_car(garage_get_current_car()));
        g_gtmenu_prev_page_id = g_gtmenu_cur_page_id;
        g_gtmenu_cur_page_id = 0x292;
        load_menu_page("puton.htm");
    } else if (strcmp(cmd, "POOR_OK") == 0) {
        confirm_cancel_close();
    } else if (strcmp(cmd, "LAND_OK") == 0) {
        confirm_cancel_close();
    } else if (strcmp(cmd, "ALREADY_OK") == 0) {
        confirm_accept_close();
    } else if (strcmp(cmd, "MACHINE_OK") == 0) {
        confirm_cancel_close();
    } else if (strcmp(cmd, "NEED_B_OK") == 0) {
        confirm_cancel_close();
    } else if (strcmp(cmd, "NEED_A_OK") == 0) {
        confirm_cancel_close();
    } else if (strcmp(cmd, "NEED_IA_OK") == 0) {
        confirm_cancel_close();
    } else if (strcmp(cmd, "GET_LICENSE_OK") == 0) {
        confirm_cancel_close();
    } else if (strcmp(cmd, "REGURATION_OK") == 0) {
        confirm_cancel_close();
    } else if (strcmp(cmd, "ALREADYOFRACE_OK") == 0) {
        confirm_accept_close();
    } else if (strncmp(cmd, "NEEDST", 6) == 0) {
        confirm_accept_close();
    } else if (strcmp(cmd, "NEED_CHAMP") == 0) {
        confirm_accept_close();
    } else if (strcmp(cmd, "SAVEDONE_OK") == 0) {
        menu_play_sfx_gtmenu(5);
        confirm_active = 0;
        g_gtmenu_active_event_handler = g_gtmenu_confirm_prev_handler;
        g_gtmenu_prev_page_id = g_gtmenu_cur_page_id;
        g_gtmenu_cur_page_id = 3;
        load_menu_page("LOADSAVE.HTM");
    } else if (confirm_kind != 14) {
        menu_play_sfx_gtmenu(6);
    }

    return ret;
}
