int pack_gray_rgb(int);
int draw_text_kerned(int, int, int, int, int);
void bmp_font_select(int);
void bmp_font_set_color(unsigned int);

struct OptionMenu {
    signed char count;
    signed char selected;
    signed char visible;
    signed char extra_y;
    void *items;
    unsigned char flags;
    signed char item_height;
    signed char item_gap;
    signed char wrap;
    signed char prev;
    signed char scroll_state[3];
};

extern char g_gtos_opt_cfg1_items[];
extern unsigned char g_boot_ot_buf;
extern int g_gtos_opt_view_vol_fov_values;
extern int g_gtos_opt_view_status_limits;
extern char g_gtos_opt_view_status_items[];
extern int g_gtos_opt_view_status_cursor;
extern unsigned char g_gtos_opt_view_status_flags;
extern char g_gtos_opt_ctrl_cfg_items[];
extern signed char g_gtos_opt_analog_1p_menu[];
#if defined(VERSION_US)
extern signed char g_gtos_opt_analog_2p_menu_us[];
extern unsigned char g_gtos_opt_page_carousel_flags_us;
#define OPT_ANALOG_2P_MENU g_gtos_opt_analog_2p_menu_us
#define OPT_FLAGS g_gtos_opt_page_carousel_flags_us
#elif defined(VERSION_EU)
typedef struct {
    int type;
    char *label;
} MusicMenuItem;
extern MusicMenuItem g_gtos_opt_bgm_items_eu[];
extern signed char g_gtos_opt_analog_2p_menu_eu[];
extern unsigned char g_gtos_opt_page_carousel_flags_eu;
#define OPT_ANALOG_2P_MENU g_gtos_opt_analog_2p_menu_eu
#define OPT_FLAGS g_gtos_opt_page_carousel_flags_eu
#else
extern int g_gtos_opt_analog_2p_menu_jp;
extern unsigned char g_gtos_opt_flags_or_replay_entries;
#define OPT_ANALOG_2P_MENU ((signed char *)&g_gtos_opt_analog_2p_menu_jp)
#define OPT_FLAGS g_gtos_opt_flags_or_replay_entries
#endif
extern char *g_gtos_opt_page_menus[];
extern signed char g_gtos_opt_page_carousel_jp[];
extern signed char g_gtos_opt_page_carousel_anim;
extern int g_gtos_option_subpage_active;
extern signed char *g_gtos_active_menu_ctx;
extern char g_gtos_options_ptr[];
extern unsigned char g_gtos_pad_cfg_profiles[];

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtos_loc_strings_buf[];
#ifdef VERSION_US
extern char *g_gtos_cup_event_names_us[];
#define EMPTY_REC_PTR ((char *)g_gtos_cup_event_names_us - 4)
#else
extern char *g_gtos_cup_event_names_eu[];
#define EMPTY_REC_PTR ((char *)g_gtos_cup_event_names_eu - 4)
#endif
int option_screen_update(void);
int option_screen_draw_west();
#ifdef VERSION_EU
int option_screen_enter(void);
#define OPT_INIT_FN option_screen_enter
#else
void options_enter_us(void);
#define OPT_INIT_FN options_enter_us
#endif
void menu_screen_noop(void);

struct OptionItem {
    int type;
    void *ptr;
};

struct OptionMenu g_gtos_opt_cfg1_menu = { 6, 0, 6, 16, g_gtos_opt_cfg1_items, 1, 12, 4, 1, 0, { 0, 0, 0 } };
char *g_gtos_opt_view_pos_labels_west[3] = { g_gtos_loc_strings_buf + 0x1f56, g_gtos_loc_strings_buf + 0x1f0f, g_gtos_loc_strings_buf + 0x1f1d };
char *g_gtos_opt_chase_view_labels_west[3] = { g_gtos_loc_strings_buf + 0x1ef4, g_gtos_loc_strings_buf + 0x1f06, g_gtos_loc_strings_buf + 0x1efc };
struct {
    char *labels[3];
    unsigned short fov_values[4];
    unsigned short limits[4];
} g_gtos_opt_view_vol_cfg_west = {
    { g_gtos_loc_strings_buf + 0x1ee4, g_gtos_loc_strings_buf + 0x1eec, g_gtos_loc_strings_buf + 0x1edd },
    { 0x00f4, 0x00d6, 0x009a, 0x0000 },
    { 0x0003, 0x0003, 0x0002, 0x0003 },
};
struct OptionItem s_opt_view_status_items[4] = {
    { 1, g_gtos_loc_strings_buf + 0x1e9a },
    { 1, g_gtos_loc_strings_buf + 0x1eab },
    { 1, g_gtos_loc_strings_buf + 0x1ebe },
    { 1, g_gtos_loc_strings_buf + 0x1ecd },
};
struct OptionMenu g_gtos_opt_view_status_menu = { 4, 0, 4, 16, s_opt_view_status_items, 1, 12, 4, 1, 0, { 0, 0, 0 } };
struct OptionItem s_opt_pad_cfg_items[11] = {
    { 8, g_gtos_loc_strings_buf + 0x0835 },
    { 8, g_gtos_loc_strings_buf + 0x1fa1 },
    { 1, g_gtos_loc_strings_buf + 0x2002 },
    { 5, g_gtos_loc_strings_buf + 0x1be9 },
    { 1, g_gtos_loc_strings_buf + 0x0e49 },
    { 1, g_gtos_loc_strings_buf + 0x201d },
    { 1, g_gtos_loc_strings_buf + 0x202c },
    { 1, g_gtos_loc_strings_buf + 0x203f },
    { 1, g_gtos_loc_strings_buf + 0x204e },
    { 1, g_gtos_loc_strings_buf + 0x200c },
    { 1, g_gtos_loc_strings_buf + 0x1f60 },
};
struct OptionMenu g_gtos_opt_ctrl_cfg_1p_menu = { 11, 0, 11, 3, s_opt_pad_cfg_items, 32, 12, 4, 1, 0, { 0, 0, 0 } };
struct OptionMenu g_gtos_opt_ctrl_cfg_2p_menu = { 11, 0, 11, 16, s_opt_pad_cfg_items, 32, 12, 4, 1, 0, { 0, 0, 0 } };
static struct OptionItem s_opt_analog_items_west[8] = {
    { 8, EMPTY_REC_PTR },
    { 8, EMPTY_REC_PTR },
    { 8, EMPTY_REC_PTR },
    { 8, EMPTY_REC_PTR },
    { 8, EMPTY_REC_PTR },
    { 8, EMPTY_REC_PTR },
    { 8, EMPTY_REC_PTR },
    { 0, 0 },
};
static struct OptionMenu s_opt_analog_1p_menu = { 8, 0, 8, 3, s_opt_analog_items_west, 0, 12, 4, 1, 0, { 0, 0, 0 } };
static struct OptionMenu s_opt_analog_2p_menu_west = { 8, 0, 8, 3, s_opt_analog_items_west, 0, 12, 4, 1, 0, { 0, 0, 0 } };
#ifdef VERSION_EU
extern const char g_eu_bgm_s_0[], g_eu_bgm_s_1[], g_eu_bgm_s_2[], g_eu_bgm_s_3[], g_eu_bgm_s_4[], g_eu_bgm_s_5[], g_eu_bgm_s_6[], g_eu_bgm_s_7[], g_eu_bgm_s_8[], g_eu_bgm_s_9[], g_eu_bgm_s_10[], g_eu_bgm_s_11[], g_eu_bgm_s_12[], g_eu_bgm_s_13[], g_eu_bgm_s_14[], g_eu_bgm_s_15[], g_eu_bgm_s_16[], g_eu_bgm_s_17[], g_eu_bgm_s_18[], g_eu_bgm_s_19[], g_eu_bgm_s_20[], g_eu_bgm_s_21[], g_eu_bgm_s_22[], g_eu_bgm_s_23[], g_eu_bgm_s_24[], g_eu_bgm_s_25[];
MusicMenuItem g_gtos_opt_bgm_items_eu[26] = {
    { 1, (char *)g_eu_bgm_s_0 },
    { 1, (char *)g_eu_bgm_s_1 },
    { 1, (char *)g_eu_bgm_s_2 },
    { 1, (char *)g_eu_bgm_s_3 },
    { 1, (char *)g_eu_bgm_s_4 },
    { 1, (char *)g_eu_bgm_s_5 },
    { 1, (char *)g_eu_bgm_s_6 },
    { 1, (char *)g_eu_bgm_s_7 },
    { 1, (char *)g_eu_bgm_s_8 },
    { 1, (char *)g_eu_bgm_s_9 },
    { 1, (char *)g_eu_bgm_s_10 },
    { 1, (char *)g_eu_bgm_s_11 },
    { 1, (char *)g_eu_bgm_s_12 },
    { 1, (char *)g_eu_bgm_s_13 },
    { 1, (char *)g_eu_bgm_s_14 },
    { 1, (char *)g_eu_bgm_s_15 },
    { 1, (char *)g_eu_bgm_s_16 },
    { 1, (char *)g_eu_bgm_s_17 },
    { 1, (char *)g_eu_bgm_s_18 },
    { 1, (char *)g_eu_bgm_s_19 },
    { 1, (char *)g_eu_bgm_s_20 },
    { 1, (char *)g_eu_bgm_s_21 },
    { 1, (char *)g_eu_bgm_s_22 },
    { 1, (char *)g_eu_bgm_s_23 },
    { 1, (char *)g_eu_bgm_s_24 },
    { 1, (char *)g_eu_bgm_s_25 },
};
struct OptionMenu g_gtos_opt_bgm_menu_eu = { 26, 0, 7, 16, g_gtos_opt_bgm_items_eu, 1, 12, 4, 1, 0, { 0, 0, 0 } };
char *g_gtos_opt_page_menus[6] = { (char *)&g_gtos_opt_cfg1_menu, (char *)&g_gtos_opt_view_status_menu, (char *)&g_gtos_opt_ctrl_cfg_1p_menu, 0, 0, 0 };
char *g_gtos_opt_page_titles[6] = {
    g_gtos_loc_strings_buf + 0x1df1, g_gtos_loc_strings_buf + 0x1e78, g_gtos_loc_strings_buf + 0x205d,
    g_gtos_loc_strings_buf + 0x206f, g_gtos_loc_strings_buf + 0x2086, g_gtos_loc_strings_buf + 0x1e4d,
};
static int s_opt_page_carousel_items_west[18] = { 3, 0, 0, 3, 0, 0, 3, 0, 0, 3, 0, 0, 3, 0, 0, 3, 0, 0 };
static struct {
    unsigned int count_and_width;
    unsigned int height_and_spacing;
    void *items;
    unsigned int flags_and_anim;
} s_opt_page_carousel_hdr = { 0x00f00006, 0x00000030, s_opt_page_carousel_items_west, 0 };
void cd_pause();
int music_track_from_id();
int xa_set_track();
#else
char *g_gtos_opt_page_menus[5] = { (char *)&g_gtos_opt_cfg1_menu, (char *)&g_gtos_opt_view_status_menu, (char *)&g_gtos_opt_ctrl_cfg_1p_menu, 0, 0 };
char *g_gtos_opt_page_titles[5] = {
    g_gtos_loc_strings_buf + 0x1df1, g_gtos_loc_strings_buf + 0x1e78, g_gtos_loc_strings_buf + 0x205d,
    g_gtos_loc_strings_buf + 0x206f, g_gtos_loc_strings_buf + 0x2086,
};
static int s_opt_page_carousel_items_west[15] = { 3, 0, 0, 3, 0, 0, 3, 0, 0, 3, 0, 0, 3, 0, 0 };
static struct {
    unsigned int count_and_width;
    unsigned int height_and_spacing;
    void *items;
    unsigned int flags_and_anim;
} s_opt_page_carousel_hdr = { 0x00f00005, 0x00000030, s_opt_page_carousel_items_west, 0 };
#endif
void *g_gtos_options_screen[7] = {
    (void *)0x200, g_gtos_loc_strings_buf + 0x1bbc, (void *)option_screen_update, (void *)option_screen_draw_west,
    (void *)OPT_INIT_FN, (void *)menu_screen_noop, (void *)0x10,
};
asm(
    "\t.globl\tg_gtos_opt_view_vol_fov_values\ng_gtos_opt_view_vol_fov_values = g_gtos_opt_view_vol_cfg_west + 12\n"
    "\t.globl\tg_gtos_opt_view_status_limits\ng_gtos_opt_view_status_limits = g_gtos_opt_view_vol_cfg_west + 20\n"
    "\t.globl\tg_gtos_opt_view_status_items\ng_gtos_opt_view_status_items = s_opt_view_status_items\n"
    "\t.globl\tg_gtos_opt_ctrl_cfg_items\ng_gtos_opt_ctrl_cfg_items = s_opt_pad_cfg_items\n"
    "\t.globl\tg_gtos_opt_analog_1p_menu\ng_gtos_opt_analog_1p_menu = s_opt_analog_1p_menu\n"
    "\t.globl\tg_gtos_opt_analog_1p_cursor_us\ng_gtos_opt_analog_1p_cursor_us = s_opt_analog_1p_menu + 1\n"
    "\t.globl\tg_gtos_opt_analog_2p_menu_us\ng_gtos_opt_analog_2p_menu_us = s_opt_analog_2p_menu_west\n"
    "\t.globl\tg_gtos_opt_analog_2p_cursor_us\ng_gtos_opt_analog_2p_cursor_us = s_opt_analog_2p_menu_west + 1\n"
    "\t.globl\tg_gtos_opt_page_menus_us\ng_gtos_opt_page_menus_us = g_gtos_opt_page_menus\n"
    "\t.globl\tg_gtos_opt_page_carousel_jp\ng_gtos_opt_page_carousel_jp = s_opt_page_carousel_hdr\n"
    "\t.globl\tg_gtos_opt_page_carousel_west\ng_gtos_opt_page_carousel_west = s_opt_page_carousel_hdr\n"
    "\t.globl\tg_gtos_opt_page_carousel_flags_us\ng_gtos_opt_page_carousel_flags_us = s_opt_page_carousel_hdr + 12\n"
    "\t.globl\tg_gtos_opt_page_carousel_anim\ng_gtos_opt_page_carousel_anim = s_opt_page_carousel_hdr + 14\n"
#ifdef VERSION_EU
    "\t.globl\tg_gtos_opt_ctrl_2p_cursor_eu\ng_gtos_opt_ctrl_2p_cursor_eu = g_gtos_opt_ctrl_cfg_2p_menu + 1\n"
    "\t.globl\tg_gtos_opt_analog_1p_cursor_eu\ng_gtos_opt_analog_1p_cursor_eu = s_opt_analog_1p_menu + 1\n"
    "\t.globl\tg_gtos_opt_analog_2p_menu_eu\ng_gtos_opt_analog_2p_menu_eu = s_opt_analog_2p_menu_west\n"
    "\t.globl\tg_gtos_opt_analog_2p_cursor_eu\ng_gtos_opt_analog_2p_cursor_eu = s_opt_analog_2p_menu_west + 1\n"
    "\t.globl\tg_gtos_opt_page_menus_eu\ng_gtos_opt_page_menus_eu = g_gtos_opt_page_menus\n"
    "\t.globl\tg_gtos_opt_page_carousel_flags_eu\ng_gtos_opt_page_carousel_flags_eu = s_opt_page_carousel_hdr + 12\n"
#endif
);
#else
extern char g_gtos_strings_jp[];
struct OptionItem {
    int type;
    void *ptr;
};

struct OptionMenu g_gtos_opt_cfg1_menu = { 6, 0, 6, 16, g_gtos_opt_cfg1_items, 1, 12, 4, 1, 0, { 0, 0, 0 } };
char *g_gtos_opt_view_pos_labels_jp[2] = { g_gtos_strings_jp + 0x1740, g_gtos_strings_jp + 0x170c };
char *g_gtos_opt_chase_view_labels_jp[3] = { g_gtos_strings_jp + 0x16f4, g_gtos_strings_jp + 0x1704, g_gtos_strings_jp + 0x16fc };
struct {
    char *labels[3];
    unsigned short fov_values[4];
    unsigned char limits[4];
} g_gtos_opt_view_vol_cfg_jp = {
    { g_gtos_strings_jp + 0x16ec, g_gtos_strings_jp + 0x16f4, g_gtos_strings_jp + 0x16e4 },
    { 0x00f4, 0x00d6, 0x009a, 0x0000 },
    { 2, 3, 2, 3 },
};
static struct OptionItem s_opt_view_status_items[4] = {
    { 1, g_gtos_strings_jp + 0x16b0 },
    { 1, g_gtos_strings_jp + 0x16c0 },
    { 1, g_gtos_strings_jp + 0x16cc },
    { 1, g_gtos_strings_jp + 0x16d8 },
};
struct OptionMenu g_gtos_opt_view_status_menu = { 4, 0, 4, 16, s_opt_view_status_items, 1, 12, 4, 1, 0, { 0, 0, 0 } };
static struct OptionItem s_opt_pad_cfg_items[11] = {
    { 8, g_gtos_strings_jp + 0x0764 },
    { 8, g_gtos_strings_jp + 0x177c },
    { 1, g_gtos_strings_jp + 0x17c0 },
    { 5, g_gtos_strings_jp + 0x142c },
    { 1, g_gtos_strings_jp + 0x0c10 },
    { 1, g_gtos_strings_jp + 0x17d4 },
    { 1, g_gtos_strings_jp + 0x17dc },
    { 1, g_gtos_strings_jp + 0x17e8 },
    { 1, g_gtos_strings_jp + 0x17f4 },
    { 1, g_gtos_strings_jp + 0x17c8 },
    { 1, g_gtos_strings_jp + 0x1748 },
};
struct OptionMenu g_gtos_opt_ctrl_cfg_1p_menu = { 11, 0, 11, 3, s_opt_pad_cfg_items, 32, 12, 4, 1, 0, { 0, 0, 0 } };
struct OptionMenu g_gtos_opt_ctrl_cfg_2p_menu = { 11, 0, 11, 16, s_opt_pad_cfg_items, 32, 12, 4, 1, 0, { 0, 0, 0 } };
static struct OptionItem s_opt_analog_items_jp[8] = {
    { 8, g_gtos_strings_jp + 0x0bc0 },
    { 8, g_gtos_strings_jp + 0x0bc0 },
    { 8, g_gtos_strings_jp + 0x0bc0 },
    { 8, g_gtos_strings_jp + 0x0bc0 },
    { 8, g_gtos_strings_jp + 0x0bc0 },
    { 8, g_gtos_strings_jp + 0x0bc0 },
    { 8, g_gtos_strings_jp + 0x0bc0 },
    { 0, 0 },
};
static struct OptionMenu s_opt_analog_1p_menu = { 8, 0, 8, 3, s_opt_analog_items_jp, 0, 12, 4, 1, 0, { 0, 0, 0 } };
static struct OptionMenu s_opt_analog_2p_menu_jp = { 8, 0, 8, 3, s_opt_analog_items_jp, 0, 12, 4, 1, 0, { 0, 0, 0 } };
char *g_gtos_opt_page_menus[5] = { (char *)&g_gtos_opt_cfg1_menu, (char *)&g_gtos_opt_view_status_menu, (char *)&g_gtos_opt_ctrl_cfg_1p_menu, 0, 0 };
char *g_gtos_opt_page_titles[5] = {
    g_gtos_strings_jp + 0x161c, g_gtos_strings_jp + 0x1694, g_gtos_strings_jp + 0x1800,
    g_gtos_strings_jp + 0x1814, g_gtos_strings_jp + 0x1828,
};
static int s_opt_page_carousel_items_jp[15] = { 3, 0, 0, 3, 0, 0, 3, 0, 0, 3, 0, 0, 3, 0, 0 };
static struct {
    unsigned int count_and_width;
    unsigned int height_and_spacing;
    void *items;
    unsigned int flags_and_anim;
} s_opt_page_carousel_hdr = { 0x00d00005, 0x00000030, s_opt_page_carousel_items_jp, 0 };
asm(
    "\t.globl\tg_gtos_opt_cfg1_cursor\ng_gtos_opt_cfg1_cursor = g_gtos_opt_cfg1_menu + 1\n"
    "\t.globl\tg_boot_ot_buf\ng_boot_ot_buf = g_gtos_opt_cfg1_menu + 8\n"
    "\t.globl\tg_gtos_opt_view_vol_fov_values\ng_gtos_opt_view_vol_fov_values = g_gtos_opt_view_vol_cfg_jp + 12\n"
    "\t.globl\tg_gtos_opt_view_status_limits\ng_gtos_opt_view_status_limits = g_gtos_opt_view_vol_cfg_jp + 20\n"
    "\t.globl\tg_gtos_opt_view_status_items\ng_gtos_opt_view_status_items = s_opt_view_status_items\n"
    "\t.globl\tg_gtos_opt_view_status_cursor\ng_gtos_opt_view_status_cursor = g_gtos_opt_view_status_menu + 1\n"
    "\t.globl\tg_gtos_opt_view_status_flags\ng_gtos_opt_view_status_flags = g_gtos_opt_view_status_menu + 8\n"
    "\t.globl\tg_gtos_opt_ctrl_cfg_items\ng_gtos_opt_ctrl_cfg_items = s_opt_pad_cfg_items\n"
    "\t.globl\tg_gtos_opt_ctrl_cfg_2p_cursor_jp\ng_gtos_opt_ctrl_cfg_2p_cursor_jp = g_gtos_opt_ctrl_cfg_2p_menu + 1\n"
    "\t.globl\tg_gtos_opt_analog_1p_menu\ng_gtos_opt_analog_1p_menu = s_opt_analog_1p_menu\n"
    "\t.globl\tg_gtos_opt_analog_1p_cursor_jp\ng_gtos_opt_analog_1p_cursor_jp = s_opt_analog_1p_menu + 1\n"
    "\t.globl\tg_gtos_opt_analog_2p_menu_jp\ng_gtos_opt_analog_2p_menu_jp = s_opt_analog_2p_menu_jp\n"
    "\t.globl\tg_gtos_opt_analog_2p_cursor_jp\ng_gtos_opt_analog_2p_cursor_jp = s_opt_analog_2p_menu_jp + 1\n"
    "\t.globl\tg_gtos_opt_page_carousel_jp\ng_gtos_opt_page_carousel_jp = s_opt_page_carousel_hdr\n"
    "\t.globl\tg_gtos_opt_flags_or_replay_entries\ng_gtos_opt_flags_or_replay_entries = s_opt_page_carousel_hdr + 12\n"
    "\t.globl\tg_gtos_opt_page_carousel_anim\ng_gtos_opt_page_carousel_anim = s_opt_page_carousel_hdr + 14\n"
);
#endif

void menu_play_sfx(int);
void kanji_cache_enable();
void shell_xa_poll();
int option_clamp_value();
void option_edit_general();
int option_view_volume_index();
void scroll_menu_reset_gtos();
int scroll_menu_sync_previous_gtos();
int scroll_menu_poll();
int menu_list_update();
void pad_config_apply_input();
void pad_detect_kind();
int negcon_calib_enter();
int negcon_calib_move_cursor();
int negcon_calib_update();

static void option_edit_view_status(int pad_input)
{
    unsigned short pad_held;
    unsigned short pad_repeat;
    int cursor_row;
    int pad_mask;
    int step_delta;
#if defined(VERSION_US) || defined(VERSION_EU)
    unsigned short max_value;
#else
    unsigned char max_value;
#endif
    int opt_ptr_view_position;
    int opt_ptr_chase_view;
    int opt_ptr_course_map;
    int opt_ptr_view_volume;
    int current_fov;
    int next_fov;

    pad_held = *(unsigned short *)(pad_input + 4);
    pad_repeat = *(unsigned short *)(pad_input + 8);
    cursor_row = *(char *)&g_gtos_opt_view_status_cursor;
    pad_mask = pad_held | pad_repeat;
    step_delta = 0;
    if ((pad_mask & 0x80) != 0) {
        menu_play_sfx(0);
        step_delta = -1;
    }
    if ((pad_mask & 0x20) != 0) {
        menu_play_sfx(0);
        ++step_delta;
    }
#if defined(VERSION_US) || defined(VERSION_EU)
    max_value = ((unsigned short *)&g_gtos_opt_view_status_limits)[cursor_row];
#else
    max_value = *(unsigned char *)((int)&g_gtos_opt_view_status_limits + cursor_row);
#endif
    switch (cursor_row) {
    case 0:
        opt_ptr_view_position = (int)(char *)&g_gtos_options_ptr;
        *(char *)(*(int *)opt_ptr_view_position + 5) = (char)option_clamp_value(*(unsigned char *)(*(int *)opt_ptr_view_position + 5) + step_delta, 0, max_value);
        break;
    case 1:
        opt_ptr_chase_view = (int)(char *)&g_gtos_options_ptr;
        *(char *)(*(int *)opt_ptr_chase_view + 6) = (char)option_clamp_value(*(unsigned char *)(*(int *)opt_ptr_chase_view + 6) + step_delta, 0, max_value);
        break;
    case 2:
        opt_ptr_course_map = (int)(char *)&g_gtos_options_ptr;
        *(char *)(*(int *)opt_ptr_course_map + 4) = (char)option_clamp_value(*(unsigned char *)(*(int *)opt_ptr_course_map + 4) + step_delta, 0, max_value);
        break;
    case 3:
        opt_ptr_view_volume = (int)(char *)&g_gtos_options_ptr;
        current_fov = *(short *)*(int *)opt_ptr_view_volume;
        next_fov = ((short *)&g_gtos_opt_view_vol_fov_values)[option_clamp_value(option_view_volume_index(current_fov) + step_delta, 0, max_value)];
        *(short *)*(int *)opt_ptr_view_volume = next_fov;
        break;
    }
}

int option_screen_update(void)
{
    signed char *s = g_gtos_active_menu_ctx;
    int ret;
    unsigned short btn;

    shell_xa_poll();
    pad_detect_kind(*(int *)(s + 0x98), 0);
    pad_detect_kind(*(int *)(s + 0x9c), 1);
    ret = 0;
    if (*s != 0) {
        kanji_cache_enable();
        if (*(signed char *)&g_gtos_option_subpage_active == 0) {
            int res;

#ifdef VERSION_EU
            {
                struct OptionMenu *m = &g_gtos_opt_bgm_menu_eu;
                m->selected = -1;
                scroll_menu_sync_previous_gtos(m);
            }
#endif
            g_boot_ot_buf |= 0x20;
            g_gtos_opt_view_status_flags |= 0x20;
            res = menu_list_update(g_gtos_opt_page_carousel_jp, s + 2);
            if ((g_gtos_opt_page_carousel_anim == 0) & (res == -1)) {
                btn = *(unsigned short *)(s + 0x50);
                if ((btn & 0x6000) != 0) {
                    int idx = g_gtos_opt_page_carousel_jp[1];
                    if (idx < 5) {
                        if (idx >= 2) {
                            res = 0;
                        }
                    }
                }
            }
            switch (res) {
            case -2:
                menu_play_sfx(2);
                ret = 1;
                break;
            case -3:
            case -1:
                break;
            default:
                switch (g_gtos_opt_page_carousel_jp[1]) {
                case 3:
                    if (negcon_calib_enter(0, g_gtos_pad_cfg_profiles) != 0) {
                        OPT_FLAGS |= 0x20;
                        menu_play_sfx(5);
                        scroll_menu_reset_gtos(g_gtos_opt_analog_1p_menu);
                        g_gtos_opt_analog_1p_menu[1] = 7;
                        scroll_menu_sync_previous_gtos(g_gtos_opt_analog_1p_menu);
                        *(signed char *)&g_gtos_option_subpage_active = 1;
                    } else {
                        menu_play_sfx(6);
                    }
                    break;
                case 4:
                    if (negcon_calib_enter(1, g_gtos_pad_cfg_profiles + 41) != 0) {
                        OPT_FLAGS |= 0x20;
                        menu_play_sfx(5);
                        scroll_menu_reset_gtos(OPT_ANALOG_2P_MENU);
                        OPT_ANALOG_2P_MENU[1] = 7;
                        scroll_menu_sync_previous_gtos(OPT_ANALOG_2P_MENU);
                        *(signed char *)&g_gtos_option_subpage_active = 1;
                    } else {
                        menu_play_sfx(6);
                    }
                    break;
                default:
                    scroll_menu_reset_gtos(&g_gtos_opt_cfg1_menu);
                    scroll_menu_reset_gtos(&g_gtos_opt_view_status_menu);
                    scroll_menu_reset_gtos(&g_gtos_opt_ctrl_cfg_1p_menu);
                    scroll_menu_reset_gtos(&g_gtos_opt_ctrl_cfg_2p_menu);
#ifdef VERSION_EU
                    scroll_menu_reset_gtos(&g_gtos_opt_bgm_menu_eu);
#endif
                    OPT_FLAGS |= 0x20;
                    menu_play_sfx(5);
                    *(signed char *)&g_gtos_option_subpage_active = 1;
                    break;
                }
                break;
            }
        } else {
            int idx;
            int r;

            g_boot_ot_buf &= 0x1f;
            g_gtos_opt_view_status_flags &= 0x1f;
            idx = g_gtos_opt_page_carousel_jp[1];
            switch (idx) {
#ifdef VERSION_EU
            case 5:
                r = scroll_menu_poll(&g_gtos_opt_bgm_menu_eu, s + 2);
                if (r == -2) {
                    g_gtos_opt_bgm_menu_eu.selected = -1;
                    menu_play_sfx(3);
                    *(signed char *)&g_gtos_option_subpage_active = 0;
                    OPT_FLAGS &= 0x1f;
                    cd_pause(0);
                    xa_set_track(music_track_from_id(7), 1);
                } else if (r != -1) {
                    cd_pause(0);
                    xa_set_track(music_track_from_id(r), 1);
                }
                break;
#endif
            case 2:
                {
                    signed char *p = s + 2;
                    btn = *(unsigned short *)(p + 2);
                    if ((btn & 8) == 0) {
                        scroll_menu_poll(&g_gtos_opt_ctrl_cfg_1p_menu, p);
                    }
                }
                if (g_gtos_opt_ctrl_cfg_1p_menu.selected == 0) {
                    btn = *(unsigned short *)(s + 6);
                    if ((btn & 0x6000) != 0) {
                        menu_play_sfx(5);
                        *(signed char *)&g_gtos_option_subpage_active = 0;
                        OPT_FLAGS &= 0x1f;
                        break;
                    }
                    if ((btn & 0x9000) != 0) {
                        menu_play_sfx(3);
                        *(signed char *)&g_gtos_option_subpage_active = 0;
                        OPT_FLAGS &= 0x1f;
                        break;
                    }
                }
                {
                    signed char *p = s + 0x4c;
                    btn = *(unsigned short *)(p + 2);
                    if ((btn & 8) == 0) {
                        scroll_menu_poll(&g_gtos_opt_ctrl_cfg_2p_menu, p);
                    }
                }
                if (g_gtos_opt_ctrl_cfg_2p_menu.selected == 0) {
                    btn = *(unsigned short *)(s + 0x50);
                    if ((btn & 0x6000) != 0) {
                        menu_play_sfx(5);
                        *(signed char *)&g_gtos_option_subpage_active = 0;
                        OPT_FLAGS &= 0x1f;
                        break;
                    }
                    if ((btn & 0x9000) != 0) {
                        menu_play_sfx(3);
                        *(signed char *)&g_gtos_option_subpage_active = 0;
                        OPT_FLAGS &= 0x1f;
                        break;
                    }
                }
                pad_config_apply_input(g_gtos_opt_ctrl_cfg_1p_menu.selected, s + 2, 0, g_gtos_pad_cfg_profiles);
                pad_config_apply_input(g_gtos_opt_ctrl_cfg_2p_menu.selected, s + 0x4c, 1, g_gtos_pad_cfg_profiles + 41);
                break;
            case 0:
            case 1:
                r = scroll_menu_poll(g_gtos_opt_page_menus[idx], s + 2);
                switch (r) {
                case -2:
                    menu_play_sfx(3);
                    *(signed char *)&g_gtos_option_subpage_active = 0;
                    OPT_FLAGS &= 0x1f;
                    break;
                case -1:
                    if (idx == 0) {
                        option_edit_general(s + 2);
                    } else {
                        option_edit_view_status((int)(s + 2));
                    }
                    break;
                default:
                    menu_play_sfx(5);
                    *(signed char *)&g_gtos_option_subpage_active = 0;
                    OPT_FLAGS &= 0x1f;
                    break;
                }
                break;
            case 3:
                g_gtos_opt_analog_1p_menu[1] = negcon_calib_move_cursor(g_gtos_opt_analog_1p_menu[1], s + 2, 0, g_gtos_pad_cfg_profiles);
                g_gtos_opt_analog_1p_menu[1] = negcon_calib_move_cursor(g_gtos_opt_analog_1p_menu[1], s + 0x4c, 0, g_gtos_pad_cfg_profiles);
                scroll_menu_sync_previous_gtos(g_gtos_opt_analog_1p_menu);
                if (negcon_calib_update(g_gtos_opt_analog_1p_menu[1], s + 2, s + 0x4c, 0, g_gtos_pad_cfg_profiles) < 0) {
                    *(signed char *)&g_gtos_option_subpage_active = 0;
                    OPT_FLAGS &= 0x1f;
                }
                break;
            case 4:
                OPT_ANALOG_2P_MENU[1] = negcon_calib_move_cursor(OPT_ANALOG_2P_MENU[1], s + 2, 1, g_gtos_pad_cfg_profiles + 41);
                OPT_ANALOG_2P_MENU[1] = negcon_calib_move_cursor(OPT_ANALOG_2P_MENU[1], s + 0x4c, 1, g_gtos_pad_cfg_profiles + 41);
                scroll_menu_sync_previous_gtos(OPT_ANALOG_2P_MENU);
                if (negcon_calib_update(OPT_ANALOG_2P_MENU[1], s + 0x4c, s + 2, 1, g_gtos_pad_cfg_profiles + 41) < 0) {
                    *(signed char *)&g_gtos_option_subpage_active = 0;
                    OPT_FLAGS &= 0x1f;
                }
                break;
            }
        }
    }
    return ret;
}

int option_draw_choice_row(int screen, int x, int y, int *labels, int option, int count, int brightness)
{
#if !defined(VERSION_US) && !defined(VERSION_EU)
    int i;
#endif

    bmp_font_select(2);
#if defined(VERSION_US) || defined(VERSION_EU)
    bmp_font_set_color(pack_gray_rgb(brightness >> 1));
    return draw_text_kerned(screen, x + 40, y, labels[option], 0);
#else
    for (i = 0; i < count; i++) {
        int level;
        if (option == i)
            level = brightness;
        else
            level = brightness >> 1;
        bmp_font_set_color(pack_gray_rgb(level >> 1));
        draw_text_kerned(screen, x, y, labels[i], 0);
        x += 52;
    }
#endif
}

#if defined(VERSION_US) || defined(VERSION_EU)
asm(
    "\t.globl\tg_gtos_opt_cfg1_cursor\ng_gtos_opt_cfg1_cursor = g_gtos_opt_cfg1_menu + 1\n"
    "\t.globl\tg_boot_ot_buf\ng_boot_ot_buf = g_gtos_opt_cfg1_menu + 8\n"
    "\t.globl\tg_gtos_opt_view_status_cursor\ng_gtos_opt_view_status_cursor = g_gtos_opt_view_status_menu + 1\n"
    "\t.globl\tg_gtos_opt_view_status_flags\ng_gtos_opt_view_status_flags = g_gtos_opt_view_status_menu + 8\n"
    "\t.globl\tg_gtos_opt_ctrl_2p_cursor_us\ng_gtos_opt_ctrl_2p_cursor_us = g_gtos_opt_ctrl_cfg_2p_menu + 1\n"
);
#endif
