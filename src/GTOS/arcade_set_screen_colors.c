#include <sys/types.h>
#include <stdio.h>
#include "texture_sprite.h"
#include "menu_list.h"

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtos_loc_strings_buf[];
extern TextureSprite g_gtos_arcade_maker_logo_sprites[];
extern TextureSprite g_gtos_arcade_mode_banner_sprs[];
int arcade_top_update(void);
int arcade_top_draw();
int arcade_top_enter(void);
int arcade_top_return(void);
int arcade_level_update(void);
int arcade_level_draw();
int arcade_level_enter(void);
int arcade_level_return(void);
int maker_select_update(void);
#ifdef VERSION_US
void maker_select_draw(void);
#define FN_ARC_MFR_DRAW maker_select_draw
#else
void maker_select_draw(void);
#define FN_ARC_MFR_DRAW maker_select_draw
#endif
int battle_2p_enter(void);
void maker_select_enter(void);
void menu_screen_noop(void);
void machine_select_update(void);
void machine_select_draw(void);
int machine_select_enter(void);
void machine_select_return(void);
void course_select_update(void);
void course_select_draw(void);
int course_select_enter(void);
void battle_2p_update(void);
void battle_2p_select_draw(void);
int battle_2p_return(void);

struct ArcadeSimpleMenuItem {
    unsigned int flags;
    void *ptr;
};
struct ArcadeDualMenuItem {
    unsigned int flags;
    void *a;
    void *b;
};
struct MenuHdr {
    unsigned int a;
    void *b;
    unsigned int c;
    unsigned int d;
};
struct ListHdr {
    unsigned int a;
    unsigned int b;
    void *c;
    unsigned int d;
};

static struct ArcadeSimpleMenuItem s_quick_arcade_menu_items[6] = {
    { 0, g_gtos_loc_strings_buf + 0x0667 },
    { 0, g_gtos_loc_strings_buf + 0x0678 },
    { 0, g_gtos_loc_strings_buf + 0x0689 },
    { 0, g_gtos_loc_strings_buf + 0x1bc5 },
    { 0, g_gtos_loc_strings_buf + 0x115c },
    { 0, g_gtos_loc_strings_buf + 0x1149 },
};
static struct MenuHdr s_quick_arcade_menu_hdr = { 0x04060006, s_quick_arcade_menu_items, 0x01041600, 0 };
static struct ArcadeSimpleMenuItem s_maker_scroll_menu_items[10] = {
    { 2, &g_gtos_arcade_maker_logo_sprites[0] },
    { 2, &g_gtos_arcade_maker_logo_sprites[1] },
    { 2, &g_gtos_arcade_maker_logo_sprites[2] },
    { 2, &g_gtos_arcade_maker_logo_sprites[3] },
    { 2, &g_gtos_arcade_maker_logo_sprites[4] },
    { 2, &g_gtos_arcade_maker_logo_sprites[5] },
    { 2, &g_gtos_arcade_maker_logo_sprites[6] },
    { 2, &g_gtos_arcade_maker_logo_sprites[7] },
    { 2, &g_gtos_arcade_maker_logo_sprites[10] },
    { 2, &g_gtos_arcade_maker_logo_sprites[9] },
};
static struct MenuHdr s_maker_scroll_menu_hdr = { 0x7f06000a, s_maker_scroll_menu_items, 0x00021600, 0 };
static struct ArcadeSimpleMenuItem s_arcade_difficulty_menu_items[3] = {
    { 2, &g_gtos_arcade_mode_banner_sprs[0] },
    { 2, &g_gtos_arcade_mode_banner_sprs[1] },
    { 2, &g_gtos_arcade_mode_banner_sprs[2] },
};
static struct MenuHdr s_arcade_difficulty_menu_hdr = { 0x08030003, s_arcade_difficulty_menu_items, 0x00081900, 0 };
unsigned char g_gtos_course_movie_ids_normal_west[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };
char *g_gtos_course_title_ptrs_normal[8] = {
    g_gtos_loc_strings_buf + 0x19c0, g_gtos_loc_strings_buf + 0x19c9, g_gtos_loc_strings_buf + 0x19d2, g_gtos_loc_strings_buf + 0x19db,
    g_gtos_loc_strings_buf + 0x19e4, g_gtos_loc_strings_buf + 0x19ed, g_gtos_loc_strings_buf + 0x19f6, g_gtos_loc_strings_buf + 0x19ff,
};
static struct ArcadeDualMenuItem s_course_list_normal_items[8] = {
    { 2, &g_gtos_arcade_maker_logo_sprites[13], g_gtos_loc_strings_buf + 0x1d0f },
    { 2, &g_gtos_arcade_maker_logo_sprites[14], g_gtos_loc_strings_buf + 0x1d2b },
    { 2, &g_gtos_arcade_maker_logo_sprites[15], g_gtos_loc_strings_buf + 0x1c6e },
    { 2, &g_gtos_arcade_maker_logo_sprites[16], g_gtos_loc_strings_buf + 0x1cd7 },
    { 2, &g_gtos_arcade_maker_logo_sprites[17], g_gtos_loc_strings_buf + 0x1c9e },
    { 2, &g_gtos_arcade_maker_logo_sprites[18], g_gtos_loc_strings_buf + 0x1d1f },
    { 2, &g_gtos_arcade_maker_logo_sprites[19], g_gtos_loc_strings_buf + 0x1cc1 },
    { 2, &g_gtos_arcade_maker_logo_sprites[20], g_gtos_loc_strings_buf + 0x1c61 },
};
static struct ListHdr s_course_list_normal_hdr = { 0x01000008, 0x00000010, s_course_list_normal_items, 0 };
unsigned char g_gtos_course_movie_ids_hifi_west[4] = { 3, 6, 8, 0 };
char *g_gtos_course_title_ptrs_hifi[3] = {
    g_gtos_loc_strings_buf + 0x1a08, g_gtos_loc_strings_buf + 0x1a11, g_gtos_loc_strings_buf + 0x1a1a,
};
static struct ArcadeDualMenuItem s_course_list_hifi_items[3] = {
    { 2, &g_gtos_arcade_maker_logo_sprites[13], g_gtos_loc_strings_buf + 0x1cd7 },
    { 2, &g_gtos_arcade_maker_logo_sprites[14], g_gtos_loc_strings_buf + 0x1cc1 },
    { 2, &g_gtos_arcade_maker_logo_sprites[15], g_gtos_loc_strings_buf + 0x1caa },
};
static struct ListHdr s_course_list_hifi_hdr = { 0x01000003, 0x00000010, s_course_list_hifi_items, 0 };
static struct ArcadeSimpleMenuItem s_two_player_maker_items[10] = {
    { 0x00006003, &g_gtos_arcade_maker_logo_sprites[0] },
    { 0x00006003, &g_gtos_arcade_maker_logo_sprites[1] },
    { 0x00006003, &g_gtos_arcade_maker_logo_sprites[2] },
    { 0x00006003, &g_gtos_arcade_maker_logo_sprites[3] },
    { 0x00006003, &g_gtos_arcade_maker_logo_sprites[4] },
    { 0x00006003, &g_gtos_arcade_maker_logo_sprites[5] },
    { 0x00006003, &g_gtos_arcade_maker_logo_sprites[6] },
    { 0x00006003, &g_gtos_arcade_maker_logo_sprites[7] },
    { 0x00006003, &g_gtos_arcade_maker_logo_sprites[10] },
    { 0x00006003, &g_gtos_arcade_maker_logo_sprites[9] },
};
static struct MenuHdr s_two_player_maker_menu_p1 = { 0x7f03000a, s_two_player_maker_items, 0x00011200, 0 };
static struct MenuHdr s_two_player_maker_menu_p2 = { 0x7f03000a, s_two_player_maker_items, 0x00011200, 0 };
int g_gtos_carcade_stream_busy = 0;
unsigned char k_gtos_arcade_car_slot_map[40] = {
    2, 3, 0, 1, 2, 3, 1, 0, 0, 1, 2, 3, 2, 0, 1, 3, 0, 1, 0, 0,
    1, 2, 3, 0, 3, 0, 1, 2, 0, 3, 1, 2, 0, 1, 2, 0, 0, 1, 2, 0,
};
unsigned char k_gtos_carcade_maker_base_entries[12] = {
    0x30, 0x18, 0x00, 0x28, 0x20, 0x08, 0x40, 0x38, 0x10, 0x48, 0x00, 0x00,
};
static TextureSprite s_arcade_preview_tpage_sprites[2] = {
    { 0x16, 0, 0x7ff80000, 255, 255, (255 << 16) | 255 },
    { 0x18, 0, 0x7ff80000, 255, 255, (255 << 16) | 255 },
};
unsigned short g_gtos_course_movie_vram_xy_west[4] = { 0x01c0, 0x0000, 0x01c0, 0x0080 };
int g_gtos_carcade_stream_owner = 0;
unsigned char k_gtos_arcade_mode_palette_ids[8] = { 12, 13, 14, 15, 16, 17, 24, 0 };
static void *s_quick_arcade_screen_desc[7] = {
    (void *)0x200, g_gtos_loc_strings_buf + 0x1b40, (void *)arcade_top_update, (void *)arcade_top_draw,
    (void *)arcade_top_enter, (void *)arcade_top_return, (void *)8,
};
static void *s_arcade_difficulty_screen_desc[7] = {
    (void *)0x200, g_gtos_loc_strings_buf + 0x1b40, (void *)arcade_level_update, (void *)arcade_level_draw,
    (void *)arcade_level_enter, (void *)arcade_level_return, (void *)12,
};
static void *s_maker_select_screen_desc[7] = {
    (void *)0x200, g_gtos_loc_strings_buf + 0x1b50, (void *)maker_select_update, (void *)FN_ARC_MFR_DRAW,
    (void *)maker_select_enter, (void *)menu_screen_noop, (void *)0,
};
static void *s_machine_select_screen_desc[7] = {
    (void *)0x200, g_gtos_loc_strings_buf + 0x1b60, (void *)machine_select_update, (void *)machine_select_draw,
    (void *)machine_select_enter, (void *)machine_select_return, (void *)0,
};
static void *s_course_select_screen_desc[7] = {
    (void *)0x200, g_gtos_loc_strings_buf + 0x1b72, (void *)course_select_update, (void *)course_select_draw,
    (void *)course_select_enter, (void *)menu_screen_noop, (void *)0,
};
static void *s_two_player_machine_screen_desc[7] = {
    (void *)0x300, g_gtos_loc_strings_buf + 0x1b60, (void *)battle_2p_update, (void *)battle_2p_select_draw,
    (void *)battle_2p_enter, (void *)battle_2p_return, (void *)0,
};
asm(
    "\t.globl\tg_gtos_quick_arcade_menu\ng_gtos_quick_arcade_menu = s_quick_arcade_menu_hdr\n"
    "\t.globl\tg_gtos_quick_arcade_menu_draw\ng_gtos_quick_arcade_menu_draw = s_quick_arcade_menu_hdr\n"
    "\t.globl\tg_gtos_maker_menu_item_01_us\ng_gtos_maker_menu_item_01_us = s_maker_scroll_menu_items + 8\n"
    "\t.globl\tg_gtos_maker_scroll_menu_us\ng_gtos_maker_scroll_menu_us = s_maker_scroll_menu_hdr\n"
    "\t.globl\tg_gtos_maker_scroll_menu_jp\ng_gtos_maker_scroll_menu_jp = s_maker_scroll_menu_hdr\n"
    "\t.globl\tg_gtos_arcade_difficulty_menu\ng_gtos_arcade_difficulty_menu = s_arcade_difficulty_menu_hdr\n"
    "\t.globl\tg_gtos_course_movie_ids_normal_jp\ng_gtos_course_movie_ids_normal_jp = g_gtos_course_movie_ids_normal_west\n"
    "\t.globl\tg_gtos_course_unlock_flags_west\ng_gtos_course_unlock_flags_west = s_course_list_normal_items + 48\n"
    "\t.globl\tg_gtos_course_list_normal_west\ng_gtos_course_list_normal_west = s_course_list_normal_hdr\n"
    "\t.globl\tg_gtos_course_list_normal_jp\ng_gtos_course_list_normal_jp = s_course_list_normal_hdr\n"
    "\t.globl\tg_gtos_course_movie_ids_hifi_jp\ng_gtos_course_movie_ids_hifi_jp = g_gtos_course_movie_ids_hifi_west\n"
    "\t.globl\tg_gtos_course_list_hifi_west\ng_gtos_course_list_hifi_west = s_course_list_hifi_hdr\n"
    "\t.globl\tg_gtos_course_list_hifi_jp\ng_gtos_course_list_hifi_jp = s_course_list_hifi_hdr\n"
    "\t.globl\tg_gtos_2p_maker_menu_p1_us\ng_gtos_2p_maker_menu_p1_us = s_two_player_maker_menu_p1\n"
    "\t.globl\tg_gtos_2p_maker_menu_p1\ng_gtos_2p_maker_menu_p1 = s_two_player_maker_menu_p1\n"
    "\t.globl\tg_gtos_2p_maker_menu_p2_us\ng_gtos_2p_maker_menu_p2_us = s_two_player_maker_menu_p2\n"
    "\t.globl\tg_gtos_2p_maker_menu_p2\ng_gtos_2p_maker_menu_p2 = s_two_player_maker_menu_p2\n"
    "\t.globl\tg_gtos_carcade_stream_busy_eu\ng_gtos_carcade_stream_busy_eu = g_gtos_carcade_stream_busy\n"
    "\t.globl\tg_gtos_quick_arcade_screen\ng_gtos_quick_arcade_screen = s_quick_arcade_screen_desc\n"
    "\t.globl\tg_gtos_arcade_difficulty_screen\ng_gtos_arcade_difficulty_screen = s_arcade_difficulty_screen_desc\n"
    "\t.globl\tg_gtos_maker_select_screen\ng_gtos_maker_select_screen = s_maker_select_screen_desc\n"
    "\t.globl\tg_gtos_machine_select_screen\ng_gtos_machine_select_screen = s_machine_select_screen_desc\n"
    "\t.globl\tg_gtos_course_select_screen\ng_gtos_course_select_screen = s_course_select_screen_desc\n"
    "\t.globl\tg_gtos_course_select_theme_color\ng_gtos_course_select_theme_color = s_course_select_screen_desc + 24\n"
    "\t.globl\tg_gtos_2p_machine_select_screen\ng_gtos_2p_machine_select_screen = s_two_player_machine_screen_desc\n"
#ifdef VERSION_EU
    "\t.globl\tg_gtos_maker_scroll_menu_eu\ng_gtos_maker_scroll_menu_eu = s_maker_scroll_menu_hdr\n"
    "\t.globl\tg_gtos_2p_maker_menu_p1_eu\ng_gtos_2p_maker_menu_p1_eu = s_two_player_maker_menu_p1\n"
    "\t.globl\tg_gtos_2p_maker_menu_p2_eu\ng_gtos_2p_maker_menu_p2_eu = s_two_player_maker_menu_p2\n"
    "\t.globl\tg_gtos_course_movie_vram_xy_jp\ng_gtos_course_movie_vram_xy_jp = g_gtos_course_movie_vram_xy_west\n"
#endif
);
#else
extern char g_gtos_strings_jp[];
void arcade_top_update(void);
void arcade_top_draw(void);
void arcade_top_enter(void);
void arcade_top_return(void);
void arcade_level_update(void);
void arcade_level_draw(void);
void arcade_level_enter(void);
void arcade_level_return(void);
int maker_select_update(void);
void maker_select_draw(void);
void maker_select_enter(void);
void menu_screen_noop(void);
void machine_select_update(void);
void machine_select_draw(void);
int machine_select_enter(void);
void machine_select_return(void);
void course_select_update(void);
void course_select_draw(void);
int course_select_enter(void);
void battle_2p_update(void);
void battle_2p_draw(void);
int battle_2p_enter(void);
int battle_2p_return(void);

int g_gtos_carcade_stream_owner = 0;
unsigned char k_gtos_arcade_mode_palette_ids[8] = { 12, 13, 14, 15, 16, 17, 24, 0 };
static void *s_quick_arcade_screen_desc[7] = {
    (void *)0x200, g_gtos_strings_jp + 0x1380, (void *)arcade_top_update, (void *)arcade_top_draw,
    (void *)arcade_top_enter, (void *)arcade_top_return, (void *)8,
};
static void *s_arcade_difficulty_screen_desc[7] = {
    (void *)0x200, g_gtos_strings_jp + 0x1380, (void *)arcade_level_update, (void *)arcade_level_draw,
    (void *)arcade_level_enter, (void *)arcade_level_return, (void *)12,
};
static void *s_maker_select_screen_desc[7] = {
    (void *)0x200, g_gtos_strings_jp + 0x1390, (void *)maker_select_update, (void *)maker_select_draw,
    (void *)maker_select_enter, (void *)menu_screen_noop, (void *)0,
};
static void *s_machine_select_screen_desc[7] = {
    (void *)0x200, g_gtos_strings_jp + 0x13a0, (void *)machine_select_update, (void *)machine_select_draw,
    (void *)machine_select_enter, (void *)machine_select_return, (void *)0,
};
static void *s_course_select_screen_desc[7] = {
    (void *)0x200, g_gtos_strings_jp + 0x13b4, (void *)course_select_update, (void *)course_select_draw,
    (void *)course_select_enter, (void *)menu_screen_noop, (void *)0,
};
static void *s_two_player_machine_screen_desc[7] = {
    (void *)0x300, g_gtos_strings_jp + 0x13a0, (void *)battle_2p_update, (void *)battle_2p_draw,
    (void *)battle_2p_enter, (void *)battle_2p_return, (void *)0,
};
asm(
    "\t.globl\tg_gtos_quick_arcade_screen\ng_gtos_quick_arcade_screen = s_quick_arcade_screen_desc\n"
    "\t.globl\tg_gtos_arcade_difficulty_screen\ng_gtos_arcade_difficulty_screen = s_arcade_difficulty_screen_desc\n"
    "\t.globl\tg_gtos_maker_select_screen\ng_gtos_maker_select_screen = s_maker_select_screen_desc\n"
    "\t.globl\tg_gtos_machine_select_screen\ng_gtos_machine_select_screen = s_machine_select_screen_desc\n"
    "\t.globl\tg_gtos_course_select_screen\ng_gtos_course_select_screen = s_course_select_screen_desc\n"
    "\t.globl\tg_gtos_course_select_theme_color\ng_gtos_course_select_theme_color = s_course_select_screen_desc + 24\n"
    "\t.globl\tg_gtos_2p_machine_select_screen\ng_gtos_2p_machine_select_screen = s_two_player_machine_screen_desc\n"
);
#endif

void arcade_set_screen_colors(int idx)
{
    unsigned char val;

    val = k_gtos_arcade_mode_palette_ids[idx];
    ((unsigned char *)&s_maker_select_screen_desc[6])[0] = val;
    ((unsigned char *)&s_machine_select_screen_desc[6])[0] = val;
    ((unsigned char *)&s_course_select_screen_desc[6])[0] = val;
}
