extern char blink_on;
extern char k_gtmain_jp_hint_switch_to_parts[];
extern char k_gtmain_btn_label_l[];
extern int k_gtos_front_icon0_tpage;
extern int k_gtos_front_icon8_uv;
extern int k_gtos_front_icon9_wh;
struct TuneCursorHeader;
extern struct TuneCursorHeader g_gtmain_change_parts_group_cursor;
extern char **k_gtmain_tune_group_help_tables[];
extern int g_gtmain_tune_submenu_state;
extern short g_gtmain_player_car_ids;
extern int g_gtmain_menu_runner_ptr;
int menu_palette_color_gtmain();
int menu_gray_color();
int draw_spaced_text();
void tune_help_text_draw();
int tune_group_menu();
void tune_icon_menu_draw();
void setup_page_draw();
int car_name_by_index();
int font_set_face();
void font_set_mode();
int font_set_tint();
int add_tpage_prim();
void add_sprite_prim();

extern char g_gtmain_btn_label_l1[];
extern char k_gtmain_str_setup_hdr[];

static int tune_part_summary_draw_jp(int ot, int x, int y, int fb_y, int shade)
{
    int input;
    int half;
    int title_color;
    int label_id;
    int label;
    int gray;
    int selection;
    char *entry;
    int hint_color;
    int list_color;
    int pad;
    int prompt;
    int blink;
    int hint_ot;
    int hint_y;
    int list_y;
    int state;
    int picking;
    int group;
    int in_page;

    input = g_gtmain_menu_runner_ptr;
    font_set_face(1);
    font_set_mode(0);
    half = shade >> 1;
    title_color = menu_palette_color_gtmain(7, half);
    font_set_tint(title_color);
    label_id = *(short *)&g_gtmain_player_car_ids;
    label = car_name_by_index(label_id);
    draw_spaced_text(ot, x + 0x18, y + 0x28, label, 0);
    gray = half & 0xff;
    entry = (char *)&g_gtmain_change_parts_group_cursor + 13;
    selection = *entry;
    hint_color = gray | gray << 8 | gray << 0x10 | 0x1000000;
    list_color = menu_gray_color(half);
    font_set_tint(list_color);
    font_set_face(2);
    font_set_mode(2);
    pad = *(int *)(input + 0x98);
    prompt = (int)g_gtmain_btn_label_l1;
    if ((*(unsigned char *)(pad + 1) & 0xf0) == 0x20) {
        prompt = (int)k_gtmain_btn_label_l;
    }
    blink = blink_on;
    if (blink != 0) {
        hint_ot = ot - 0x18;
        add_sprite_prim(hint_ot, x + 0xde & 0xffff | (hint_y = y + 0x14) << 0x10, k_gtos_front_icon8_uv, k_gtos_front_icon9_wh, hint_color);
        add_tpage_prim(hint_ot, ((*(unsigned char *)&k_gtos_front_icon0_tpage | 0x20) << 0x18 >> 0x18 | 0x200) & 0xffff);
        draw_spaced_text(hint_ot, x + 0xe6, hint_y, prompt, 0);
    }
    draw_spaced_text(ot - 0x18, x + 0xfe, y + 0x14, (int)k_gtmain_str_setup_hdr, 0);
    list_y = y + 0x38;
    state = (int)(char *)&g_gtmain_tune_submenu_state;
    picking = *(char *)state;
    tune_icon_menu_draw(ot, (int)(entry - 13), x + 0x20, list_y, fb_y, shade, (unsigned char)(picking == 0));
    group = tune_group_menu(selection);
    in_page = *(char *)state;
    setup_page_draw(ot, group, x + 0x40, list_y, fb_y, shade, in_page);
    if (*(char *)state != 0) {
        tune_help_text_draw(ot, ((int **)k_gtmain_tune_group_help_tables)[selection][*(char *)(group + 1)], x, y, shade);
    } else {
        tune_help_text_draw(ot, (int)k_gtmain_jp_hint_switch_to_parts, x, y, shade);
    }
    return 0;
}
