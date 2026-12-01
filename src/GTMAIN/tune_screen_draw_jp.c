/* Tune setup screen draw (Japan): the car's name, the setting list, the selected setup page,
   its help line, and the blinking R / R1 button hint. */
#include "player_pad.h"
#include "race_font.h"

/* One frontend icon: its texture page and its sprite's size and texture position. */
typedef struct {
    unsigned char before_tpage_padding;
    unsigned char tpage;
    unsigned char before_wh_padding[6];
    unsigned int wh;
    unsigned int uv;
} IconInfo;

extern char blink_on;
extern char k_gtmain_jp_hint_switch_to_setup[];
extern char g_gtmain_btn_label_r[16];
extern IconInfo k_gtos_frontend_icon_table[];
extern int g_gtmain_setup_selected_category;
extern void *setup_help_pages[3];
extern int g_gtmain_tune_submenu_state;
extern short g_gtmain_player_car_ids[];
extern char *g_gtmain_menu_runner_ptr;
int menu_palette_color_gtmain();
int menu_gray_color();
int draw_spaced_text();
void tune_help_text_draw();
int tune_setup_page();
void tune_icon_menu_draw();
void setup_page_draw();
int car_name_by_index();
int font_set_face();
void font_set_mode();
int font_set_tint();
int add_tpage_prim();
void add_sprite_prim();

extern char k_gtmain_str_change_parts_hdr[];
extern char k_gtmain_btn_label_r1[];
int tune_screen_draw(int ot, int x, int y, int state, int shade)
{
    int xy;
    char *runner;
    int half;
    int title_color;
    int car_id;
    int name;
    int level;
    int selection;
    int icon_color;
    int list_color;
    unsigned char *packet;
    char *label;
    int blink;
    int hint_ot;
    int hint_y;
    int list_y;
    char *sub_active;
    int active;
    char *page;
    int in_page;

    runner = g_gtmain_menu_runner_ptr;
    font_set_face(RACE_FONT_8);
    font_set_mode(0);
    half = shade >> 1;
    title_color = menu_palette_color_gtmain(7, half);
    font_set_tint(title_color);
    car_id = g_gtmain_player_car_ids[0];
    name = car_name_by_index(car_id);
    draw_spaced_text(ot, x + 0x18, y + 0x28, name, 0);
    level = half & 0xff;
    selection = *(char *)&g_gtmain_setup_selected_category;
    icon_color = level | level << 8 | level << 0x10 | 0x1000000;
    list_color = menu_gray_color(half);
    font_set_tint(list_color);
    font_set_face(RACE_FONT_12);
    font_set_mode(2);
    packet = *(unsigned char **)(runner + 0x98);
    label = k_gtmain_btn_label_r1;
    if ((packet[1] & 0xf0) == PAD_TYPE_NEGCON) {
        label = g_gtmain_btn_label_r;
    }
    blink = blink_on;
    if (blink != 0) {
        hint_ot = ot - 0x18;
        xy = (unsigned short)(x + 0x128);
        hint_y = y + 0x14;
        add_sprite_prim(hint_ot, xy | hint_y << 0x10, k_gtos_frontend_icon_table[9].uv, k_gtos_frontend_icon_table[9].wh, icon_color);
        add_tpage_prim(hint_ot, ((k_gtos_frontend_icon_table[0].tpage | 0x20) << 0x18 >> 0x18 | 0x200) & 0xffff);
        draw_spaced_text(hint_ot, x + 0x118, hint_y, label, 0);
    }
    draw_spaced_text(ot - 0x18, x + 0xa4, y + 0x14, k_gtmain_str_change_parts_hdr, 0);
    list_y = y + 0x38;
    sub_active = (char *)&g_gtmain_tune_submenu_state;
    active = *sub_active;
    tune_icon_menu_draw(ot, (char *)&g_gtmain_setup_selected_category - 13, x + 0x20, list_y, state, shade, (unsigned char)(active == 0));
    page = (char *)tune_setup_page(selection);
    in_page = *sub_active;
    setup_page_draw(ot, page, x + 0x40, list_y, state, shade, in_page);
    if (*sub_active) {
        tune_help_text_draw(ot, ((int **)setup_help_pages)[selection][page[1]], x, y, shade);
    } else {
        tune_help_text_draw(ot, k_gtmain_jp_hint_switch_to_setup, x, y, shade);
    }
    return 0;
}
