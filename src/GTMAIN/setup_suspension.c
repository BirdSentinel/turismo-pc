extern unsigned char g_gtmain_setup_suspension_items[];
extern unsigned char k_gtmain_car_part_slot_offsets[];
extern short g_gtmain_tune_active_part_id;
extern char g_gtmain_tune_car_spec_ptr[];
extern int g_gtmain_tune_car_record_ptr;
extern char g_gtmain_car_param_db_buf[];
int car_db_section_ptr();
int setup_value_to_level();
int part_stage();

#if defined(VERSION_US) || defined(VERSION_EU)
#define TAIL 42
#define RECSIZE 72
#else
#define TAIL 46
#define RECSIZE 76
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
struct TuneSpriteEntry {
    int f0, f4, f8, fc;
};
extern struct TuneSpriteEntry g_gtmain_tuning_digit_and_cursor_sprites[];
unsigned char tune_page_order[12] = { 0, 1, 0x20, 2, 3, 0x20, 4, 5, 0x20 };
struct TuneViewportCursor {
    unsigned char count, rows, column, phase;
    unsigned char *order;
    void *tiles;
    int step;
    int selection;
} tune_viewport_cursor = { 3, 3, 0, 0, tune_page_order, &g_gtmain_tuning_digit_and_cursor_sprites[11], 0x20, 0 };
asm("\t.globl g_gtmain_setup_category_cursor\ng_gtmain_setup_category_cursor = tune_viewport_cursor\n"
    "\t.globl g_gtmain_setup_selected_category\ng_gtmain_setup_selected_category = tune_viewport_cursor + 13\n");
#ifdef VERSION_US
asm("\t.globl g_gtmain_us_tune_category_cursor\ng_gtmain_us_tune_category_cursor = tune_viewport_cursor\n"
    "\t.globl g_gtmain_us_tune_category_index\ng_gtmain_us_tune_category_index = tune_viewport_cursor + 13\n");
#else
asm("\t.globl g_gtmain_eu_tune_category_cursor\ng_gtmain_eu_tune_category_cursor = tune_viewport_cursor\n");
#endif
#endif

struct SetupRec {
    char *name;
    short f4;
    short f6;
    unsigned char f8;
    unsigned char f9;
};
extern struct SetupRec g_gtmain_setup_suspension_rows[];
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_tune_txt_80076F70[];
#define SETUP_CAMBER      (g_tune_txt_80076F70 + 0x60)
#define SETUP_RIDE_HEIGHT (g_tune_txt_80076F70 + 0x6d)
#define SETUP_SPRING_RATE (g_tune_txt_80076F70 + 0x7e)
#define SETUP_DAMPER      (g_tune_txt_80076F70 + 0x8d)
#define SETUP_STABILIZER  (g_tune_txt_80076F70 + 0x9c)
#define SETUP_FINAL_ITEM  (g_tune_txt_80076F70 + 0xa8)
#else
extern char k_gtmain_tune_str_spring_rate[];
extern char k_gtmain_tune_str_ride_height[];
extern char k_gtmain_tune_str_damper[];
extern char k_gtmain_tune_str_stabilizer[];
extern char k_gtmain_tune_str_camber[];
extern char k_gtmain_tune_str_brake[];
#define SETUP_CAMBER      k_gtmain_tune_str_spring_rate
#define SETUP_RIDE_HEIGHT k_gtmain_tune_str_ride_height
#define SETUP_SPRING_RATE k_gtmain_tune_str_damper
#define SETUP_DAMPER      k_gtmain_tune_str_stabilizer
#define SETUP_STABILIZER  k_gtmain_tune_str_camber
#define SETUP_FINAL_ITEM  k_gtmain_tune_str_brake
#endif

struct SetupRec g_gtmain_setup_suspension_rows[6] = {
    { SETUP_CAMBER, 0, 0, 1, 1 },
    { SETUP_RIDE_HEIGHT, 0, 0, 0, 2 },
    { SETUP_SPRING_RATE, 0, 0, 0, 5 },
    { SETUP_STABILIZER, 1, 0, 1, 3 },
    { SETUP_DAMPER, 0, 0, 0, 5 },
    { SETUP_FINAL_ITEM, 0, 0, 0, 5 },
};

struct SetupItem {
    unsigned char flags;
    struct SetupRec *entry;
};
struct SetupItem setup_select_items[6] = {
    { 0, &g_gtmain_setup_suspension_rows[0] }, { 0, &g_gtmain_setup_suspension_rows[1] }, { 0, &g_gtmain_setup_suspension_rows[2] },
    { 0, &g_gtmain_setup_suspension_rows[3] }, { 0, &g_gtmain_setup_suspension_rows[4] }, { 0x20, &g_gtmain_setup_suspension_rows[5] },
};
asm("\t.globl g_gtmain_setup_suspension_items\ng_gtmain_setup_suspension_items = setup_select_items\n");
#if defined(VERSION_US) || defined(VERSION_EU)
asm("\t.globl g_gtmain_west_setup_stab_flags\ng_gtmain_west_setup_stab_flags = setup_select_items + 32\n"
    "\t.globl g_gtmain_setup_brake_item\ng_gtmain_setup_brake_item = setup_select_items + 40\n");
#endif

int setup_load_suspension(void)
{
    unsigned char *p;
    unsigned char *rec;
    unsigned char **q;
    unsigned char *s;
    int n;
    int a;
    int b;
    int c;

    p = g_gtmain_setup_suspension_items;
    p[0] |= 0x20;
    p[8] |= 0x20;
    p[16] |= 0x20;
    p[24] |= 0x20;
    n = *(unsigned short *)(g_gtmain_tune_car_record_ptr + (k_gtmain_car_part_slot_offsets - 15)[g_gtmain_tune_active_part_id]);
    a = 0;
    b = 0;
    if (n > 0) {
        rec = (unsigned char *)(n * RECSIZE + car_db_section_ptr(0x21));
        q = (unsigned char **)g_gtmain_tune_car_spec_ptr;
        a = setup_value_to_level(rec[-TAIL], rec[-TAIL + 1], (*q)[0x73], rec[-TAIL + 8]) + 1;
        b = setup_value_to_level(rec[-TAIL + 15], rec[-TAIL + 16], (*q)[0x7f], rec[-TAIL + 23]) + 1;
        switch (part_stage(0x21, n, g_gtmain_car_param_db_buf)) {
        case 2:
            p[0] &= 0x1f;
        case 1:
            g_gtmain_setup_suspension_items[8] &= 0x1f;
        case 0:
            g_gtmain_setup_suspension_items[16] &= 0x1f;
            g_gtmain_setup_suspension_items[24] &= 0x1f;
            break;
        }
    }
    s = *(unsigned char **)g_gtmain_tune_car_spec_ptr;
    g_gtmain_setup_suspension_rows[0].f4 = s[0x6e];
    g_gtmain_setup_suspension_rows[0].f6 = s[0x7a];
    g_gtmain_setup_suspension_rows[1].f4 = s[0x116];
    g_gtmain_setup_suspension_rows[1].f6 = s[0x117];
    g_gtmain_setup_suspension_rows[3].f4 = s[0x6c];
    c = s[0x6d];
    g_gtmain_setup_suspension_rows[2].f4 = a;
    g_gtmain_setup_suspension_rows[2].f6 = b;
    g_gtmain_setup_suspension_rows[3].f6 = c;
    return 0;
}

#if defined(VERSION_US) || defined(VERSION_EU)
asm("\t.globl g_gtmain_west_setup_stab_front\ng_gtmain_west_setup_stab_front = g_gtmain_setup_suspension_rows + 52\n"
    "\t.globl g_gtmain_west_setup_stab_rear\ng_gtmain_west_setup_stab_rear = g_gtmain_setup_suspension_rows + 54\n");
#else
asm("\t.globl g_gtmain_setup_stabilizer_front\ng_gtmain_setup_stabilizer_front = g_gtmain_setup_suspension_rows + 52\n"
    "\t.globl g_gtmain_setup_stabilizer_rear\ng_gtmain_setup_stabilizer_rear = g_gtmain_setup_suspension_rows + 54\n"
    "\t.globl g_gtmain_setup_stabilizer_item\ng_gtmain_setup_stabilizer_item = setup_select_items + 32\n"
    "\t.globl g_gtmain_setup_brake_item\ng_gtmain_setup_brake_item = setup_select_items + 40\n");
#endif
asm("\t.globl g_gtmain_setup_brake_front\ng_gtmain_setup_brake_front = g_gtmain_setup_suspension_rows + 64\n"
    "\t.globl g_gtmain_setup_brake_rear\ng_gtmain_setup_brake_rear = g_gtmain_setup_suspension_rows + 66\n");

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtmain_jp_help_spring_rate[];
extern char k_gtmain_jp_help_ride_height[];
extern char k_gtmain_jp_help_damper[];
extern char k_gtmain_jp_help_camber[];
extern char k_gtmain_jp_help_stabilizer[];
extern char k_gtmain_jp_help_brake_balance[];
extern char k_gtmain_tune_str_turbo_boost[];
extern char k_gtmain_tune_str_gear_ratio[];
extern char k_gtmain_tune_str_front[];
extern char k_gtmain_tune_str_rear[];
extern char k_gtmain_empty_label_str[];
extern char k_gtmain_tune_str_down_force[];
extern char k_gtmain_jp_help_turbo_boost[];
extern char k_gtmain_jp_help_gear_ratio[];
extern char k_gtmain_jp_help_downforce[];
extern char k_gtmain_tune_str_aerodynamics[];
extern char g_jp_str_80092F50[];
extern char g_jp_str_80092F54[];
extern char g_jp_str_80092F58[];
extern char g_jp_str_80092F5C[];
extern char g_jp_str_80092F60[];
extern char g_jp_str_80092F64[];
extern char g_jp_str_80092F68[];
extern char g_jp_str_80092F6C[];
extern char g_tune_txt_80076F70[], g_tune_txt_80076F7C[];

struct SetupPage {
    int count;
    void *items;
    char *title, *front, *rear;
    unsigned int layout;
};
struct SetupPage setup_suspension_page = {
    6, setup_select_items, g_tune_txt_80076F70, k_gtmain_tune_str_front, k_gtmain_tune_str_rear, 0xfce48406,
};
char *setup_suspension_help[6] = {
    k_gtmain_jp_help_spring_rate, k_gtmain_jp_help_ride_height, k_gtmain_jp_help_damper, k_gtmain_jp_help_camber, k_gtmain_jp_help_stabilizer, k_gtmain_jp_help_brake_balance,
};

struct SetupChoices {
    char *label;
    short value;
    unsigned char pad;
    unsigned char count;
};
struct SetupChoices setup_boost = { k_gtmain_tune_str_turbo_boost, 0, 0, 5 };
char *setup_ratio_labels[7] = {
    g_jp_str_80092F50, g_jp_str_80092F54, g_jp_str_80092F58, g_jp_str_80092F5C,
    g_jp_str_80092F60, g_jp_str_80092F64, g_jp_str_80092F68,
};
struct SetupRatios {
    char *label;
    unsigned char count;
    char *choices[8];
    short values[8];
};
struct SetupRatios setup_ratios = {
    k_gtmain_tune_str_gear_ratio, 7,
    { g_jp_str_80092F50, g_jp_str_80092F54, g_jp_str_80092F58, g_jp_str_80092F5C,
      g_jp_str_80092F60, g_jp_str_80092F64, g_jp_str_80092F68, g_jp_str_80092F6C },
    { 0 },
};
struct SetupChoice {
    unsigned char kind;
    void *data;
};
struct SetupChoice setup_engine_items[2] = { { 1, &setup_boost }, { 2, &setup_ratios } };
struct SetupPage setup_engine_page = {
    2, setup_engine_items, g_tune_txt_80076F7C, k_gtmain_empty_label_str, k_gtmain_empty_label_str, 0x006cfc02,
};
char *setup_engine_help[2] = { k_gtmain_jp_help_turbo_boost, k_gtmain_jp_help_gear_ratio };
char *setup_aero_label = k_gtmain_tune_str_down_force;
asm("\t.globl g_gtmain_setup_boost_value\ng_gtmain_setup_boost_value = setup_boost + 4\n");
#endif

#if !defined(VERSION_US) && !defined(VERSION_EU)
asm("\t.globl g_gtmain_setup_suspension_page\ng_gtmain_setup_suspension_page = setup_suspension_page\n");
asm("\t.globl g_gtmain_setup_gear_ratio_labels\ng_gtmain_setup_gear_ratio_labels = setup_ratio_labels\n");
asm("\t.globl g_gtmain_setup_gear_ratios_state\ng_gtmain_setup_gear_ratios_state = setup_ratios\n");
asm("\t.globl g_gtmain_setup_engine_items\ng_gtmain_setup_engine_items = setup_engine_items\n");
asm("\t.globl g_gtmain_setup_engine_page\ng_gtmain_setup_engine_page = setup_engine_page\n");
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_tune_txt_80076F7C[], g_tune_empty[];
extern char g_gtmain_str_setup_front[], g_gtmain_str_setup_rear[];
extern char g_tune_txt_800766D0[];
extern char g_gtmain_str_ordinal_1st_base[], g_gear_label_1[], g_gear_label_2[], g_gear_label_3[];
extern char g_gear_label_4[], g_gear_label_5[], g_gear_label_6[];

struct SetupPage {
    int count;
    void *items;
    char *title, *front, *rear;
    unsigned int layout;
};
struct SetupPage setup_suspension_page = {
    6, setup_select_items, g_tune_txt_80076F70, g_gtmain_str_setup_front, g_gtmain_str_setup_rear, 0xfce48406,
};
char *setup_suspension_help[6] = {
    g_tune_txt_800766D0 - 0xee, g_tune_txt_800766D0 - 0xd5,
    g_tune_txt_800766D0 - 0xc0, g_tune_txt_800766D0 - 0x90,
    g_tune_txt_800766D0 - 0xa9, g_tune_txt_800766D0 - 0x7b,
};
struct SetupChoices {
    char *label;
    short value;
    unsigned char selected;
    unsigned char count;
};
struct SetupChoices setup_boost = { g_tune_txt_80076F70 + 0xb0, 0, 0, 5 };
char *setup_ratio_labels[7] = {
    g_gtmain_str_ordinal_1st_base, g_gear_label_1, g_gear_label_2, g_gear_label_3,
    g_gear_label_4, g_gear_label_5, g_gear_label_6,
};
struct SetupRatios {
    char *label;
    unsigned char count;
    char *choices[8];
    short values[8];
};
struct SetupRatios setup_ratios = {
    g_tune_txt_80076F70 + 0xbf, 7,
    { g_gtmain_str_ordinal_1st_base, g_gear_label_1, g_gear_label_2, g_gear_label_3,
      g_gear_label_4, g_gear_label_5, g_gear_label_6, g_gear_label_6 + 4 },
    { 0 },
};
struct SetupChoice {
    unsigned char kind;
    void *data;
};
struct SetupChoice setup_engine_items[2] = { { 1, &setup_boost }, { 2, &setup_ratios } };
struct SetupPage setup_engine_page = {
    2, setup_engine_items, g_tune_txt_80076F7C, g_tune_empty, g_tune_empty, 0x006cfc02,
};
char *setup_engine_help[2] = { g_tune_txt_800766D0 - 0x5f, g_tune_txt_800766D0 - 0x41 };
char *setup_aero_label = g_tune_txt_80076F70 + 0xd1;
asm("\t.globl g_gtmain_setup_boost_value\ng_gtmain_setup_boost_value = setup_boost + 4\n"
    "\t.globl g_gtmain_setup_gear_ratio_labels\ng_gtmain_setup_gear_ratio_labels = setup_ratio_labels\n"
    "\t.globl g_gtmain_setup_gear_ratios_state\ng_gtmain_setup_gear_ratios_state = setup_ratios\n"
    "\t.globl g_gtmain_setup_engine_items\ng_gtmain_setup_engine_items = setup_engine_items\n");
#endif
