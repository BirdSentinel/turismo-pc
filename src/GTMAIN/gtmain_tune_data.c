#include "gt_screen_descriptor.h"

/* GTMAIN tuning groups: link records, menus and help references are interleaved. */

struct PartLabel {
    short part;
    char *label;
};
struct PartLabelLink {
    int item;
    struct PartLabel *slot;
};
struct TuneSpriteEntry {
    int f0;
    int f4;
    int f8;
    int fc;
};
struct TuneCursorHeader {
    unsigned int w0;
    unsigned char *order;
    void *icons;
    unsigned int wc;
    unsigned int w10;
};
struct TuneGroupMenu {
    int count;
    void *links;
    char *title;
    char *front_label;
    char *rear_label;
    unsigned int flags;
};
struct TunePartListMenu {
    unsigned char b0, b1, b2, b3;
    void *options;
    unsigned int w8;
    unsigned int wc;
};
typedef struct {
    unsigned char f0;
    unsigned char f1;
    unsigned char mid_padding[6];
    int w8;
    int wc;
} TuneMenuSpriteInfo;
struct PartSlotPair {
    char *name;
    char *value;
};
extern char g_tune_txt_80076480[];
extern char g_tune_txt_80076490[];
extern char g_tune_txt_800764D0[];
extern char g_tune_txt_800764DC[];
extern char g_tune_txt_800764EC[];
extern char g_tune_txt_800764FC[];
extern char g_tune_txt_8007650C[];
extern char g_tune_txt_8007651C[];
extern char g_tune_txt_8007652C[];
extern char g_tune_txt_80076538[];
extern char g_tune_txt_80076544[];
extern char g_tune_txt_80076550[];
extern char g_tune_txt_80076560[];
extern char g_tune_txt_80076574[];
extern char g_tune_txt_800765B4[];
extern char g_tune_txt_800766D0[];
extern char g_tune_txt_800766D8[];
extern char g_tune_txt_800766E0[];
extern char g_tune_txt_800766E8[];
extern char g_tune_txt_800766F4[];
extern char g_tune_txt_80076700[];
extern char g_tune_txt_8007670C[];
extern char g_tune_txt_80076718[];
extern char g_tune_txt_80076724[];
extern char g_tune_txt_80076730[];
extern char g_tune_txt_8007673C[];
extern char g_tune_txt_80076744[];
extern char g_tune_txt_80076750[];
extern char g_tune_txt_80076760[];
extern char g_tune_txt_8007681C[];
extern char g_tune_txt_80076828[];
extern char g_tune_txt_80076868[];
extern char g_tune_txt_80076878[];
extern char g_tune_txt_80076888[];
extern char g_tune_txt_80076894[];
extern char g_tune_txt_800768A0[];
extern char g_tune_txt_800768B0[];
extern char g_tune_txt_800768C0[];
extern char g_tune_txt_800768CC[];
extern char g_tune_txt_800768D4[];
extern char g_tune_txt_800768E4[];
extern char g_tune_txt_800768F4[];
extern char g_tune_txt_80076914[];
extern char g_tune_txt_80076920[];
extern char g_tune_txt_8007692C[];
extern char g_tune_txt_80076934[];
extern char g_tune_txt_80076940[];
extern char g_tune_txt_80076950[];
extern char g_tune_txt_8007695C[];
extern char g_tune_txt_80076964[];
extern char g_tune_txt_80076974[];
extern char g_tune_txt_80076984[];
extern char g_tune_txt_80076994[];
extern char g_tune_txt_800769A0[];
extern char g_tune_txt_800769A8[];
extern char g_tune_txt_800769B8[];
extern char g_tune_txt_80076F70[];
extern char g_tune_txt_80076F7C[];
extern char g_tune_txt_80076F94[];
extern char g_tune_txt_80076FA0[];
extern char g_tune_lbl_8007702C[];
extern char g_tune_lbl_80077040[];
extern char g_tune_lbl_8007704C[];
extern char g_tune_lbl_80077060[];
extern char g_tune_lbl_80077070[];
extern char g_tune_lbl_8007707C[];
extern char g_tune_lbl_80077088[];
extern char g_tune_lbl_800770A0[];
extern char g_tune_lbl_800770AC[];
extern char g_tune_lbl_800770B8[];
extern char g_tune_lbl_800770C0[];
extern char g_tune_lbl_800770D0[];
extern char g_tune_lbl_800770E4[];
extern char g_tune_lbl_8007711C[];
extern char g_tune_lbl_80077130[];
extern char g_tune_lbl_80077140[];
extern char g_tune_lbl_80077158[];
extern char g_tune_lbl_80077168[];
extern char g_tune_lbl_80077178[];
extern char g_tune_lbl_80077188[];
extern char g_tune_lbl_80077198[];
extern char g_tune_lbl_800771A8[];
extern char g_tune_lbl_800771B8[];
extern char g_tune_lbl_800771C8[];
extern char g_tune_lbl_800771D8[];
extern char g_tune_lbl_800771E0[];
extern char g_tune_lbl_800771E8[];
extern char g_tune_lbl_800771F4[];
extern char g_tune_lbl_80077204[];
extern char g_tune_lbl_8007720C[];
extern char g_tune_lbl_80077214[];
extern char g_tune_lbl_8007721C[];
extern char g_tune_lbl_80077228[];
extern char g_tune_lbl_80077230[];
extern char g_tune_lbl_80077238[];
extern char g_tune_lbl_80077240[];
extern char g_tune_lbl_80077248[];
extern char g_tune_lbl_80077250[];
extern char g_tune_lbl_80077258[];
extern char g_tune_lbl_80077260[];
extern char g_tune_lbl_80077268[];
extern char g_tune_lbl_80077274[];
extern char g_tune_lbl_8007727C[];
extern char g_tune_lbl_80077284[];
extern char g_tune_lbl_8007728C[];
extern char g_tune_empty[4];
extern struct TuneSpriteEntry g_gtmain_tuning_digit_and_cursor_sprites[];

int tuning_update(void);
#if defined(VERSION_US) || defined(VERSION_EU)
int tuning_screen_draw_noop(void);
#define TUNING_DRAW tuning_screen_draw_noop
#else
int tuning_draw(void);
#define TUNING_DRAW tuning_draw
#endif
int tuning_init(void);
int menu_screen_noop(void);
struct GTScreenDescriptor tuning_screen = {
    0x200, 0, tuning_update, TUNING_DRAW, tuning_init, menu_screen_noop, 0,
};
asm("\t.globl k_gtos_replay_launch_screen_desc\nk_gtos_replay_launch_screen_desc = tuning_screen\n");

#if !defined(VERSION_US) && !defined(VERSION_EU)
asm("\t.globl g_gtmain_tuning_main_screen_desc\ng_gtmain_tuning_main_screen_desc = tuning_screen\n");
#endif

TuneMenuSpriteInfo g_gtmain_tune_part_preview_sprites[12] = {
    { 0x01, 0x17, { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 0x00500050, 0x7c1c0000 },
    { 0x01, 0x17, { 0x50, 0x00, 0x00, 0x00, 0x00, 0x00 }, 0x00500050, 0x7c1c0050 },
    { 0x01, 0x17, { 0xa0, 0x00, 0x00, 0x00, 0x00, 0x00 }, 0x00500050, 0x7c1c00a0 },
    { 0x01, 0x17, { 0x00, 0x00, 0x50, 0x00, 0x00, 0x00 }, 0x00500050, 0x7c1c5000 },
    { 0x01, 0x17, { 0x50, 0x00, 0x50, 0x00, 0x00, 0x00 }, 0x00500050, 0x7c1c5050 },
    { 0x01, 0x17, { 0xa0, 0x00, 0x50, 0x00, 0x00, 0x00 }, 0x00500050, 0x7c1c50a0 },
    { 0x01, 0x17, { 0x00, 0x00, 0xa0, 0x00, 0x00, 0x00 }, 0x00500050, 0x7c1ca000 },
    { 0x01, 0x17, { 0x50, 0x00, 0xa0, 0x00, 0x00, 0x00 }, 0x00500050, 0x7c1ca050 },
    { 0x01, 0x17, { 0xa0, 0x00, 0xa0, 0x00, 0x00, 0x00 }, 0x00500050, 0x7c1ca0a0 },
    { 0x01, 0x18, { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 0x00500050, 0x7c1c0000 },
    { 0x01, 0x18, { 0x50, 0x00, 0x00, 0x00, 0x00, 0x00 }, 0x00500050, 0x7c1c0050 },
    { 0x01, 0x18, { 0xa0, 0x00, 0x00, 0x00, 0x00, 0x00 }, 0x00500050, 0x7c1c00a0 },
};
unsigned char g_tune_cursor_order[12] = { 0x00, 0x01, 0x20, 0x02, 0x03, 0x20, 0x06, 0x07, 0x20, 0x08, 0x09, 0x20 };
struct TuneCursorHeader g_gtmain_change_parts_group_cursor = { 0x00000404, g_tune_cursor_order, &g_gtmain_tuning_digit_and_cursor_sprites[11], 0x00000020, 0x00000000 };
struct PartSlotPair g_tune_slots_0[6] = {
    { (char *)g_tune_lbl_8007702C, g_tune_empty },
    { (char *)g_tune_lbl_80077040, g_tune_empty },
    { (char *)g_tune_lbl_8007704C, g_tune_empty },
    { (char *)g_tune_lbl_80077060, g_tune_empty },
    { (char *)g_tune_lbl_8007711C, g_tune_empty },
    { (char *)g_tune_lbl_80077130, g_tune_empty },
};
struct PartLabelLink g_gtmain_tune_suspension_links[6] = {
    { 3, (struct PartLabel *)&g_tune_slots_0[0] },
    { 3, (struct PartLabel *)&g_tune_slots_0[1] },
    { 3, (struct PartLabel *)&g_tune_slots_0[2] },
    { 3, (struct PartLabel *)&g_tune_slots_0[3] },
    { 3, (struct PartLabel *)&g_tune_slots_0[4] },
    { 3, (struct PartLabel *)&g_tune_slots_0[5] },
};
struct TuneGroupMenu g_tune_group_0 = { 6, g_gtmain_tune_suspension_links, (char *)g_tune_txt_80076F70, g_tune_empty, g_tune_empty, 0xfce48406 };
char *g_tune_help_0[6] = { (char *)g_tune_txt_800766D0, (char *)g_tune_txt_800766D8, (char *)g_tune_txt_800766E0, (char *)g_tune_txt_800766E8, (char *)g_tune_txt_800766F4, (char *)g_tune_txt_800766F4 };
struct PartSlotPair g_tune_slots_1[3] = {
    { (char *)g_tune_lbl_80077070, g_tune_empty },
    { (char *)g_tune_lbl_8007707C, g_tune_empty },
    { (char *)g_tune_lbl_80077088, g_tune_empty },
};
struct PartLabelLink g_gtmain_tune_engine_links[3] = {
    { 3, (struct PartLabel *)&g_tune_slots_1[0] },
    { 3, (struct PartLabel *)&g_tune_slots_1[1] },
    { 3, (struct PartLabel *)&g_tune_slots_1[2] },
};
struct TuneGroupMenu g_tune_group_1 = { 3, g_gtmain_tune_engine_links, (char *)g_tune_txt_80076F7C, g_tune_empty, g_tune_empty, 0x006cfc03 };
char *g_tune_help_1[3] = { (char *)g_tune_txt_80076700, (char *)g_tune_txt_8007670C, (char *)g_tune_txt_80076718 };
struct PartSlotPair g_tune_slots_2[4] = {
    { (char *)g_tune_lbl_800770A0, g_tune_empty },
    { (char *)g_tune_lbl_800770AC, g_tune_empty },
    { (char *)g_tune_lbl_800770B8, g_tune_empty },
    { (char *)g_tune_lbl_800770C0, g_tune_empty },
};
struct PartLabelLink g_gtmain_tune_drivetrain_links[4] = {
    { 3, (struct PartLabel *)&g_tune_slots_2[0] },
    { 3, (struct PartLabel *)&g_tune_slots_2[1] },
    { 3, (struct PartLabel *)&g_tune_slots_2[2] },
    { 3, (struct PartLabel *)&g_tune_slots_2[3] },
};
struct TuneGroupMenu g_tune_group_2 = { 4, g_gtmain_tune_drivetrain_links, (char *)g_tune_txt_80076F94, g_tune_empty, g_tune_empty, 0x00f4fc04 };
char *g_tune_help_2[4] = { (char *)g_tune_txt_80076724, (char *)g_tune_txt_80076730, (char *)g_tune_txt_8007673C, (char *)g_tune_txt_80076744 };
struct PartSlotPair g_tune_slots_3[2] = {
    { (char *)g_tune_lbl_800770D0, g_tune_empty },
    { (char *)g_tune_lbl_800770E4, g_tune_empty },
};
struct PartLabelLink g_gtmain_tune_aspiration_links[2] = {
    { 3, (struct PartLabel *)&g_tune_slots_3[0] },
    { 3, (struct PartLabel *)&g_tune_slots_3[1] },
};
struct TuneGroupMenu g_tune_group_3 = { 2, g_gtmain_tune_aspiration_links, (char *)g_tune_txt_80076FA0, g_tune_empty, g_tune_empty, 0x6ccc0002 };
char *g_tune_help_3[2] = { (char *)g_tune_txt_80076750, (char *)g_tune_txt_80076760 };
char **k_gtmain_tune_group_help_tables[4] = { g_tune_help_0, g_tune_help_1, g_tune_help_2, g_tune_help_3 };
signed char k_gtmain_tire_compound_slot_order[12] = { 0, 4, 2, 3, 1, 8, 6, 7, 5, 0, 0, 0 };
struct PartLabel g_gtmain_tune_tire_options[9] = {
    { 0x40a, (char *)g_tune_lbl_80077140 },
    { 0xa, (char *)g_tune_lbl_80077188 },
    { 0x10a, (char *)g_tune_lbl_80077178 },
    { 0x20a, (char *)g_tune_lbl_80077168 },
    { 0x30a, (char *)g_tune_lbl_80077158 },
    { 0xa, (char *)g_tune_lbl_800771C8 },
    { 0x10a, (char *)g_tune_lbl_800771B8 },
    { 0x20a, (char *)g_tune_lbl_800771A8 },
    { 0x30a, (char *)g_tune_lbl_80077198 },
};
char *g_tune_desc_0[9] = { (char *)g_tune_txt_800765B4, (char *)g_tune_txt_8007681C, (char *)g_tune_txt_8007681C, (char *)g_tune_txt_8007681C, (char *)g_tune_txt_8007681C, (char *)g_tune_txt_80076828, (char *)g_tune_txt_80076828, (char *)g_tune_txt_80076828, (char *)g_tune_txt_80076828 };
struct PartLabel g_tune_opts_1[2] = {
    { 0x1, (char *)g_tune_lbl_80077140 },
    { 0x1, (char *)g_tune_lbl_800771D8 },
};
char *g_tune_desc_1[2] = { (char *)g_tune_txt_800765B4, (char *)g_tune_txt_80076868 };
struct PartLabel g_tune_opts_2[2] = {
    { 0x1, (char *)g_tune_lbl_80077140 },
    { 0x1, (char *)g_tune_lbl_8007704C },
};
char *g_tune_desc_2[2] = { (char *)g_tune_txt_800765B4, (char *)g_tune_txt_80076878 };
struct PartLabel g_tune_opts_3[4] = {
    { 0x1, (char *)g_tune_lbl_80077140 },
    { 0x1, (char *)g_tune_lbl_800771E0 },
    { 0x1, (char *)g_tune_lbl_800771E8 },
    { 0x1, (char *)g_tune_lbl_800771F4 },
};
char *g_tune_desc_3[4] = { (char *)g_tune_txt_800765B4, (char *)g_tune_txt_80076888, (char *)g_tune_txt_80076894, (char *)g_tune_txt_800768A0 };
struct PartLabel g_tune_opts_4[4] = {
    { 0x1, (char *)g_tune_lbl_80077140 },
    { 0x1, (char *)g_tune_lbl_80077204 },
    { 0x1, (char *)g_tune_lbl_8007720C },
    { 0x1, (char *)g_tune_lbl_80077214 },
};
char *g_tune_desc_4[4] = { (char *)g_tune_txt_800765B4, (char *)g_tune_txt_800768B0, (char *)g_tune_txt_800768B0, (char *)g_tune_txt_800768B0 };
struct PartLabel g_tune_opts_5[4] = {
    { 0x1, (char *)g_tune_lbl_80077140 },
    { 0x1, (char *)g_tune_lbl_80077204 },
    { 0x1, (char *)g_tune_lbl_8007720C },
    { 0x1, (char *)g_tune_lbl_80077214 },
};
char *g_tune_desc_5[4] = { (char *)g_tune_txt_800765B4, (char *)g_tune_txt_800768B0, (char *)g_tune_txt_800768B0, (char *)g_tune_txt_800768B0 };
struct PartLabel g_tune_opts_6[2] = {
    { 0x1, (char *)g_tune_lbl_80077140 },
    { 0x1, (char *)g_tune_lbl_8007721C },
};
char *g_tune_desc_6[2] = { (char *)g_tune_txt_800765B4, (char *)g_tune_txt_800768C0 };
struct PartLabel g_tune_opts_7[5] = {
    { 0x1, (char *)g_tune_lbl_80077140 },
    { 0x1, (char *)g_tune_lbl_80077228 },
    { 0x1, (char *)g_tune_lbl_80077230 },
    { 0x1, (char *)g_tune_lbl_80077238 },
    { 0x1, (char *)g_tune_lbl_80077240 },
};
char *g_tune_desc_7[5] = { (char *)g_tune_txt_800765B4, (char *)g_tune_txt_800768CC, (char *)g_tune_txt_800768D4, (char *)g_tune_txt_800768E4, (char *)g_tune_txt_800768F4 };
struct PartLabel g_tune_opts_8[4] = {
    { 0x1, (char *)g_tune_lbl_80077140 },
    { 0x1, (char *)g_tune_lbl_80077248 },
    { 0x1, (char *)g_tune_lbl_80077250 },
    { 0x1, (char *)g_tune_lbl_80077258 },
};
char *g_tune_desc_8[4] = { (char *)g_tune_txt_800765B4, (char *)g_tune_txt_800768CC, (char *)g_tune_txt_80076914, (char *)g_tune_txt_80076920 };
struct PartLabel g_tune_opts_9[4] = {
    { 0x1, (char *)g_tune_lbl_80077140 },
    { 0x1, (char *)g_tune_lbl_80077260 },
    { 0x1, (char *)g_tune_lbl_80077268 },
    { 0x1, (char *)g_tune_lbl_800771F4 },
};
char *g_tune_desc_9[4] = { (char *)g_tune_txt_800765B4, (char *)g_tune_txt_8007692C, (char *)g_tune_txt_80076934, (char *)g_tune_txt_80076940 };
struct PartLabel g_tune_opts_10[4] = {
    { 0x1, (char *)g_tune_lbl_80077140 },
    { 0x1, (char *)g_tune_lbl_800771E0 },
    { 0x1, (char *)g_tune_lbl_800771E8 },
    { 0x1, (char *)g_tune_lbl_800771D8 },
};
char *g_tune_desc_10[4] = { (char *)g_tune_txt_800765B4, (char *)g_tune_txt_80076950, (char *)g_tune_txt_80076950, (char *)g_tune_txt_80076950 };
struct PartLabel g_tune_opts_11[4] = {
    { 0x1, (char *)g_tune_lbl_80077140 },
    { 0x1, (char *)g_tune_lbl_80077274 },
    { 0x1, (char *)g_tune_lbl_8007727C },
    { 0x1, (char *)g_tune_lbl_80077284 },
};
char *g_tune_desc_11[4] = { (char *)g_tune_txt_800765B4, (char *)g_tune_txt_8007695C, (char *)g_tune_txt_80076964, (char *)g_tune_txt_80076974 };
struct PartLabel g_tune_opts_12[2] = {
    { 0x1, (char *)g_tune_lbl_80077140 },
    { 0x1, (char *)g_tune_lbl_8007728C },
};
char *g_tune_desc_12[2] = { (char *)g_tune_txt_800765B4, (char *)g_tune_txt_80076984 };
struct PartLabel g_tune_opts_13[4] = {
    { 0x1, (char *)g_tune_lbl_80077140 },
    { 0x1, (char *)g_tune_lbl_800771E0 },
    { 0x1, (char *)g_tune_lbl_800771E8 },
    { 0x1, (char *)g_tune_lbl_800771D8 },
};
char *g_tune_desc_13[4] = { (char *)g_tune_txt_800765B4, (char *)g_tune_txt_80076994, (char *)g_tune_txt_800769A0, (char *)g_tune_txt_800769A8 };
struct PartLabel g_tune_opts_14[3] = {
    { 0x1, (char *)g_tune_lbl_80077140 },
    { 0x1, (char *)g_tune_lbl_800771E0 },
    { 0x1, (char *)g_tune_lbl_800771D8 },
};
char *g_tune_desc_14[3] = { (char *)g_tune_txt_800765B4, (char *)g_tune_txt_800769B8, (char *)g_tune_txt_800769B8 };
unsigned char k_gtmain_tune_suspension_opt_counts[8] = { 0x09, 0x02, 0x02, 0x04, 0x04, 0x04, 0x00, 0x00 };
unsigned char k_gtmain_tune_engine_opt_counts[4] = { 0x02, 0x05, 0x04, 0x00 };
unsigned char k_gtmain_tune_drivetrain_opt_counts[4] = { 0x04, 0x04, 0x04, 0x02 };
unsigned char k_gtmain_tune_aspiration_opt_counts[4] = { 0x04, 0x03, 0x00, 0x00 };
struct PartLabel *k_gtmain_tune_suspension_opt_tables[6] = { g_gtmain_tune_tire_options, g_tune_opts_1, g_tune_opts_2, g_tune_opts_3, g_tune_opts_4, g_tune_opts_5 };
struct PartLabel *k_gtmain_tune_engine_opt_tables[3] = { g_tune_opts_6, g_tune_opts_7, g_tune_opts_8 };
struct PartLabel *k_gtmain_tune_drivetrain_opt_tables[4] = { g_tune_opts_9, g_tune_opts_10, g_tune_opts_11, g_tune_opts_12 };
struct PartLabel *k_gtmain_tune_aspiration_opt_tables[2] = { g_tune_opts_13, g_tune_opts_14 };
int *k_gtmain_tune_suspension_desc_tables[6] = { (int *)g_tune_desc_0, (int *)g_tune_desc_1, (int *)g_tune_desc_2, (int *)g_tune_desc_3, (int *)g_tune_desc_4, (int *)g_tune_desc_5 };
int *k_gtmain_tune_engine_desc_tables[3] = { (int *)g_tune_desc_6, (int *)g_tune_desc_7, (int *)g_tune_desc_8 };
int *k_gtmain_tune_drivetrain_desc_tables[4] = { (int *)g_tune_desc_9, (int *)g_tune_desc_10, (int *)g_tune_desc_11, (int *)g_tune_desc_12 };
int *k_gtmain_tune_aspiration_desc_tables[2] = { (int *)g_tune_desc_13, (int *)g_tune_desc_14 };
struct TunePartListMenu g_gtmain_tune_part_list_menu = { 0x09, 0x00, 0x09, 0x06, g_gtmain_tune_tire_options, 0x01040c02, 0x00000000 };
char *k_gtmain_tune_suspension_part_titles[6] = { (char *)g_tune_txt_800764D0, (char *)g_tune_txt_800764DC, (char *)g_tune_txt_80076490, (char *)g_tune_txt_800764EC, (char *)g_tune_txt_80076480, (char *)g_tune_txt_80076480 };
char *k_gtmain_tune_engine_part_titles[3] = { (char *)g_tune_txt_800764FC, (char *)g_tune_txt_8007650C, (char *)g_tune_txt_8007651C };
char *k_gtmain_tune_drivetrain_part_titles[4] = { (char *)g_tune_txt_8007652C, (char *)g_tune_txt_80076538, (char *)g_tune_txt_80076544, (char *)g_tune_txt_80076550 };
char *k_gtmain_tune_aspiration_part_titles[2] = { (char *)g_tune_txt_80076560, (char *)g_tune_txt_80076574 };
unsigned char k_gtmain_tune_suspension_icon_ids[8] = { 0x00, 0x01, 0x01, 0x02, 0x03, 0x03, 0x00, 0x00 };
unsigned char k_gtmain_tune_engine_icon_ids[4] = { 0x04, 0x05, 0x05, 0x00 };
unsigned char k_gtmain_tune_drivetrain_icon_ids[4] = { 0x07, 0x06, 0x08, 0x09 };
unsigned char k_gtmain_tune_aspiration_icon_ids[4] = { 0x0a, 0x0b, 0x00, 0x00 };
unsigned char k_gtmain_tune_suspension_cat_ids[8] = { 0x22, 0x10, 0x11, 0x21, 0x1f, 0x20, 0x00, 0x00 };
unsigned char k_gtmain_tune_engine_cat_ids[4] = { 0x14, 0x23, 0x1b, 0x00 };
unsigned char k_gtmain_tune_drivetrain_cat_ids[4] = { 0x17, 0x16, 0x12, 0x1d };
unsigned char k_gtmain_tune_aspiration_cat_ids[4] = { 0x1a, 0x18, 0x00, 0x00 };
