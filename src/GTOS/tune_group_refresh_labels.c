#if defined(VERSION_US)
#define CURRENT_CAR g_gtmain_us_current_car_ptr
#define DEFAULT_PARTS g_gtmain_us_default_parts_buf
#define PART_DATA g_gtos_us_shared_scratch_buf
#elif defined(VERSION_EU)
#define CURRENT_CAR g_gtmain_eu_current_car_ptr
#define DEFAULT_PARTS g_gtmain_eu_default_parts_buf
#define PART_DATA g_gtos_eu_shared_scratch_buf
#else
#define CURRENT_CAR g_gtos_current_car_setting_ptr
#define DEFAULT_PARTS g_gtos_default_part_mask_0
#define PART_DATA g_gtos_jp_shared_scratch_buf
#endif

struct PartLabel {
    short part;
    char *label;
};

struct PartLabelLink {
    int item;
    struct PartLabel *slot;
};


struct PartSlotPair {
    char *name;
    char *value;
};

extern char g_tune_empty[];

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

struct PartGroupMenu {
    int count;
    struct PartLabelLink *links;
    char *title;
    char *primary_subtitle;
    char *secondary_subtitle;
    unsigned int flags;
};

struct PartCatMeta {
    unsigned char b[4];
    struct PartLabel *first_opts;
    unsigned char c[4];
    int pad;
};

extern char g_tune_desc_80076480[];
extern char g_tune_desc_80076490[];
extern char g_tune_desc_800764D0[];
extern char g_tune_desc_800764DC[];
extern char g_tune_desc_800764EC[];
extern char g_tune_desc_800764FC[];
extern char g_tune_desc_8007650C[];
extern char g_tune_desc_8007651C[];
extern char g_tune_desc_8007652C[];
extern char g_tune_desc_80076538[];
extern char g_tune_desc_80076544[];
extern char g_tune_desc_80076550[];
extern char g_tune_desc_80076560[];
extern char g_tune_desc_80076574[];
extern char g_tune_desc_800765B4[];
extern char g_tune_desc_800766D0[];
extern char g_tune_desc_800766D8[];
extern char g_tune_desc_800766E0[];
extern char g_tune_desc_800766E8[];
extern char g_tune_desc_800766F4[];
extern char g_tune_desc_80076700[];
extern char g_tune_desc_8007670C[];
extern char g_tune_desc_80076718[];
extern char g_tune_desc_80076724[];
extern char g_tune_desc_80076730[];
extern char g_tune_desc_8007673C[];
extern char g_tune_desc_80076744[];
extern char g_tune_desc_80076750[];
extern char g_tune_desc_80076760[];
extern char g_tune_desc_8007681C[];
extern char g_tune_desc_80076828[];
extern char g_tune_desc_80076868[];
extern char g_tune_desc_80076878[];
extern char g_tune_desc_80076888[];
extern char g_tune_desc_80076894[];
extern char g_tune_desc_800768A0[];
extern char g_tune_desc_800768B0[];
extern char g_tune_desc_800768C0[];
extern char g_tune_desc_800768CC[];
extern char g_tune_desc_800768D4[];
extern char g_tune_desc_800768E4[];
extern char g_tune_desc_800768F4[];
extern char g_tune_desc_80076914[];
extern char g_tune_desc_80076920[];
extern char g_tune_desc_8007692C[];
extern char g_tune_desc_80076934[];
extern char g_tune_desc_80076940[];
extern char g_tune_desc_80076950[];
extern char g_tune_desc_8007695C[];
extern char g_tune_desc_80076964[];
extern char g_tune_desc_80076974[];
extern char g_tune_desc_80076984[];
extern char g_tune_desc_80076994[];
extern char g_tune_desc_800769A0[];
extern char g_tune_desc_800769A8[];
extern char g_tune_desc_800769B8[];
extern char g_tune_desc_80076F70[];
extern char g_tune_desc_80076F7C[];
extern char g_tune_desc_80076F94[];
extern char g_tune_desc_80076FA0[];

typedef struct {
    unsigned char before_tpage_padding;
    unsigned char tpage;
    unsigned char before_wh_padding[6];
    unsigned int wh;
    unsigned int uv;
} IconInfo;

extern IconInfo k_gtos_frontend_icon_table[];

#ifndef GTMAIN_TUNING_TABLES
static unsigned char s_tune_glyph_map[16] = {
    0x00, 0x01, 0x20, 0x02, 0x03, 0x20, 0x06, 0x07,
    0x20, 0x08, 0x09, 0x20, 0x04, 0x04, 0x00, 0x00,
};

static struct {
    unsigned char *map;
    IconInfo *icons;
    int count;
    int pad;
} s_tune_glyph_tbl = { s_tune_glyph_map, &k_gtos_frontend_icon_table[28], 0x20, 0 };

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
struct PartGroupMenu g_tune_group_menu_0 = { 6, g_gtmain_tune_suspension_links, g_tune_desc_80076F70, g_tune_empty, g_tune_empty, 0xfce48406u };
char *g_tune_slot_desc_0[6] = { g_tune_desc_800766D0, g_tune_desc_800766D8, g_tune_desc_800766E0, g_tune_desc_800766E8, g_tune_desc_800766F4, g_tune_desc_800766F4 };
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
struct PartGroupMenu g_tune_group_menu_1 = { 3, g_gtmain_tune_engine_links, g_tune_desc_80076F7C, g_tune_empty, g_tune_empty, 0x006cfc03u };
char *g_tune_slot_desc_1[3] = { g_tune_desc_80076700, g_tune_desc_8007670C, g_tune_desc_80076718 };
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
struct PartGroupMenu g_tune_group_menu_2 = { 4, g_gtmain_tune_drivetrain_links, g_tune_desc_80076F94, g_tune_empty, g_tune_empty, 0x00f4fc04u };
char *g_tune_slot_desc_2[4] = { g_tune_desc_80076724, g_tune_desc_80076730, g_tune_desc_8007673C, g_tune_desc_80076744 };
struct PartSlotPair g_tune_slots_3[2] = {
    { (char *)g_tune_lbl_800770D0, g_tune_empty },
    { (char *)g_tune_lbl_800770E4, g_tune_empty },
};
struct PartLabelLink g_gtmain_tune_aspiration_links[2] = {
    { 3, (struct PartLabel *)&g_tune_slots_3[0] },
    { 3, (struct PartLabel *)&g_tune_slots_3[1] },
};
struct PartGroupMenu g_tune_group_menu_3 = { 2, g_gtmain_tune_aspiration_links, g_tune_desc_80076FA0, g_tune_empty, g_tune_empty, 0x6ccc0002u };
char *g_tune_slot_desc_3[2] = { g_tune_desc_80076750, g_tune_desc_80076760 };
char **g_tune_group_descs[4] = { g_tune_slot_desc_0, g_tune_slot_desc_1, g_tune_slot_desc_2, g_tune_slot_desc_3 };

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
char *g_tune_opt_desc_0[9] = { g_tune_desc_800765B4, g_tune_desc_8007681C, g_tune_desc_8007681C, g_tune_desc_8007681C, g_tune_desc_8007681C, g_tune_desc_80076828, g_tune_desc_80076828, g_tune_desc_80076828, g_tune_desc_80076828 };
struct PartLabel g_tune_opts_1[2] = {
    { 0x1, (char *)g_tune_lbl_80077140 },
    { 0x1, (char *)g_tune_lbl_800771D8 },
};
char *g_tune_opt_desc_1[2] = { g_tune_desc_800765B4, g_tune_desc_80076868 };
struct PartLabel g_tune_opts_2[2] = {
    { 0x1, (char *)g_tune_lbl_80077140 },
    { 0x1, (char *)g_tune_lbl_8007704C },
};
char *g_tune_opt_desc_2[2] = { g_tune_desc_800765B4, g_tune_desc_80076878 };
struct PartLabel g_tune_opts_3[4] = {
    { 0x1, (char *)g_tune_lbl_80077140 },
    { 0x1, (char *)g_tune_lbl_800771E0 },
    { 0x1, (char *)g_tune_lbl_800771E8 },
    { 0x1, (char *)g_tune_lbl_800771F4 },
};
char *g_tune_opt_desc_3[4] = { g_tune_desc_800765B4, g_tune_desc_80076888, g_tune_desc_80076894, g_tune_desc_800768A0 };
struct PartLabel g_tune_opts_4[4] = {
    { 0x1, (char *)g_tune_lbl_80077140 },
    { 0x1, (char *)g_tune_lbl_80077204 },
    { 0x1, (char *)g_tune_lbl_8007720C },
    { 0x1, (char *)g_tune_lbl_80077214 },
};
char *g_tune_opt_desc_4[4] = { g_tune_desc_800765B4, g_tune_desc_800768B0, g_tune_desc_800768B0, g_tune_desc_800768B0 };
struct PartLabel g_tune_opts_5[4] = {
    { 0x1, (char *)g_tune_lbl_80077140 },
    { 0x1, (char *)g_tune_lbl_80077204 },
    { 0x1, (char *)g_tune_lbl_8007720C },
    { 0x1, (char *)g_tune_lbl_80077214 },
};
char *g_tune_opt_desc_5[4] = { g_tune_desc_800765B4, g_tune_desc_800768B0, g_tune_desc_800768B0, g_tune_desc_800768B0 };
struct PartLabel g_tune_opts_6[2] = {
    { 0x1, (char *)g_tune_lbl_80077140 },
    { 0x1, (char *)g_tune_lbl_8007721C },
};
char *g_tune_opt_desc_6[2] = { g_tune_desc_800765B4, g_tune_desc_800768C0 };
struct PartLabel g_tune_opts_7[5] = {
    { 0x1, (char *)g_tune_lbl_80077140 },
    { 0x1, (char *)g_tune_lbl_80077228 },
    { 0x1, (char *)g_tune_lbl_80077230 },
    { 0x1, (char *)g_tune_lbl_80077238 },
    { 0x1, (char *)g_tune_lbl_80077240 },
};
char *g_tune_opt_desc_7[5] = { g_tune_desc_800765B4, g_tune_desc_800768CC, g_tune_desc_800768D4, g_tune_desc_800768E4, g_tune_desc_800768F4 };
struct PartLabel g_tune_opts_8[4] = {
    { 0x1, (char *)g_tune_lbl_80077140 },
    { 0x1, (char *)g_tune_lbl_80077248 },
    { 0x1, (char *)g_tune_lbl_80077250 },
    { 0x1, (char *)g_tune_lbl_80077258 },
};
char *g_tune_opt_desc_8[4] = { g_tune_desc_800765B4, g_tune_desc_800768CC, g_tune_desc_80076914, g_tune_desc_80076920 };
struct PartLabel g_tune_opts_9[4] = {
    { 0x1, (char *)g_tune_lbl_80077140 },
    { 0x1, (char *)g_tune_lbl_80077260 },
    { 0x1, (char *)g_tune_lbl_80077268 },
    { 0x1, (char *)g_tune_lbl_800771F4 },
};
char *g_tune_opt_desc_9[4] = { g_tune_desc_800765B4, g_tune_desc_8007692C, g_tune_desc_80076934, g_tune_desc_80076940 };
struct PartLabel g_tune_opts_10[4] = {
    { 0x1, (char *)g_tune_lbl_80077140 },
    { 0x1, (char *)g_tune_lbl_800771E0 },
    { 0x1, (char *)g_tune_lbl_800771E8 },
    { 0x1, (char *)g_tune_lbl_800771D8 },
};
char *g_tune_opt_desc_10[4] = { g_tune_desc_800765B4, g_tune_desc_80076950, g_tune_desc_80076950, g_tune_desc_80076950 };
struct PartLabel g_tune_opts_11[4] = {
    { 0x1, (char *)g_tune_lbl_80077140 },
    { 0x1, (char *)g_tune_lbl_80077274 },
    { 0x1, (char *)g_tune_lbl_8007727C },
    { 0x1, (char *)g_tune_lbl_80077284 },
};
char *g_tune_opt_desc_11[4] = { g_tune_desc_800765B4, g_tune_desc_8007695C, g_tune_desc_80076964, g_tune_desc_80076974 };
struct PartLabel g_tune_opts_12[2] = {
    { 0x1, (char *)g_tune_lbl_80077140 },
    { 0x1, (char *)g_tune_lbl_8007728C },
};
char *g_tune_opt_desc_12[2] = { g_tune_desc_800765B4, g_tune_desc_80076984 };
struct PartLabel g_tune_opts_13[4] = {
    { 0x1, (char *)g_tune_lbl_80077140 },
    { 0x1, (char *)g_tune_lbl_800771E0 },
    { 0x1, (char *)g_tune_lbl_800771E8 },
    { 0x1, (char *)g_tune_lbl_800771D8 },
};
char *g_tune_opt_desc_13[4] = { g_tune_desc_800765B4, g_tune_desc_80076994, g_tune_desc_800769A0, g_tune_desc_800769A8 };
struct PartLabel g_tune_opts_14[3] = {
    { 0x1, (char *)g_tune_lbl_80077140 },
    { 0x1, (char *)g_tune_lbl_800771E0 },
    { 0x1, (char *)g_tune_lbl_800771D8 },
};
char *g_tune_opt_desc_14[3] = { g_tune_desc_800765B4, g_tune_desc_800769B8, g_tune_desc_800769B8 };

unsigned char g_tune_opt_counts_0[8] = { 9, 2, 2, 4, 4, 4, 0, 0 };
unsigned char g_tune_opt_counts_1[4] = { 2, 5, 4, 0 };
unsigned char g_tune_opt_counts_2[4] = { 4, 4, 4, 2 };
unsigned char g_tune_opt_counts_3[4] = { 4, 3, 0, 0 };

struct PartLabel *k_gtmain_tune_suspension_opt_tables[6] = { g_gtmain_tune_tire_options, g_tune_opts_1, g_tune_opts_2, g_tune_opts_3, g_tune_opts_4, g_tune_opts_5 };
struct PartLabel *k_gtmain_tune_engine_opt_tables[3] = { g_tune_opts_6, g_tune_opts_7, g_tune_opts_8 };
struct PartLabel *k_gtmain_tune_drivetrain_opt_tables[4] = { g_tune_opts_9, g_tune_opts_10, g_tune_opts_11, g_tune_opts_12 };
struct PartLabel *k_gtmain_tune_aspiration_opt_tables[2] = { g_tune_opts_13, g_tune_opts_14 };

char **g_tune_desc_tbl[15] = {
    g_tune_opt_desc_0, g_tune_opt_desc_1, g_tune_opt_desc_2, g_tune_opt_desc_3, g_tune_opt_desc_4, g_tune_opt_desc_5,
    g_tune_opt_desc_6, g_tune_opt_desc_7, g_tune_opt_desc_8,
    g_tune_opt_desc_9, g_tune_opt_desc_10, g_tune_opt_desc_11, g_tune_opt_desc_12,
    g_tune_opt_desc_13, g_tune_opt_desc_14,
};
struct PartCatMeta g_tune_cat_meta = { { 9, 0, 9, 6 }, g_gtmain_tune_tire_options, { 2, 12, 4, 1 }, 0 };
char *g_tune_cat_desc[15] = { g_tune_desc_800764D0, g_tune_desc_800764DC, g_tune_desc_80076490, g_tune_desc_800764EC, g_tune_desc_80076480, g_tune_desc_80076480, g_tune_desc_800764FC, g_tune_desc_8007650C, g_tune_desc_8007651C, g_tune_desc_8007652C, g_tune_desc_80076538, g_tune_desc_80076544, g_tune_desc_80076550, g_tune_desc_80076560, g_tune_desc_80076574 };
unsigned char g_tune_cat_order[20] = { 0, 1, 1, 2, 3, 3, 0, 0, 4, 5, 5, 0, 7, 6, 8, 9, 10, 11, 0, 0 };

unsigned char k_gtmain_tune_suspension_cat_ids[8] = { 0x22, 0x10, 0x11, 0x21, 0x1f, 0x20, 0x00, 0x00 };
unsigned char k_gtmain_tune_engine_cat_ids[4] = { 0x14, 0x23, 0x1b, 0x00 };
unsigned char k_gtmain_tune_drivetrain_cat_ids[4] = { 0x17, 0x16, 0x12, 0x1d };
unsigned char k_gtmain_tune_aspiration_cat_ids[4] = { 0x1a, 0x18, 0x00, 0x00 };
short k_gtos_part_check_categories[16] = {
    0x22, 0x10, 0x11, 0x21, 0x1f, 0x20, 0x14, 0x23,
    0x1b, 0x17, 0x16, 0x12, 0x1d, 0x1a, 0x18, -1,
};

#else
extern struct PartLabelLink g_gtmain_tune_suspension_links[], g_gtmain_tune_engine_links[], g_gtmain_tune_drivetrain_links[], g_gtmain_tune_aspiration_links[];
extern struct PartLabel *k_gtmain_tune_suspension_opt_tables[], *k_gtmain_tune_engine_opt_tables[], *k_gtmain_tune_drivetrain_opt_tables[], *k_gtmain_tune_aspiration_opt_tables[];
extern unsigned char k_gtmain_tune_suspension_cat_ids[], k_gtmain_tune_engine_cat_ids[], k_gtmain_tune_drivetrain_cat_ids[], k_gtmain_tune_aspiration_cat_ids[];
#endif

static struct PartLabelLink *k_gtos_tune_group_links[4] = {
    g_gtmain_tune_suspension_links, g_gtmain_tune_engine_links, g_gtmain_tune_drivetrain_links, g_gtmain_tune_aspiration_links,
};
static struct PartLabel **k_gtos_tune_group_labels[4] = {
    k_gtmain_tune_suspension_opt_tables, k_gtmain_tune_engine_opt_tables, k_gtmain_tune_drivetrain_opt_tables, k_gtmain_tune_aspiration_opt_tables,
};
static unsigned char *k_gtos_tune_group_types[4] = {
    k_gtmain_tune_suspension_cat_ids, k_gtmain_tune_engine_cat_ids, k_gtmain_tune_drivetrain_cat_ids, k_gtmain_tune_aspiration_cat_ids,
};
static unsigned char k_gtos_tune_group_counts[4] = { 0x06, 0x03, 0x04, 0x02 };
extern int k_gtmain_car_part_field_offsets;
extern int CURRENT_CAR;
extern unsigned char DEFAULT_PARTS[];
#if defined(VERSION_US)
asm("\t.comm\tg_gtos_us_shared_scratch_buf, 4\n");
#elif defined(VERSION_EU)
asm("\t.comm\tg_gtos_eu_shared_scratch_buf, 4\n");
#else
asm("\t.comm\tg_gtos_jp_shared_scratch_buf, 4\n");
#endif
extern char PART_DATA[];
extern int part_get_type();

void tune_group_refresh_labels(int group)
{
    /* kept: the plain form compiles differently; cause not established */
    char scratch[8];
    int offsets = (int)&k_gtmain_car_part_field_offsets;
    int data = (int)PART_DATA;
    int count = k_gtos_tune_group_counts[group];
    struct PartLabelLink *firstLink = k_gtos_tune_group_links[group];
    struct PartLabel **firstLabels = k_gtos_tune_group_labels[group];
    unsigned char *firstTypes = k_gtos_tune_group_types[group];
    int i = 0;

    if (count != 0) {
        char *empty = "----";
        unsigned char *defaults = DEFAULT_PARTS + group;
        unsigned char *types = firstTypes;
        struct PartLabel **labels = firstLabels;
        struct PartLabelLink *link = firstLink;

        do {
            int type = *types;
            int offset = *(unsigned char *)(type + offsets);
            unsigned char *car = (unsigned char *)CURRENT_CAR;
            struct PartLabel *slot = link->slot;
            int part = *(unsigned short *)(car + offset);
            struct PartLabel *options = *labels;

            if (part == 0) {
                slot->label = empty;
                if ((*defaults >> i) & 1)
                    slot->label = options[0].label;
            } else {
                int index = part_get_type(type, part, data);
                index++;
                slot->label = options[index].label;
            }
            types++;
            labels++;
            i++;
            link++;
        } while (i < count);
    }
}
