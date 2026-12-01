#include "choice.h"
#include "gt_screen_descriptor.h"

#if defined(VERSION_US) || defined(VERSION_EU)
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
#endif

#if defined(VERSION_US)
extern const char k_gtmain_us_mc_dialog_empty_hdr[];
extern char g_gtmain_us_mc_opt_slot_1[];
extern char g_gtmain_us_mc_opt_slot_2[];
extern char g_gtmain_us_mc_opt_change_slot[];
extern char g_gtmain_us_mc_opt_exit[];
extern char g_gtmain_us_mc_opt_yes[];
extern char g_gtmain_us_mc_opt_no[];
extern char g_gtmain_us_mc_prompt_slot_1[];
extern char g_gtmain_us_mc_prompt_slot_2[];
extern char g_gtmain_us_mc_str_choose_other_slot[];
extern char g_gtmain_us_mc_str_format[];
extern char g_gtmain_us_mc_str_save_again[];
extern char g_gtmain_us_mc_str_cancel[];
extern char g_gtmain_us_mc_str_load[];
extern char g_gtmain_us_mc_str_load_again[];
extern char g_gtmain_us_mc_str_complete[];
extern char g_gtmain_us_mc_str_try_again[];
extern char g_gtmain_us_mc_str_overwrite[];
void *g_gtmain_us_memcard_opt_slot[4] = { (void *)k_gtmain_us_mc_dialog_empty_hdr, g_gtmain_us_mc_opt_slot_1, g_gtmain_us_mc_opt_slot_2, 0 };
void *g_gtmain_us_memcard_prompt_slot[2] = { g_gtmain_us_mc_prompt_slot_1, g_gtmain_us_mc_prompt_slot_2 };
void *g_gtmain_us_memcard_opt_retry[4] = { (void *)k_gtmain_us_mc_dialog_empty_hdr, g_gtmain_us_mc_opt_change_slot, g_gtmain_us_mc_opt_exit, 0 };
void *g_gtmain_us_memcard_prompt_error[2] = { g_gtmain_us_mc_str_choose_other_slot, g_gtmain_us_mc_str_cancel };
void *g_gtmain_us_memcard_opt_confirm[4] = { (void *)k_gtmain_us_mc_dialog_empty_hdr, g_gtmain_us_mc_opt_yes, g_gtmain_us_mc_opt_change_slot, 0 };
void *g_gtmain_us_memcard_prompt_delete[2] = { g_gtmain_us_mc_str_overwrite, g_gtmain_us_mc_str_choose_other_slot };
void *g_gtmain_us_memcard_prompt_done[2] = { g_gtmain_us_mc_str_choose_other_slot, g_gtmain_us_mc_str_complete };
void *g_gtmain_us_memcard_prompt_io_fail[2] = { g_gtmain_us_mc_str_save_again, g_gtmain_us_mc_str_choose_other_slot };
void *g_gtmain_us_memcard_prompt_overwrite[2] = { g_gtmain_us_mc_str_load, g_gtmain_us_mc_str_choose_other_slot };
void *g_gtmain_us_memcard_opt_format[4] = { (void *)k_gtmain_us_mc_dialog_empty_hdr, g_gtmain_us_mc_opt_yes, g_gtmain_us_mc_opt_no, 0 };
void *g_gtmain_us_memcard_prompt_format[2] = { g_gtmain_us_mc_str_format, g_gtmain_us_mc_str_choose_other_slot };
void *g_gtmain_us_memcard_prompt_no_space[2] = { g_gtmain_us_mc_str_load_again, g_gtmain_us_mc_str_choose_other_slot };
void *g_gtmain_us_memcard_prompt_mismatch[2] = { g_gtmain_us_mc_str_try_again, g_gtmain_us_mc_str_choose_other_slot };
#define MC_OPT_0 g_gtmain_us_memcard_opt_slot
#define MC_MSG_0 g_gtmain_us_memcard_prompt_slot
#define MC_OPT_1 g_gtmain_us_memcard_opt_retry
#define MC_MSG_1 g_gtmain_us_memcard_prompt_error
#define MC_OPT_2 g_gtmain_us_memcard_opt_confirm
#define MC_MSG_2 g_gtmain_us_memcard_prompt_delete
#define MC_MSG_3 g_gtmain_us_memcard_prompt_done
#define MC_MSG_4 g_gtmain_us_memcard_prompt_io_fail
#define MC_MSG_5 g_gtmain_us_memcard_prompt_overwrite
#define MC_OPT_3 g_gtmain_us_memcard_opt_format
#define MC_MSG_6 g_gtmain_us_memcard_prompt_format
#define MC_MSG_7 g_gtmain_us_memcard_prompt_no_space
#define MC_MSG_8 g_gtmain_us_memcard_prompt_mismatch
#elif defined(VERSION_EU)
extern const char k_gtmain_eu_mc_dialog_empty_hdr[];
extern char g_gtmain_eu_mc_opt0_choice_a[];
extern char g_gtmain_eu_mc_opt0_choice_b[];
extern char g_gtmain_eu_mc_opt1_choice_a[];
extern char g_gtmain_eu_mc_opt1_choice_b[];
extern char g_gtmain_eu_mc_opt2_choice_a[];
extern char g_gtmain_eu_mc_opt3_choice_b[];
extern char g_gtmain_eu_mc_prompt0_line_a[];
extern char g_gtmain_eu_mc_prompt0_line_b[];
extern char g_gtmain_eu_mc_str_choose_other_slot[];
extern char g_gtmain_eu_mc_str_format[];
extern char g_gtmain_eu_mc_str_save_again[];
extern char g_gtmain_eu_mc_str_cancel[];
extern char g_gtmain_eu_mc_str_load[];
extern char g_gtmain_eu_mc_str_load_again[];
extern char g_gtmain_eu_mc_str_complete[];
extern char g_gtmain_eu_mc_str_try_again[];
extern char g_gtmain_eu_mc_str_overwrite[];
void *g_gtmain_eu_memcard_opt_slot[4] = { (void *)k_gtmain_eu_mc_dialog_empty_hdr, g_gtmain_eu_mc_opt0_choice_a, g_gtmain_eu_mc_opt0_choice_b, 0 };
void *g_gtmain_eu_memcard_prompt_slot[2] = { g_gtmain_eu_mc_prompt0_line_a, g_gtmain_eu_mc_prompt0_line_b };
void *g_gtmain_eu_memcard_opt_retry[4] = { (void *)k_gtmain_eu_mc_dialog_empty_hdr, g_gtmain_eu_mc_opt1_choice_a, g_gtmain_eu_mc_opt1_choice_b, 0 };
void *g_gtmain_eu_memcard_prompt_error[2] = { g_gtmain_eu_mc_str_choose_other_slot, g_gtmain_eu_mc_str_cancel };
void *g_gtmain_eu_memcard_opt_confirm[4] = { (void *)k_gtmain_eu_mc_dialog_empty_hdr, g_gtmain_eu_mc_opt2_choice_a, g_gtmain_eu_mc_opt1_choice_a, 0 };
void *g_gtmain_eu_memcard_prompt_delete[2] = { g_gtmain_eu_mc_str_overwrite, g_gtmain_eu_mc_str_choose_other_slot };
void *g_gtmain_eu_memcard_prompt_done[2] = { g_gtmain_eu_mc_str_choose_other_slot, g_gtmain_eu_mc_str_complete };
void *g_gtmain_eu_mc_save_retry_choices[2] = { g_gtmain_eu_mc_str_save_again, g_gtmain_eu_mc_str_choose_other_slot };
void *g_gtmain_eu_memcard_prompt_overwrite[2] = { g_gtmain_eu_mc_str_load, g_gtmain_eu_mc_str_choose_other_slot };
void *g_gtmain_eu_memcard_opt_format[4] = { (void *)k_gtmain_eu_mc_dialog_empty_hdr, g_gtmain_eu_mc_opt2_choice_a, g_gtmain_eu_mc_opt3_choice_b, 0 };
void *g_gtmain_eu_memcard_prompt_format[2] = { g_gtmain_eu_mc_str_format, g_gtmain_eu_mc_str_choose_other_slot };
void *g_gtmain_eu_memcard_prompt_no_space[2] = { g_gtmain_eu_mc_str_load_again, g_gtmain_eu_mc_str_choose_other_slot };
void *g_gtmain_eu_memcard_prompt_mismatch[2] = { g_gtmain_eu_mc_str_try_again, g_gtmain_eu_mc_str_choose_other_slot };
#define MC_OPT_0 g_gtmain_eu_memcard_opt_slot
#define MC_MSG_0 g_gtmain_eu_memcard_prompt_slot
#define MC_OPT_1 g_gtmain_eu_memcard_opt_retry
#define MC_MSG_1 g_gtmain_eu_memcard_prompt_error
#define MC_OPT_2 g_gtmain_eu_memcard_opt_confirm
#define MC_MSG_2 g_gtmain_eu_memcard_prompt_delete
#define MC_MSG_3 g_gtmain_eu_memcard_prompt_done
#define MC_MSG_4 g_gtmain_eu_mc_save_retry_choices
#define MC_MSG_5 g_gtmain_eu_memcard_prompt_overwrite
#define MC_OPT_3 g_gtmain_eu_memcard_opt_format
#define MC_MSG_6 g_gtmain_eu_memcard_prompt_format
#define MC_MSG_7 g_gtmain_eu_memcard_prompt_no_space
#define MC_MSG_8 g_gtmain_eu_memcard_prompt_mismatch
#else
const char k_gtmain_mc_dialog_empty_hdr[8] = "";
extern char k_gtos_mc_jp_str_slot1[];
extern char k_gtos_mc_jp_str_slot2[];
extern char k_gtos_mc_jp_str_slot_change[];
extern char k_gtos_mc_jp_str_exit[];
extern char k_gtos_mc_jp_str_yes[];
extern char k_gtos_mc_jp_str_no[];
extern char k_gtos_mc_jp_str_mc_slot1[];
extern char k_gtos_mc_jp_str_mc_slot2[];
extern char k_gtos_mc_jp_str_select_other_slot[];
extern char k_gtos_mc_jp_str_format_action[];
extern char k_gtos_mc_jp_str_retry_save[];
extern char k_gtos_mc_jp_str_cancel[];
extern char k_gtos_mc_jp_str_load_action[];
extern char k_gtos_mc_jp_str_retry_load[];
extern char k_gtos_mc_jp_str_finish[];
extern char k_gtos_mc_jp_str_retry[];
extern char k_gtos_mc_jp_str_overwrite[];
void *g_gtmain_mc_choice_slot_select[4] = { k_gtmain_mc_dialog_empty_hdr, k_gtos_mc_jp_str_slot1, k_gtos_mc_jp_str_slot2, 0 };
void *k_gtmain_mc_help_slot_select[2] = { k_gtos_mc_jp_str_mc_slot1, k_gtos_mc_jp_str_mc_slot2 };
void *g_gtmain_mc_choice_slot_change_exit[4] = { k_gtmain_mc_dialog_empty_hdr, k_gtos_mc_jp_str_slot_change, k_gtos_mc_jp_str_exit, 0 };
void *k_gtmain_mc_help_slot_change_abort[2] = { k_gtos_mc_jp_str_select_other_slot, k_gtos_mc_jp_str_cancel };
void *g_gtmain_mc_choice_yes_slot_change[4] = { k_gtmain_mc_dialog_empty_hdr, k_gtos_mc_jp_str_yes, k_gtos_mc_jp_str_slot_change, 0 };
void *k_gtmain_mc_help_overwrite_or_slot[2] = { k_gtos_mc_jp_str_overwrite, k_gtos_mc_jp_str_select_other_slot };
void *k_gtmain_mc_help_slot_or_finish[2] = { k_gtos_mc_jp_str_select_other_slot, k_gtos_mc_jp_str_finish };
void *k_gtmain_mc_help_retry_save_or_slot[2] = { k_gtos_mc_jp_str_retry_save, k_gtos_mc_jp_str_select_other_slot };
void *k_gtmain_mc_help_load_or_slot[2] = { k_gtos_mc_jp_str_load_action, k_gtos_mc_jp_str_select_other_slot };
void *g_gtmain_mc_choice_yes_no[4] = { k_gtmain_mc_dialog_empty_hdr, k_gtos_mc_jp_str_yes, k_gtos_mc_jp_str_no, 0 };
void *k_gtmain_mc_help_format_or_slot[2] = { k_gtos_mc_jp_str_format_action, k_gtos_mc_jp_str_select_other_slot };
void *k_gtmain_mc_help_retry_load_or_slot[2] = { k_gtos_mc_jp_str_retry_load, k_gtos_mc_jp_str_select_other_slot };
void *k_gtmain_mc_help_retry_or_slot[2] = { k_gtos_mc_jp_str_retry, k_gtos_mc_jp_str_select_other_slot };
asm("\t.globl\tg_gtmain_mc_dialog_choices_0\ng_gtmain_mc_dialog_choices_0 = g_gtmain_mc_choice_slot_select\n"
    "\t.globl\tg_gtmain_mc_dialog_sel_0\ng_gtmain_mc_dialog_sel_0 = g_gtmain_mc_choice_slot_select + 12\n"
    "\t.globl\tg_gtmain_mc_dialog_choices_1\ng_gtmain_mc_dialog_choices_1 = g_gtmain_mc_choice_slot_change_exit\n"
    "\t.globl\tg_gtmain_mc_dialog_sel_1\ng_gtmain_mc_dialog_sel_1 = g_gtmain_mc_choice_slot_change_exit + 12\n"
    "\t.globl\tg_gtmain_mc_dialog_choices_2\ng_gtmain_mc_dialog_choices_2 = g_gtmain_mc_choice_yes_slot_change\n"
    "\t.globl\tg_gtmain_mc_dialog_sel_2\ng_gtmain_mc_dialog_sel_2 = g_gtmain_mc_choice_yes_slot_change + 12\n"
    "\t.globl\tg_gtmain_mc_dialog_choices_3\ng_gtmain_mc_dialog_choices_3 = g_gtmain_mc_choice_yes_no\n"
    "\t.globl\tg_gtmain_mc_dialog_sel_3\ng_gtmain_mc_dialog_sel_3 = g_gtmain_mc_choice_yes_no + 12\n");
#define MC_OPT_0 g_gtmain_mc_choice_slot_select
#define MC_MSG_0 k_gtmain_mc_help_slot_select
#define MC_OPT_1 g_gtmain_mc_choice_slot_change_exit
#define MC_MSG_1 k_gtmain_mc_help_slot_change_abort
#define MC_OPT_2 g_gtmain_mc_choice_yes_slot_change
#define MC_MSG_2 k_gtmain_mc_help_overwrite_or_slot
#define MC_MSG_3 k_gtmain_mc_help_slot_or_finish
#define MC_MSG_4 k_gtmain_mc_help_retry_save_or_slot
#define MC_MSG_5 k_gtmain_mc_help_load_or_slot
#define MC_OPT_3 g_gtmain_mc_choice_yes_no
#define MC_MSG_6 k_gtmain_mc_help_format_or_slot
#define MC_MSG_7 k_gtmain_mc_help_retry_load_or_slot
#define MC_MSG_8 k_gtmain_mc_help_retry_or_slot
#endif

extern unsigned short g_gtmain_mc_last_status;
extern int g_gtmain_mc_prompt_active_flag;
extern char g_gtmain_mc_screen_state[];

void menu_play_sfx_gtmain(int);
void mc_setting_load_list_build();
int mc_setting_save_list_build();
void mc_setting_name_init(char *, int);
int mc_build_replay_list();
void mc_init_replay_blocks(char *, int);
void mc_replay_name_init(void);
int mc_step(void);

void mc_enter_state(int state)
{
    char *mc = g_gtmain_mc_screen_state;

    g_gtmain_mc_screen_state[1188] = state;
    switch (state) {
    case 0:
        choice_open_first((Choice *)MC_OPT_0);
        *(int *)(mc + 1192) = (int)MC_MSG_0;
        break;
    case 1:
        mc[1189] = 8;
        mc[1191] = 0;
        break;
    case 4:
        menu_play_sfx_gtmain(6);
        choice_open_first((Choice *)MC_OPT_1);
        *(int *)(mc + 1192) = (int)MC_MSG_1;
    case 3:
        menu_play_sfx_gtmain(6);
        choice_open_first((Choice *)MC_OPT_1);
        *(int *)(mc + 1192) = (int)MC_MSG_1;
        break;
    case 2:
        choice_open_first((Choice *)MC_OPT_1);
        *(int *)(mc + 1192) = (int)MC_MSG_1;
        break;
    case 5:
        choice_open_second((Choice *)MC_OPT_3);
        *(int *)(mc + 1192) = (int)MC_MSG_6;
        break;
    case 6:
        choice_open_first((Choice *)MC_OPT_1);
        *(int *)(mc + 1192) = (int)MC_MSG_1;
        break;
    case 9:
        menu_play_sfx_gtmain(6);
        choice_open_first((Choice *)MC_OPT_1);
        *(int *)(mc + 1192) = (int)MC_MSG_1;
        break;
    case 0xd:
    case 0x1f:
    case 0x30:
        *(char *)&g_gtmain_mc_prompt_active_flag = 1;
        choice_open_second((Choice *)MC_OPT_1);
        *(int *)(mc + 1192) = (int)MC_MSG_3;
        break;
    case 0xe:
        menu_play_sfx_gtmain(6);
        choice_open_first((Choice *)MC_OPT_2);
        *(int *)(mc + 1192) = (int)MC_MSG_4;
        break;
    case 0xf:
        choice_open_second((Choice *)MC_OPT_2);
        *(int *)(mc + 1192) = (int)MC_MSG_5;
        break;
    case 0x13:
        *(char *)&g_gtmain_mc_prompt_active_flag = 1;
        choice_open_second((Choice *)MC_OPT_1);
        *(int *)(mc + 1192) = (int)MC_MSG_3;
        break;
    case 0x14:
    case 0x15:
        menu_play_sfx_gtmain(6);
        choice_open_first((Choice *)MC_OPT_2);
        *(int *)(mc + 1192) = (int)MC_MSG_7;
        break;
    case 0x16:
        menu_play_sfx_gtmain(6);
        choice_open_first((Choice *)MC_OPT_1);
        *(int *)(mc + 1192) = (int)MC_MSG_1;
        break;
    case 0x23:
        mc_setting_load_list_build(*(int *)mc);
        break;
    case 0x24:
        choice_open_second((Choice *)MC_OPT_1);
        *(int *)(mc + 1192) = (int)MC_MSG_3;
        break;
    case 0x1b:
        mc_setting_save_list_build(*(char **)mc);
        break;
    case 0x1c:
        mc_setting_name_init(*(char **)mc, *(short *)(mc + 82));
        break;
    case 0x19:
        menu_play_sfx_gtmain(6);
        choice_open_first((Choice *)MC_OPT_2);
        *(int *)(mc + 1192) = (int)MC_MSG_8;
        break;
    case 0x20:
        menu_play_sfx_gtmain(6);
        choice_open_first((Choice *)MC_OPT_2);
        *(int *)(mc + 1192) = (int)MC_MSG_4;
        break;
    case 0x2f:
        menu_play_sfx_gtmain(6);
        choice_open_first((Choice *)MC_OPT_2);
        *(int *)(mc + 1192) = (int)MC_MSG_4;
        break;
    case 0x25:
        mc[80] = 1;
        mc_init_replay_blocks(*(char **)mc, *(short *)(mc + 706));
        break;
    case 0x26:
        mc_build_replay_list(
            *(char **)mc,
            *(short *)(mc + 82),
            mc[88],
            mc[89],
            *(unsigned char *)(mc + 91),
            *(unsigned char *)(mc + 100));
        break;
    case 0x27:
        mc_replay_name_init();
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
        menu_play_sfx_gtmain(6);
    case 0xa:
        choice_open_second((Choice *)MC_OPT_2);
        *(int *)(mc + 1192) = (int)MC_MSG_2;
        break;
    case 0x32:
        break;
    }
}

static void mc_poll_status(void)
{
    int status;
    char *state = g_gtmain_mc_screen_state;

    mc_step();
    status = g_gtmain_mc_last_status;
    switch (status) {
    case 0: break;
    case 1: state[1191] = status; break;
    case 2: state[1191] = status; break;
    case 3: state[1191] = status; break;
    case 4: state[1191] = status; break;
    case 5: state[1191] = status; break;
    }
}
asm("\t.globl\tmc_set_state\nmc_set_state = mc_enter_state\n");
asm("\t.globl\tmc_update_status\nmc_update_status = mc_poll_status\n");

#ifdef VERSION_US
asm("\t.globl g_gtmain_mc_dialog_choices_0\ng_gtmain_mc_dialog_choices_0 = g_gtmain_us_memcard_opt_slot\n"
    "\t.globl g_gtmain_mc_dialog_choices_1\ng_gtmain_mc_dialog_choices_1 = g_gtmain_us_memcard_opt_retry\n"
    "\t.globl g_gtmain_mc_dialog_choices_2\ng_gtmain_mc_dialog_choices_2 = g_gtmain_us_memcard_opt_confirm\n"
    "\t.globl g_gtmain_mc_dialog_choices_3\ng_gtmain_mc_dialog_choices_3 = g_gtmain_us_memcard_opt_format\n");
#endif

#ifdef VERSION_EU
asm("\t.globl g_gtmain_mc_dialog_choices_0\ng_gtmain_mc_dialog_choices_0 = g_gtmain_eu_memcard_opt_slot\n"
    "\t.globl g_gtmain_mc_dialog_choices_1\ng_gtmain_mc_dialog_choices_1 = g_gtmain_eu_memcard_opt_retry\n"
    "\t.globl g_gtmain_mc_dialog_choices_2\ng_gtmain_mc_dialog_choices_2 = g_gtmain_eu_memcard_opt_confirm\n"
    "\t.globl g_gtmain_mc_dialog_choices_3\ng_gtmain_mc_dialog_choices_3 = g_gtmain_eu_memcard_opt_format\n");
#endif
