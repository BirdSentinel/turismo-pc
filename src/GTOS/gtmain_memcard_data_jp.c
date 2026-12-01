/* Japanese memory-card titles, captions and screen descriptor; car display data. */
#include "gtmain_memcard_data_jp.h"

short car_display_pitch = -96;
short car_display_wheel_bank = 0;
unsigned int car_display_bg_rect[2] = { 0, 0x00f00140 };

char mc_game_data_title[20] = {
    0xa3, 0xc7, 0xa3, 0xd4, 0xa5, 0xb2, 0xa1, 0xbc, 0xa5, 0xe0, 0xa5, 0xc7, 0xa1, 0xbc, 0xa5, 0xbf,
    0x00, 0x00, 0x00, 0x00,
};
char mc_setting_title[24] = {
    0xa3, 0xc7, 0xa3, 0xd4, 0xa5, 0xbb, 0xa5, 0xc3, 0xa5, 0xc6, 0xa5, 0xa3, 0xa5, 0xf3, 0xa5, 0xb0,
    0xa5, 0xc7, 0xa1, 0xbc, 0xa5, 0xbf, 0x00, 0x00,
};
char mc_replay_title[20] = {
    163, 199, 163, 212, 165, 234, 165, 215, 165, 236, 165, 164, 165, 199, 161, 188, 165, 191, 0,
    0,
};

#include "gtos_mc_strings_jp.inc"

struct GTScreenDescriptor {
    int flags;
    char *title;
    int (*update)();
    int (*draw)();
    int (*init)();
    int (*resume)();
    char banner_palette;
};
extern char k_gtmain_mc_save_game_label[];
int mc_screen_update(void);
int mc_screen_draw(char *, int, int, int, int);
int mc_screen_enter_us(void);
struct GTScreenDescriptor memcard_screen = {
    0x200, k_gtmain_mc_save_game_label, mc_screen_update, mc_screen_draw, mc_screen_enter_us, mc_screen_enter_us, 5,
};
asm("\t.globl g_gtos_memcard_screen_desc\ng_gtos_memcard_screen_desc = memcard_screen\n"
    "\t.globl g_gtos_mc_screen_desc\ng_gtos_mc_screen_desc = memcard_screen\n"
    "\t.globl g_gtos_mc_screen_flags_hi\ng_gtos_mc_screen_flags_hi = memcard_screen + 1\n"
    "\t.globl g_gtos_mc_screen_title_ptr\ng_gtos_mc_screen_title_ptr = memcard_screen + 4\n"
    "\t.globl g_gtos_mc_screen_mode_id\ng_gtos_mc_screen_mode_id = memcard_screen + 24\n");
