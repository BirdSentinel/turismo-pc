#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtos_mc_op_ctx[];
#ifdef VERSION_US
const char k_gtos_mc_prompt_empty_hdr_us[8] = "";
extern char g_gtos_loc_str_mc_slot1_us[];
extern char g_gtos_loc_str_mc_slot2_us[];
extern char g_gtos_loc_str_mc_slot_change_us[];
extern char g_gtos_loc_str_mc_exit_us[];
extern char g_gtos_loc_str_mc_yes_us[];
extern char g_gtos_loc_str_mc_no_us[];
extern char g_gtos_loc_str_mc_slot1_help_us[];
extern char g_gtos_us_mc_slot2_desc_str[];
extern char g_gtos_us_mc_choose_other_slot_str[];
extern char g_gtos_us_mc_format_choice_str[];
extern char g_gtos_us_mc_save_again_choice_str[];
extern char g_gtos_us_mc_cancel_choice_str[];
extern char g_gtos_us_mc_load_choice_str[];
extern char g_gtos_us_mc_load_again_choice_str[];
extern char k_gtmain_eu_mc_overwrite_txt[];
extern char g_gtos_us_mc_try_again_choice_str[];
extern char g_gtos_us_mc_overwrite_choice_str[];
extern char k_gtmain_mc_save_game_label[];
extern int g_gtmain_mc_slot_change_active;
void mc_screen_update(void);
void mc_screen_draw(void);
void mc_screen_enter_us(void);

void *g_gtos_mc_screen_title_ptr[5] = {
    k_gtmain_mc_save_game_label, (void *)mc_screen_update, (void *)mc_screen_draw, (void *)mc_screen_enter_us, (void *)mc_screen_enter_us
};
int g_gtos_mc_screen_mode_id = 5;
void *g_gtos_mc_slot_choices_us[4] = { k_gtos_mc_prompt_empty_hdr_us, g_gtos_loc_str_mc_slot1_us, g_gtos_loc_str_mc_slot2_us, 0 };
static void *g_gtos_mc_slot_help_us[2] = { g_gtos_loc_str_mc_slot1_help_us, g_gtos_us_mc_slot2_desc_str };
void *g_gtos_mc_slot_change_choices_us[4] = { k_gtos_mc_prompt_empty_hdr_us, g_gtos_loc_str_mc_slot_change_us, g_gtos_loc_str_mc_exit_us, 0 };
static void *g_gtos_mc_slot_change_cancel_help_us[2] = { g_gtos_us_mc_choose_other_slot_str, g_gtos_us_mc_cancel_choice_str };
void *g_gtos_mc_overwrite_choices_us[4] = { k_gtos_mc_prompt_empty_hdr_us, g_gtos_loc_str_mc_yes_us, g_gtos_loc_str_mc_slot_change_us, 0 };
static void *g_gtos_mc_overwrite_help_us[2] = { g_gtos_us_mc_overwrite_choice_str, g_gtos_us_mc_choose_other_slot_str };
static void *g_gtos_mc_slot_change_end_help_us[2] = { g_gtos_us_mc_choose_other_slot_str, g_gtos_us_mc_load_again_choice_str + 95 };
static void *g_gtos_mc_resave_help_us[2] = { g_gtos_us_mc_save_again_choice_str, g_gtos_us_mc_choose_other_slot_str };
static void *g_gtos_mc_load_help_us[2] = { g_gtos_us_mc_load_choice_str, g_gtos_us_mc_choose_other_slot_str };
void *g_gtos_mc_confirm_yesno_choices_us[4] = { k_gtos_mc_prompt_empty_hdr_us, g_gtos_loc_str_mc_yes_us, g_gtos_loc_str_mc_no_us, 0 };
static void *g_gtos_mc_format_help_us[2] = { g_gtos_us_mc_format_choice_str, g_gtos_us_mc_choose_other_slot_str };
static void *g_gtos_mc_reload_help_us[2] = { g_gtos_us_mc_load_again_choice_str, g_gtos_us_mc_choose_other_slot_str };
static void *g_gtos_mc_retry_help_us[2] = { g_gtos_us_mc_try_again_choice_str, g_gtos_us_mc_choose_other_slot_str };
asm("\t.globl\tg_gtmain_mc_dialog_choices_0\ng_gtmain_mc_dialog_choices_0 = g_gtos_mc_slot_choices_us\n"
    "\t.globl\tg_gtmain_mc_dialog_choices_1\ng_gtmain_mc_dialog_choices_1 = g_gtos_mc_slot_change_choices_us\n"
    "\t.globl\tg_gtmain_mc_dialog_choices_2\ng_gtmain_mc_dialog_choices_2 = g_gtos_mc_overwrite_choices_us\n"
    "\t.globl\tg_gtmain_mc_dialog_choices_3\ng_gtmain_mc_dialog_choices_3 = g_gtos_mc_confirm_yesno_choices_us\n");

void setting_load_list_build_us(int);
void setting_save_list_build_us(char *);
#define MENU_0 g_gtos_mc_slot_choices_us
#define MSG_0 g_gtos_mc_slot_help_us
#define MENU_1 g_gtos_mc_slot_change_choices_us
#define MSG_1 g_gtos_mc_slot_change_cancel_help_us
#define MENU_2 g_gtos_mc_overwrite_choices_us
#define MSG_2 g_gtos_mc_overwrite_help_us
#define MSG_3 g_gtos_mc_slot_change_end_help_us
#define MSG_4 g_gtos_mc_resave_help_us
#define MSG_5 g_gtos_mc_load_help_us
#define MENU_3 g_gtos_mc_confirm_yesno_choices_us
#define MSG_6 g_gtos_mc_format_help_us
#define MSG_7 g_gtos_mc_reload_help_us
#define MSG_8 g_gtos_mc_retry_help_us
#define FLAG_MC g_gtmain_mc_slot_change_active
#define INIT_LIST_A setting_load_list_build_us
#define INIT_LIST_B setting_save_list_build_us
#else
const char k_gtos_mc_prompt_empty_hdr_eu[8] = "";
extern char k_gtmain_mc_save_game_label[];
void mc_screen_update(void);
void mc_screen_draw(void);
void mc_screen_enter_us(void);
extern char g_gtos_eu_mc_slot1_choice_str[];
extern char g_gtos_eu_mc_slot2_choice_str[];
extern char g_gtos_eu_mc_change_slot_choice_str[];
extern char g_gtos_eu_mc_exit_choice_str[];
extern char g_gtos_eu_mc_yes_choice_str[];
extern char g_gtos_eu_mc_no_choice_str[];
extern char g_gtos_eu_mc_slot1_desc_str[];
extern char g_gtos_eu_mc_slot2_desc_str[];
extern char g_gtos_eu_mc_choose_other_slot_str[];
extern char g_gtos_eu_mc_format_choice_str[];
extern char g_gtos_eu_mc_save_again_choice_str[];
extern char g_gtos_eu_mc_cancel_choice_str[];
extern char g_gtos_eu_mc_load_choice_str[];
extern char g_gtos_eu_mc_load_again_choice_str[];
extern char g_gtos_eu_mc_complete_choice_str[];
extern char g_gtos_eu_mc_try_again_choice_str[];
extern char g_gtos_eu_mc_overwrite_choice_str[];
extern int g_gtos_mc_dirty_flag_eu;

void *g_gtos_mc_screen_title_ptr[5] = {
    k_gtmain_mc_save_game_label, (void *)mc_screen_update, (void *)mc_screen_draw, (void *)mc_screen_enter_us, (void *)mc_screen_enter_us
};
int g_gtos_mc_screen_mode_id = 5;
void *g_gtos_mc_slot_choices_eu[4] = { (void *)k_gtos_mc_prompt_empty_hdr_eu, g_gtos_eu_mc_slot1_choice_str, g_gtos_eu_mc_slot2_choice_str, 0 };
static void *g_gtos_mc_slot_help_eu[2] = { g_gtos_eu_mc_slot1_desc_str, g_gtos_eu_mc_slot2_desc_str };
void *g_gtos_mc_slot_change_choices_eu[4] = { (void *)k_gtos_mc_prompt_empty_hdr_eu, g_gtos_eu_mc_change_slot_choice_str, g_gtos_eu_mc_exit_choice_str, 0 };
static void *g_gtos_mc_slot_change_cancel_help_eu[2] = { g_gtos_eu_mc_choose_other_slot_str, g_gtos_eu_mc_cancel_choice_str };
void *g_gtos_mc_overwrite_choices_eu[4] = { (void *)k_gtos_mc_prompt_empty_hdr_eu, g_gtos_eu_mc_yes_choice_str, g_gtos_eu_mc_change_slot_choice_str, 0 };
static void *g_gtos_mc_overwrite_help_eu[2] = { g_gtos_eu_mc_overwrite_choice_str, g_gtos_eu_mc_choose_other_slot_str };
static void *g_gtos_mc_slot_change_end_help_eu[2] = { g_gtos_eu_mc_choose_other_slot_str, g_gtos_eu_mc_complete_choice_str };
static void *g_gtos_mc_resave_help_eu[2] = { g_gtos_eu_mc_save_again_choice_str, g_gtos_eu_mc_choose_other_slot_str };
static void *g_gtos_mc_load_help_eu[2] = { g_gtos_eu_mc_load_choice_str, g_gtos_eu_mc_choose_other_slot_str };
void *g_gtos_mc_confirm_yesno_choices_eu[4] = { (void *)k_gtos_mc_prompt_empty_hdr_eu, g_gtos_eu_mc_yes_choice_str, g_gtos_eu_mc_no_choice_str, 0 };
static void *g_gtos_mc_format_help_eu[2] = { g_gtos_eu_mc_format_choice_str, g_gtos_eu_mc_choose_other_slot_str };
static void *g_gtos_mc_reload_help_eu[2] = { g_gtos_eu_mc_load_again_choice_str, g_gtos_eu_mc_choose_other_slot_str };
static void *g_gtos_mc_retry_help_eu[2] = { g_gtos_eu_mc_try_again_choice_str, g_gtos_eu_mc_choose_other_slot_str };
asm("\t.globl\tg_gtmain_mc_dialog_choices_0\ng_gtmain_mc_dialog_choices_0 = g_gtos_mc_slot_choices_eu\n"
    "\t.globl\tg_gtmain_mc_dialog_choices_1\ng_gtmain_mc_dialog_choices_1 = g_gtos_mc_slot_change_choices_eu\n"
    "\t.globl\tg_gtmain_mc_dialog_choices_2\ng_gtmain_mc_dialog_choices_2 = g_gtos_mc_overwrite_choices_eu\n"
    "\t.globl\tg_gtmain_mc_dialog_choices_3\ng_gtmain_mc_dialog_choices_3 = g_gtos_mc_confirm_yesno_choices_eu\n");

void setting_load_list_build_eu(int);
void setting_save_list_build_eu(char *);
#define MENU_0 g_gtos_mc_slot_choices_eu
#define MSG_0 g_gtos_mc_slot_help_eu
#define MENU_1 g_gtos_mc_slot_change_choices_eu
#define MSG_1 g_gtos_mc_slot_change_cancel_help_eu
#define MENU_2 g_gtos_mc_overwrite_choices_eu
#define MSG_2 g_gtos_mc_overwrite_help_eu
#define MSG_3 g_gtos_mc_slot_change_end_help_eu
#define MSG_4 g_gtos_mc_resave_help_eu
#define MSG_5 g_gtos_mc_load_help_eu
#define MENU_3 g_gtos_mc_confirm_yesno_choices_eu
#define MSG_6 g_gtos_mc_format_help_eu
#define MSG_7 g_gtos_mc_reload_help_eu
#define MSG_8 g_gtos_mc_retry_help_eu
#define FLAG_MC g_gtos_mc_dirty_flag_eu
#define INIT_LIST_A setting_load_list_build_eu
#define INIT_LIST_B setting_save_list_build_eu
#endif

extern unsigned short g_mc_port_state;
void menu_play_sfx(int);
void choice_open_first_gtos(int);
void choice_open_second_gtos(int);
void setting_name_open(char *, int);
int replay_list_build(char *, int, int, int, int, int);
void replay_blocks_init(char *, int);
void replay_name_open(void);
int mc_io_poll(void);

void mc_set_state(int state)
{
    char *mc = g_gtos_mc_op_ctx;

    g_gtos_mc_op_ctx[1188] = state;
    switch (state) {
    case 0:
        choice_open_first_gtos((int)MENU_0);
        *(int *)(mc + 1192) = (int)MSG_0;
        break;
    case 1:
        mc[1189] = 8;
        mc[1191] = 0;
        break;
    case 4:
        menu_play_sfx(6);
        choice_open_first_gtos((int)MENU_1);
        *(int *)(mc + 1192) = (int)MSG_1;
    case 3:
        menu_play_sfx(6);
        choice_open_first_gtos((int)MENU_1);
        *(int *)(mc + 1192) = (int)MSG_1;
        break;
    case 2:
        choice_open_first_gtos((int)MENU_1);
        *(int *)(mc + 1192) = (int)MSG_1;
        break;
    case 5:
        choice_open_second_gtos((int)MENU_3);
        *(int *)(mc + 1192) = (int)MSG_6;
        break;
    case 6:
        choice_open_first_gtos((int)MENU_1);
        *(int *)(mc + 1192) = (int)MSG_1;
        break;
    case 9:
        menu_play_sfx(6);
        choice_open_first_gtos((int)MENU_1);
        *(int *)(mc + 1192) = (int)MSG_1;
        break;
    case 0xd:
    case 0x1f:
    case 0x30:
        *(char *)&FLAG_MC = 1;
        choice_open_second_gtos((int)MENU_1);
        *(int *)(mc + 1192) = (int)MSG_3;
        break;
    case 0xe:
        menu_play_sfx(6);
        choice_open_first_gtos((int)MENU_2);
        *(int *)(mc + 1192) = (int)MSG_4;
        break;
    case 0xf:
        choice_open_second_gtos((int)MENU_2);
        *(int *)(mc + 1192) = (int)MSG_5;
        break;
    case 0x13:
        *(char *)&FLAG_MC = 1;
        choice_open_second_gtos((int)MENU_1);
        *(int *)(mc + 1192) = (int)MSG_3;
        break;
    case 0x14:
    case 0x15:
        menu_play_sfx(6);
        choice_open_first_gtos((int)MENU_2);
        *(int *)(mc + 1192) = (int)MSG_7;
        break;
    case 0x16:
        menu_play_sfx(6);
        choice_open_first_gtos((int)MENU_1);
        *(int *)(mc + 1192) = (int)MSG_1;
        break;
    case 0x23:
        INIT_LIST_A(*(int *)mc);
        break;
    case 0x24:
        choice_open_second_gtos((int)MENU_1);
        *(int *)(mc + 1192) = (int)MSG_3;
        break;
    case 0x1b:
        INIT_LIST_B(*(char **)mc);
        break;
    case 0x1c:
        setting_name_open(*(char **)mc, *(short *)(mc + 82));
        break;
    case 0x19:
        menu_play_sfx(6);
        choice_open_first_gtos((int)MENU_2);
        *(int *)(mc + 1192) = (int)MSG_8;
        break;
    case 0x20:
        menu_play_sfx(6);
        choice_open_first_gtos((int)MENU_2);
        *(int *)(mc + 1192) = (int)MSG_4;
        break;
    case 0x2f:
        menu_play_sfx(6);
        choice_open_first_gtos((int)MENU_2);
        *(int *)(mc + 1192) = (int)MSG_4;
        break;
    case 0x25:
        mc[80] = 1;
        replay_blocks_init(*(char **)mc, *(short *)(mc + 706));
        break;
    case 0x26:
        replay_list_build(
            *(char **)mc,
            *(short *)(mc + 82),
            mc[88],
            mc[89],
            *(unsigned char *)(mc + 91),
            *(unsigned char *)(mc + 100));
        break;
    case 0x27:
        replay_name_open();
        break;
    case 0x28:
    case 0x29:
    case 0x2a:
    case 0x2b:
    case 0x2d:
    case 0x2e:
        *(short *)(mc + 84) = -1;
        break;
    case 0x1a:
    case 0x2c:
        menu_play_sfx(6);
    case 0xa:
        choice_open_second_gtos((int)MENU_2);
        *(int *)(mc + 1192) = (int)MSG_2;
        break;
    case 0x32:
        break;
    }
}

void mc_update_status(void)
{
    int status;
    char *state = g_gtos_mc_op_ctx;

    mc_io_poll();
    status = g_mc_port_state;
    switch (status) {
    case 0: break;
    case 1: state[1191] = status; break;
    case 2: state[1191] = status; break;
    case 3: state[1191] = status; break;
    case 4: state[1191] = status; break;
    case 5: state[1191] = status; break;
    }
}
#endif
