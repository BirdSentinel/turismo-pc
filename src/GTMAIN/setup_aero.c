asm("\t.extern\tk_gtmain_car_part_slot_offsets, 24\n");
extern short g_gtmain_setup_downforce_front;
extern short g_gtmain_setup_downforce_rear;
extern unsigned char g_gtmain_setup_aero_items;
extern unsigned char k_gtmain_car_part_slot_offsets[];
extern int g_gtmain_tune_active_part_id;
extern char g_gtmain_tune_car_spec_ptr[];
extern int g_gtmain_tune_car_record_ptr;

static short g_gtmain_setup_downforce_front = 0;
static short g_gtmain_setup_downforce_rear = 0;

int setup_load_aero(void)
{
    unsigned char *p; /* kept: the plain form compiles differently; cause not established */

    if (*(unsigned short *)(g_gtmain_tune_car_record_ptr + (k_gtmain_car_part_slot_offsets - 15)[*(short *)&g_gtmain_tune_active_part_id]) != 0) {
        p = &g_gtmain_setup_aero_items;
        *p &= 0x1f;
    } else {
        p = &g_gtmain_setup_aero_items;
        *p |= 0x20;
    }
    g_gtmain_setup_downforce_front = (*(unsigned char **)g_gtmain_tune_car_spec_ptr)[0x88];
    g_gtmain_setup_downforce_rear = (*(unsigned char **)g_gtmain_tune_car_spec_ptr)[0x89];
    return 4;
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtmain_tune_str_aerodynamics[], k_gtmain_tune_str_front[], k_gtmain_tune_str_rear[], k_gtmain_jp_help_downforce[];
extern char *setup_aero_label;
extern char *setup_suspension_help[6], *setup_engine_help[2];

int setup_aero_count = 2;
struct {
    unsigned char flags;
    void *data;
} setup_aero_items[1] = { { 0, &setup_aero_label } };
struct SetupPage {
    int count;
    void *items;
    char *title, *front, *rear;
    unsigned int layout;
} setup_aero_page = {
    1, setup_aero_items, k_gtmain_tune_str_aerodynamics, k_gtmain_tune_str_front, k_gtmain_tune_str_rear, 0xfc6c2401,
};
char *setup_aero_help[1] = { k_gtmain_jp_help_downforce };
void *setup_help_pages[3] = { setup_suspension_help, setup_engine_help, setup_aero_help };
asm("\t.globl g_gtmain_setup_aero_items\ng_gtmain_setup_aero_items = setup_aero_items\n");
#endif

#if !defined(VERSION_US) && !defined(VERSION_EU)
asm("\t.globl g_gtmain_setup_aero_page\ng_gtmain_setup_aero_page = setup_aero_page\n");
asm("\t.globl k_gtmain_setup_page_help_tables\nk_gtmain_setup_page_help_tables = setup_help_pages\n");
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_tune_txt_80076F70[], g_tune_txt_800766D0[], g_gtmain_str_setup_front[], g_gtmain_str_setup_rear[];
extern char *setup_aero_label;
extern char *setup_suspension_help[6], *setup_engine_help[2];
int setup_aero_count = 2;
struct {
    unsigned char flags;
    void *data;
} setup_aero_items[1] = { { 0, &setup_aero_label } };
struct SetupPage {
    int count;
    void *items;
    char *title, *front, *rear;
    unsigned int layout;
} setup_aero_page = {
    1, setup_aero_items, g_tune_txt_80076F70 + 0x13, g_gtmain_str_setup_front, g_gtmain_str_setup_rear, 0xfc6c2401,
};
char *setup_aero_help[1] = { g_tune_txt_800766D0 - 0x24 };
void *setup_help_pages[3] = { setup_suspension_help, setup_engine_help, setup_aero_help };
asm("\t.globl g_gtmain_setup_aero_items\ng_gtmain_setup_aero_items = setup_aero_items\n"
#ifdef VERSION_US
    "\t.globl g_gtmain_us_setup_help_pages\ng_gtmain_us_setup_help_pages = setup_help_pages\n"
#else
    "\t.globl g_gtmain_eu_setup_help_pages\ng_gtmain_eu_setup_help_pages = setup_help_pages\n"
#endif
);
#endif
