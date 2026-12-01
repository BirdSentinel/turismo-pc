#include "tune_setting.h"
extern int g_gtmain_slider_downforce_front_val;
extern int g_gtmain_slider_downforce_rear_val;
extern int g_gtmain_tune_car_record_ptr;

static void tune_write_downforce(void)
{
    *(char *)(*(int *)(char *)&g_gtmain_tune_car_record_ptr + 0x41) = (char)*(unsigned short *)&g_gtmain_slider_downforce_front_val;
    *(char *)(*(int *)(char *)&g_gtmain_tune_car_record_ptr + 0x4e) = (char)*(unsigned short *)&g_gtmain_slider_downforce_rear_val;
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtmain_jp_tune_spring_rate_title[];
extern char k_gtmain_jp_tune_ride_height_title[];
extern char k_gtmain_jp_tune_damper_title[];
extern char k_gtmain_jp_tune_camber_title[];
extern char g_tune_txt_80076480[];
extern char g_tune_txt_80076490[];
extern char g_gtmain_us_memcard_prompt_mismatch[];
extern char k_gtmain_jp_tune_gear_ratio_title[];
extern char k_gtmain_jp_tune_downforce_title[];
extern char k_gtmain_jp_desc_spring_rate[];
extern char k_gtmain_jp_desc_ride_height[];
extern char k_gtmain_jp_desc_damper[];
extern char k_gtmain_jp_desc_camber[];
extern char k_gtmain_jp_desc_stabilizer[];
extern char k_gtmain_jp_desc_brake_balance[];
extern char k_gtmain_jp_desc_turbo_boost[];
extern char k_gtmain_jp_desc_gear_ratio[];
extern char k_gtmain_jp_desc_downforce[];
#else
extern char g_gtmain_str_tune_change_parts_title[], g_tune_txt_80076760[];
extern char g_tune_txt_80076480[], g_tune_txt_80076490[];
#endif
typedef struct {
    char *label;
    short min, max, value, flags, offset, pad;
} SettingItem;
extern SettingItem g_gtmain_slider_spring_rate[];
extern SettingItem g_gtmain_slider_ride_height[];
extern SettingItem g_gtmain_slider_damper[];
extern SettingItem g_gtmain_slider_camber[];
struct DamperAdjustment;
extern struct DamperAdjustment g_gtmain_slider_stabilizer[2];
extern SettingItem g_gtmain_slider_brake_balance[];
extern SettingItem g_gtmain_slider_turbo_boost;
extern SettingItem g_gtmain_slider_gear_ratios[];
extern SettingItem g_gtmain_slider_downforce[];
void setting_load_spring_rate(void);
void setting_save_spring_rate(void);
void setting_load_ride_height(void);
void setting_save_ride_height(void);
void setting_load_damper(void);
void setting_save_damper(void);
void setting_load_camber(void);
void setting_save_camber(void);
void setting_load_stabilizer(void);
void setting_save_stabilizer(void);
void setting_load_brake_balance(void);
void setting_save_brake_balance(void);
void setting_load_turbo_boost(void);
void setting_save_turbo_boost(void);
void setting_load_gear_ratios(void);
void setting_save_gear_ratios(void);
void setting_load_downforce(void);
static void tune_write_downforce(void);

unsigned char k_gtmain_setup_suspension_slider_counts[8] = { 2, 2, 2, 2, 2, 2 };
unsigned char k_gtmain_setup_engine_slider_counts[4] = { 1, 8 };
unsigned char k_gtmain_setup_aero_slider_counts[4] = { 2 };
SettingItem *tune_suspension_settings[6] = { g_gtmain_slider_spring_rate, g_gtmain_slider_ride_height, g_gtmain_slider_damper, g_gtmain_slider_camber, (SettingItem *)g_gtmain_slider_stabilizer, g_gtmain_slider_brake_balance };
SettingItem *tune_engine_settings[2] = { &g_gtmain_slider_turbo_boost, g_gtmain_slider_gear_ratios };
SettingItem *tune_aero_settings[1] = { g_gtmain_slider_downforce };
struct {
    unsigned char count;
    unsigned char selected;
    SettingItem *items;
    unsigned char visible;
} tune_setting_selection = { 2, 0, g_gtmain_slider_spring_rate, 2 };
#if defined(VERSION_US) || defined(VERSION_EU)
char *k_gtmain_setup_suspension_titles[6] = { g_gtmain_str_tune_change_parts_title + 0x15, g_gtmain_str_tune_change_parts_title + 0x39, g_gtmain_str_tune_change_parts_title + 0x57,
                       g_gtmain_str_tune_change_parts_title + 0x73, g_tune_txt_80076480, g_tune_txt_80076490 };
char *k_gtmain_setup_engine_titles[2] = { g_tune_txt_80076490 + 0x2d, g_tune_txt_80076490 + 0x14 };
char *k_gtmain_setup_aero_titles[1] = { g_tune_txt_80076490 + 0x4b };
char *tune_suspension_details[6] = {
    g_tune_txt_80076760 + 0x1b, g_tune_txt_80076760 + 0x47, g_tune_txt_80076760 + 0x6c,
    g_tune_txt_80076760 + 0x97, g_tune_txt_80076760 + 0xb6, g_tune_txt_80076760 + 0xe4,
};
char *tune_engine_details[2] = { g_tune_txt_80076760 + 0x10e, g_tune_txt_80076760 + 0x133 };
char *tune_aero_details[1] = { g_tune_txt_80076760 + 0x153 };
#else
char *k_gtmain_setup_suspension_titles[6] = { k_gtmain_jp_tune_spring_rate_title, k_gtmain_jp_tune_ride_height_title, k_gtmain_jp_tune_damper_title, k_gtmain_jp_tune_camber_title, g_tune_txt_80076480, g_tune_txt_80076490 };
char *k_gtmain_setup_engine_titles[2] = { g_gtmain_us_memcard_prompt_mismatch, k_gtmain_jp_tune_gear_ratio_title };
char *k_gtmain_setup_aero_titles[1] = { k_gtmain_jp_tune_downforce_title };
char *tune_suspension_details[6] = { k_gtmain_jp_desc_spring_rate, k_gtmain_jp_desc_ride_height, k_gtmain_jp_desc_damper, k_gtmain_jp_desc_camber, k_gtmain_jp_desc_stabilizer, k_gtmain_jp_desc_brake_balance };
char *tune_engine_details[2] = { k_gtmain_jp_desc_turbo_boost, k_gtmain_jp_desc_gear_ratio };
char *tune_aero_details[1] = { k_gtmain_jp_desc_downforce };
#endif
unsigned char k_gtmain_setup_suspension_diagram_styles[8] = { 3, 3, 3, 34, 49, 19 };
unsigned char k_gtmain_setup_engine_diagram_styles[4] = { 64, 96 };
unsigned char k_gtmain_setup_aero_diagram_styles[4] = { 83 };
static struct TuneSettingCallbacks tune_setting_callbacks[9] = {
    { setting_load_spring_rate, setting_save_spring_rate },
    { setting_load_ride_height, setting_save_ride_height },
    { setting_load_damper, setting_save_damper },
    { setting_load_camber, setting_save_camber },
    { setting_load_stabilizer, setting_save_stabilizer },
    { setting_load_brake_balance, setting_save_brake_balance },
    { setting_load_turbo_boost, setting_save_turbo_boost },
    { setting_load_gear_ratios, setting_save_gear_ratios },
    { setting_load_downforce, tune_write_downforce },
};
asm("\t.globl k_gtmain_setup_suspension_read_cbs\nk_gtmain_setup_suspension_read_cbs = tune_setting_callbacks\n");
asm("\t.globl k_gtmain_setup_suspension_write_cbs\nk_gtmain_setup_suspension_write_cbs = tune_setting_callbacks + 4\n");
asm("\t.globl k_gtmain_setup_engine_read_cbs\nk_gtmain_setup_engine_read_cbs = tune_setting_callbacks + 48\n");
asm("\t.globl k_gtmain_setup_engine_write_cbs\nk_gtmain_setup_engine_write_cbs = tune_setting_callbacks + 52\n");
asm("\t.globl k_gtmain_setup_aero_read_cb\nk_gtmain_setup_aero_read_cb = tune_setting_callbacks + 64\n");
asm("\t.globl k_gtmain_setup_aero_write_cb\nk_gtmain_setup_aero_write_cb = tune_setting_callbacks + 68\n");
asm("\t.globl g_gtmain_active_slider_menu\ng_gtmain_active_slider_menu = tune_setting_selection\n");
asm("\t.globl g_gtmain_active_slider_selected_idx\ng_gtmain_active_slider_selected_idx = tune_setting_selection + 1\n");
asm("\t.globl g_gtmain_active_slider_items_ptr\ng_gtmain_active_slider_items_ptr = tune_setting_selection + 4\n");
asm("\t.globl k_gtmain_setup_suspension_slider_ptrs\nk_gtmain_setup_suspension_slider_ptrs = tune_suspension_settings\n");
asm("\t.globl k_gtmain_setup_engine_slider_ptrs\nk_gtmain_setup_engine_slider_ptrs = tune_engine_settings\n");
asm("\t.globl k_gtmain_setup_aero_slider_ptrs\nk_gtmain_setup_aero_slider_ptrs = tune_aero_settings\n");
asm("\t.globl k_gtmain_setup_suspension_descs\nk_gtmain_setup_suspension_descs = tune_suspension_details\n");
asm("\t.globl k_gtmain_setup_engine_descs\nk_gtmain_setup_engine_descs = tune_engine_details\n");
asm("\t.globl k_gtmain_setup_aero_descs\nk_gtmain_setup_aero_descs = tune_aero_details\n");

#ifdef VERSION_US
asm("\t.globl k_gtmain_us_tune_susp_counts\nk_gtmain_us_tune_susp_counts = k_gtmain_setup_suspension_slider_counts\n"
    "\t.globl k_gtmain_us_tune_eng_counts\nk_gtmain_us_tune_eng_counts = k_gtmain_setup_engine_slider_counts\n"
    "\t.globl k_gtmain_us_tune_aero_counts\nk_gtmain_us_tune_aero_counts = k_gtmain_setup_aero_slider_counts\n"
    "\t.globl g_gtmain_us_tune_susp_settings\ng_gtmain_us_tune_susp_settings = tune_suspension_settings\n"
    "\t.globl g_gtmain_us_tune_eng_settings\ng_gtmain_us_tune_eng_settings = tune_engine_settings\n"
    "\t.globl g_gtmain_us_tune_aero_settings\ng_gtmain_us_tune_aero_settings = tune_aero_settings\n"
    "\t.globl g_gtmain_us_tune_selection_state\ng_gtmain_us_tune_selection_state = tune_setting_selection\n"
    "\t.globl g_gtmain_us_tune_susp_titles\ng_gtmain_us_tune_susp_titles = k_gtmain_setup_suspension_titles\n"
    "\t.globl g_gtmain_championship_bonus_str\ng_gtmain_championship_bonus_str = k_gtmain_setup_engine_titles\n"
    "\t.globl g_gtmain_us_tune_aero_titles\ng_gtmain_us_tune_aero_titles = k_gtmain_setup_aero_titles\n"
    "\t.globl g_gtmain_us_tune_susp_descs\ng_gtmain_us_tune_susp_descs = tune_suspension_details\n"
    "\t.globl g_gtmain_us_tune_eng_descs\ng_gtmain_us_tune_eng_descs = tune_engine_details\n"
    "\t.globl g_gtmain_us_tune_aero_descs\ng_gtmain_us_tune_aero_descs = tune_aero_details\n"
    "\t.globl k_gtmain_us_tune_susp_styles\nk_gtmain_us_tune_susp_styles = k_gtmain_setup_suspension_diagram_styles\n"
    "\t.globl k_gtmain_us_tune_eng_styles\nk_gtmain_us_tune_eng_styles = k_gtmain_setup_engine_diagram_styles\n"
    "\t.globl g_gtmain_max_speed_challenge_str\ng_gtmain_max_speed_challenge_str = k_gtmain_setup_aero_diagram_styles\n");
#endif
