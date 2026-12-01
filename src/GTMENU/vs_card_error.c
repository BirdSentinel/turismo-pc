typedef struct {
    short left, top, right, bottom;
} __attribute__((aligned(4))) MenuBounds;

#if !defined(VERSION_US) && !defined(VERSION_EU)
const char k_gtmenu_vs_mc_slot2_jp[20] = "\xa5\xe1\xa5\xe2\xa5\xea\xa1\xbc\xa5\xab\xa1\xbc\xa5\xc9\xa3\xb2";
const char k_gtmenu_vs_mc_slot1_jp[20] = "\xa5\xe1\xa5\xe2\xa5\xea\xa1\xbc\xa5\xab\xa1\xbc\xa5\xc9\xa3\xb1";
const char k_gtmenu_vs_loading_data_jp[32] = "\xa5\xb2\xa1\xbc\xa5\xe0\xa5\xc7\xa1\xbc\xa5\xbf\xa4\xf2\xc6\xc9\xa4\xdf\xb9\xfe\xa4\xf3\xa4\xc7\xa4\xa4\xa4\xde\xa4\xb9";
const char k_gtmenu_vs_checking_mc_jp[32] = "\xa5\xe1\xa5\xe2\xa5\xea\xa1\xbc\xa5\xab\xa1\xbc\xa5\xc9\xa4\xf2\xc4\xb4\xba\xba\xa4\xb7\xa4\xc6\xa4\xa4\xa4\xde\xa4\xb9";
const char k_gtmenu_vs_to_course_select_jp[16] = "\xa5\xb3\xa1\xbc\xa5\xb9\xc1\xaa\xc2\xf2\xa4\xd8";
const char k_gtmenu_vs_please_wait_jp[24] = "\xa4\xb7\xa4\xd0\xa4\xe9\xa4\xaf\xa4\xaa\xc2\xd4\xa4\xc1\xb2\xbc\xa4\xb5\xa4\xa4";
const char k_gtmenu_vs_selection_done_jp[12] = "\xc1\xaa\xc2\xf2\xbd\xaa\xce\xbb";
const char k_gtmenu_vs_select_gear_jp[12] = "\xa5\xae\xa5\xa2\xc1\xaa\xc2\xf2";
const char k_gtmenu_vs_abnormal_exit_jp[12] = "\xb0\xdb\xbe\xef\xbd\xaa\xce\xbb";
const char k_gtmenu_vs_normal_exit_jp[12] = "\xc0\xb5\xbe\xef\xbd\xaa\xce\xbb";
const char k_gtmenu_vs_err_empty_garage_jp[28] = "\xa5\xac\xa5\xec\xa1\xbc\xa5\xb8\xa4\xcb\xbc\xd6\xa4\xac\xa4\xa2\xa4\xea\xa4\xde\xa4\xbb\xa4\xf3";
const char k_gtmenu_vs_err_no_data_jp[28] = "\xa5\xb2\xa1\xbc\xa5\xe0\xa5\xc7\xa1\xbc\xa5\xbf\xa4\xac\xa4\xa2\xa4\xea\xa4\xde\xa4\xbb\xa4\xf3";
const char k_gtmenu_vs_err_corrupt_data_jp[28] = "\xa5\xb2\xa1\xbc\xa5\xe0\xa5\xc7\xa1\xbc\xa5\xbf\xa4\xac\xb2\xf5\xa4\xec\xa4\xc6\xa4\xa4\xa4\xde\xa4\xb9";
const char k_gtmenu_vs_err_load_failed_jp[40] = "\xa5\xb2\xa1\xbc\xa5\xe0\xa5\xc7\xa1\xbc\xa5\xbf\xa4\xce\xc6\xc9\xa4\xdf\xb9\xfe\xa4\xdf\xa4\xcb\xbc\xba\xc7\xd4\xa4\xb7\xa4\xde\xa4\xb7\xa4\xbf";
const char k_gtmenu_vs_err_unformatted_mc_jp[44] = "\xa5\xe1\xa5\xe2\xa5\xea\xa1\xbc\xa5\xab\xa1\xbc\xa5\xc9\xa4\xac\xa5\xd5\xa5\xa9\xa1\xbc\xa5\xde\xa5\xc3\xa5\xc8\xa4\xb5\xa4\xec\xa4\xc6\xa4\xde\xa4\xbb\xa4\xf3";
const char k_gtmenu_vs_err_mc_comm_failed_jp[40] = "\xa5\xe1\xa5\xe2\xa5\xea\xa1\xbc\xa5\xab\xa1\xbc\xa5\xc9\xa4\xc8\xa4\xce\xc4\xcc\xbf\xae\xa4\xcb\xbc\xba\xc7\xd4\xa4\xb7\xa4\xde\xa4\xb7\xa4\xbf";
const char k_gtmenu_vs_err_no_mc_jp[28] = "\xa5\xe1\xa5\xe2\xa5\xea\xa1\xbc\xa5\xab\xa1\xbc\xa5\xc9\xa4\xac\xa4\xa2\xa4\xea\xa4\xde\xa4\xbb\xa4\xf3";
const char k_gtmenu_vs_swap_mc_prompt_jp[28] = {
    165, 225, 165, 226, 165, 234, 161, 188, 165, 171, 161, 188, 165, 201, 164, 242, 184, 242, 180,
    185, 164, 183, 164, 198, 161, 162, 0, 0,
};
const char k_gtmenu_vs_retry_load_prompt_jp[28] = {
    0xa4, 0xe2, 0xa4, 0xa6, 0xb0, 0xec, 0xc5, 0xd9, 0xc6, 0xc9, 0xa4, 0xdf, 0xb9, 0xfe, 0xa4, 0xdf,
    0xa4, 0xde, 0xa4, 0xb9, 0xa4, 0xab, 0xa1, 0xa9, 0x00, 0x00, 0x00, 0x00,
};
const char g_yes_str[4] = "YES";
const char g_exit_str[8] = "EXIT";
int g_gtmenu_vs_panel_bounds_jp[4] = { 0x005d0076, 0x00ed024d, 0x01160076, 0x01a6024d };
char *g_gtmenu_vs_mc_headings_jp[2] = { (char *)k_gtmenu_vs_mc_slot1_jp, (char *)k_gtmenu_vs_mc_slot2_jp };
char *g_gtmenu_vs_state_labels_jp[9] = {
    (char *)k_gtmenu_vs_normal_exit_jp, (char *)k_gtmenu_vs_abnormal_exit_jp, (char *)k_gtmenu_vs_select_gear_jp, (char *)k_gtmenu_vs_selection_done_jp,
    (char *)k_gtmenu_vs_please_wait_jp, (char *)k_gtmenu_vs_to_course_select_jp, (char *)k_gtmenu_vs_please_wait_jp, (char *)k_gtmenu_vs_checking_mc_jp,
    (char *)k_gtmenu_vs_loading_data_jp,
};
char *g_gtmenu_vs_mc_error_labels_jp[8] = {
    (char *)k_gtmenu_vs_please_wait_jp, (char *)k_gtmenu_vs_err_no_mc_jp, (char *)k_gtmenu_vs_err_mc_comm_failed_jp, (char *)k_gtmenu_vs_err_unformatted_mc_jp,
    (char *)k_gtmenu_vs_err_load_failed_jp, (char *)k_gtmenu_vs_err_corrupt_data_jp, (char *)k_gtmenu_vs_err_no_data_jp, (char *)k_gtmenu_vs_err_empty_garage_jp,
};
int g_gtmenu_vs_start_exit_boxes_jp[4] = { 0x004d0101, 0x005d0161, 0x004d0161, 0x005d01c1 };
asm("\t.globl\tg_gtmenu_vs_exit_box_jp\ng_gtmenu_vs_exit_box_jp = g_gtmenu_vs_start_exit_boxes_jp + 8\n");
int draw_text_centered();
int draw_choice_pair();

int vs_draw_card_error(short *menu, int row, int draw, MenuBounds *bounds)
{
    int heading = 0x70;
    int color = 0x7070;
    int choice = menu[row + 16];
    int y;
    int center;
    MenuBounds yes, exit;

    if (choice == 0) {
        heading = 0x707000;
        color = 0x707070;
    }
    y = bounds->top;
    draw_text_centered(draw, bounds, y + 16, heading, g_gtmenu_vs_mc_headings_jp[row]);
    draw_text_centered(draw, bounds, y + 40, color, g_gtmenu_vs_mc_error_labels_jp[choice]);
    draw_text_centered(draw, bounds, y + 64, color, k_gtmenu_vs_swap_mc_prompt_jp);
    draw_text_centered(draw, bounds, y + 80, color, k_gtmenu_vs_retry_load_prompt_jp);
    center = (bounds->left + bounds->right) >> 1;
    yes.left = center - 96;
    yes.top = y + 108;
    yes.right = center;
    yes.bottom = y + 132;
    exit = yes;
    exit.right = center + 96;
    exit.left = center;
    return draw_choice_pair(menu, menu[row + 1], draw, &yes, &exit, g_yes_str, g_exit_str, menu[0x56b4 / 2]);
}
#else
extern char g_gtmenu_loc_mc_slot1_label[];
extern char g_gtmenu_loc_mc_slot2_label[];
extern char g_gtmenu_loc_mc_status_ok[];
extern char g_gtmenu_loc_mc_status_err[];
extern char g_gtmenu_loc_mc_select_gear[];
extern char g_gtmenu_loc_mc_select_done[];
extern char g_gtmenu_loc_mc_please_wait[];
extern char g_gtmenu_loc_mc_to_course_sel[];
extern char g_gtmenu_loc_mc_checking[];
extern char g_gtmenu_loc_mc_not_inserted[];
extern char g_gtmenu_loc_mc_comm_failed[];
extern char g_gtmenu_loc_mc_unformatted[];
extern char g_gtmenu_loc_mc_loading_data[];
extern char g_gtmenu_loc_mc_no_game_data[];
extern char g_gtmenu_loc_mc_load_failed[];
extern char g_gtmenu_loc_mc_data_corrupt[];
extern char g_gtmenu_loc_mc_swap_retry_prompt[];
extern char g_gtmenu_loc_mc_no_garage_cars[];
#ifdef VERSION_EU
int k_gtmenu_vs_player_boxes[4] = { 0x006d0076, 0x00fd024d, 0x01260076, 0x01b6024d };
#else
int k_gtmenu_vs_player_boxes[4] = { 0x005d0076, 0x00ed024d, 0x01160076, 0x01a6024d };
#endif
char *k_gtmenu_vs_mc_headings[2] = { g_gtmenu_loc_mc_slot1_label, g_gtmenu_loc_mc_slot2_label };
char *k_gtmenu_vs_status_labels[9] = {
    g_gtmenu_loc_mc_status_ok, g_gtmenu_loc_mc_status_err, g_gtmenu_loc_mc_select_gear, g_gtmenu_loc_mc_select_done,
    g_gtmenu_loc_mc_please_wait, g_gtmenu_loc_mc_to_course_sel, g_gtmenu_loc_mc_please_wait, g_gtmenu_loc_mc_checking,
    g_gtmenu_loc_mc_loading_data,
};
char *k_gtmenu_vs_mc_error_labels[8] = {
    g_gtmenu_loc_mc_please_wait, g_gtmenu_loc_mc_not_inserted, g_gtmenu_loc_mc_comm_failed, g_gtmenu_loc_mc_unformatted,
    g_gtmenu_loc_mc_load_failed, g_gtmenu_loc_mc_data_corrupt, g_gtmenu_loc_mc_no_game_data, g_gtmenu_loc_mc_no_garage_cars,
};
#ifdef VERSION_EU
int k_gtmenu_vs_start_btn_box[4] = { 0x005d0101, 0x006d0161, 0x005d0161, 0x006d01c1 };
#else
int k_gtmenu_vs_start_btn_box[4] = { 0x004d0101, 0x005d0161, 0x004d0161, 0x005d01c1 };
#endif
asm("\t.globl\tk_gtmenu_vs_cancel_btn_box\nk_gtmenu_vs_cancel_btn_box = k_gtmenu_vs_start_btn_box + 8\n");
void draw_text_centered();

int vs_draw_card_error_west(short *menu, int row, int draw, MenuBounds *bounds)
{
    int heading = 0x70;
    int color = 0x7070;
    int choice = menu[row + 16];
    int y;
    int center;
    MenuBounds yes, exit;
    char *text;

    if (choice == 0) {
        heading = 0x707000;
        color = 0x707070;
    }
    y = bounds->top;
    draw_text_centered(draw, bounds, y + 16, heading, k_gtmenu_vs_mc_headings[row]);
    draw_text_centered(draw, bounds, y + 40, color, k_gtmenu_vs_mc_error_labels[choice]);
    text = g_gtmenu_loc_mc_swap_retry_prompt;
    draw_text_centered(draw, bounds, y + 64, color, text);
    center = (bounds->left + bounds->right) >> 1;
    yes.left = center - 96;
    yes.top = y + 108;
    yes.right = center;
    yes.bottom = y + 132;
    exit = yes;
    exit.right = center + 96;
    exit.left = center;
    return draw_choice_pair(menu, menu[row + 1], draw, &yes, &exit, text + 79, text + 83, menu[0x56b4 / 2]);
}
#endif
