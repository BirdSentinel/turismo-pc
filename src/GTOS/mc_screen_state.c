#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtos_mc_prompt_empty_hdr_jp[];
#ifndef GTOS_MC_JOINED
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
#endif
extern char k_gtmain_mc_save_game_label[];
extern unsigned short g_mc_port_state;
extern int g_gtmain_mc_slot_change_active;
extern char g_gtos_mc_op_ctx[];
int mc_screen_update();
int mc_screen_draw();
int mc_screen_enter_us();

static void *s_mc_screen_desc[7] = {
    (void *)0x200, k_gtmain_mc_save_game_label, (void *)mc_screen_update, (void *)mc_screen_draw,
    (void *)mc_screen_enter_us, (void *)mc_screen_enter_us, (void *)5,
};
void *g_gtmain_mc_dialog_choices_0[4] = { k_gtos_mc_prompt_empty_hdr_jp, k_gtos_mc_jp_str_slot1, k_gtos_mc_jp_str_slot2, 0 };
static void *mc_slot_help[2] = { k_gtos_mc_jp_str_mc_slot1, k_gtos_mc_jp_str_mc_slot2 };
void *g_gtmain_mc_dialog_choices_1[4] = { k_gtos_mc_prompt_empty_hdr_jp, k_gtos_mc_jp_str_slot_change, k_gtos_mc_jp_str_exit, 0 };
static void *mc_slot_change_cancel_help[2] = { k_gtos_mc_jp_str_select_other_slot, k_gtos_mc_jp_str_cancel };
void *g_gtmain_mc_dialog_choices_2[4] = { k_gtos_mc_prompt_empty_hdr_jp, k_gtos_mc_jp_str_yes, k_gtos_mc_jp_str_slot_change, 0 };
static void *mc_overwrite_help[2] = { k_gtos_mc_jp_str_overwrite, k_gtos_mc_jp_str_select_other_slot };
static void *mc_slot_change_end_help[2] = { k_gtos_mc_jp_str_select_other_slot, k_gtos_mc_jp_str_finish };
static void *mc_resave_help[2] = { k_gtos_mc_jp_str_retry_save, k_gtos_mc_jp_str_select_other_slot };
static void *mc_load_help[2] = { k_gtos_mc_jp_str_load_action, k_gtos_mc_jp_str_select_other_slot };
void *g_gtmain_mc_dialog_choices_3[4] = { k_gtos_mc_prompt_empty_hdr_jp, k_gtos_mc_jp_str_yes, k_gtos_mc_jp_str_no, 0 };
static void *mc_format_help[2] = { k_gtos_mc_jp_str_format_action, k_gtos_mc_jp_str_select_other_slot };
static void *mc_reload_help[2] = { k_gtos_mc_jp_str_retry_load, k_gtos_mc_jp_str_select_other_slot };
static void *mc_retry_help[2] = { k_gtos_mc_jp_str_retry, k_gtos_mc_jp_str_select_other_slot };
asm(
    "\t.globl\tg_gtos_mc_screen_desc\ng_gtos_mc_screen_desc = s_mc_screen_desc\n"
    "\t.globl\tg_gtos_mc_screen_flags_hi\ng_gtos_mc_screen_flags_hi = s_mc_screen_desc + 1\n"
    "\t.globl\tg_gtos_mc_screen_title_ptr\ng_gtos_mc_screen_title_ptr = s_mc_screen_desc + 4\n"
    "\t.globl\tg_gtos_mc_screen_mode_id\ng_gtos_mc_screen_mode_id = s_mc_screen_desc + 24\n"
    "\t.globl\tg_gtmain_mc_dialog_sel_0\ng_gtmain_mc_dialog_sel_0 = g_gtmain_mc_dialog_choices_0 + 12\n"
    "\t.globl\tg_gtmain_mc_dialog_sel_1\ng_gtmain_mc_dialog_sel_1 = g_gtmain_mc_dialog_choices_1 + 12\n"
    "\t.globl\tg_gtmain_mc_dialog_sel_2\ng_gtmain_mc_dialog_sel_2 = g_gtmain_mc_dialog_choices_2 + 12\n"
    "\t.globl\tg_gtmain_mc_dialog_sel_3\ng_gtmain_mc_dialog_sel_3 = g_gtmain_mc_dialog_choices_3 + 12\n"
    "\t.rdata\n\t.align\t2\n\t.globl\tk_gtos_mc_prompt_empty_hdr_jp\nk_gtos_mc_prompt_empty_hdr_jp:\n\t.word\t0, 0\n\t.text\n"
);

void menu_play_sfx(int);
void choice_open_first_gtos(int);
void choice_open_second_gtos(int);
void setting_load_list_init(int);
void setting_save_list_build(char *);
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
        choice_open_first_gtos((int)g_gtmain_mc_dialog_choices_0);
        *(int *)(mc + 1192) = (int)mc_slot_help;
        break;
    case 1:
        mc[1189] = 8;
        mc[1191] = 0;
        break;
    case 4:
        menu_play_sfx(6);
        choice_open_first_gtos((int)g_gtmain_mc_dialog_choices_1);
        *(int *)(mc + 1192) = (int)mc_slot_change_cancel_help;
    case 3:
        menu_play_sfx(6);
        choice_open_first_gtos((int)g_gtmain_mc_dialog_choices_1);
        *(int *)(mc + 1192) = (int)mc_slot_change_cancel_help;
        break;
    case 2:
        choice_open_first_gtos((int)g_gtmain_mc_dialog_choices_1);
        *(int *)(mc + 1192) = (int)mc_slot_change_cancel_help;
        break;
    case 5:
        choice_open_second_gtos((int)g_gtmain_mc_dialog_choices_3);
        *(int *)(mc + 1192) = (int)mc_format_help;
        break;
    case 6:
        choice_open_first_gtos((int)g_gtmain_mc_dialog_choices_1);
        *(int *)(mc + 1192) = (int)mc_slot_change_cancel_help;
        break;
    case 9:
        menu_play_sfx(6);
        choice_open_first_gtos((int)g_gtmain_mc_dialog_choices_1);
        *(int *)(mc + 1192) = (int)mc_slot_change_cancel_help;
        break;
    case 0xd:
    case 0x1f:
    case 0x30:
        *(char *)&g_gtmain_mc_slot_change_active = 1;
        choice_open_second_gtos((int)g_gtmain_mc_dialog_choices_1);
        *(int *)(mc + 1192) = (int)mc_slot_change_end_help;
        break;
    case 0xe:
        menu_play_sfx(6);
        choice_open_first_gtos((int)g_gtmain_mc_dialog_choices_2);
        *(int *)(mc + 1192) = (int)mc_resave_help;
        break;
    case 0xf:
        choice_open_second_gtos((int)g_gtmain_mc_dialog_choices_2);
        *(int *)(mc + 1192) = (int)mc_load_help;
        break;
    case 0x13:
        *(char *)&g_gtmain_mc_slot_change_active = 1;
        choice_open_second_gtos((int)g_gtmain_mc_dialog_choices_1);
        *(int *)(mc + 1192) = (int)mc_slot_change_end_help;
        break;
    case 0x14:
    case 0x15:
        menu_play_sfx(6);
        choice_open_first_gtos((int)g_gtmain_mc_dialog_choices_2);
        *(int *)(mc + 1192) = (int)mc_reload_help;
        break;
    case 0x16:
        menu_play_sfx(6);
        choice_open_first_gtos((int)g_gtmain_mc_dialog_choices_1);
        *(int *)(mc + 1192) = (int)mc_slot_change_cancel_help;
        break;
    case 0x23:
        setting_load_list_init(*(int *)mc);
        break;
    case 0x24:
        choice_open_second_gtos((int)g_gtmain_mc_dialog_choices_1);
        *(int *)(mc + 1192) = (int)mc_slot_change_end_help;
        break;
    case 0x1b:
        setting_save_list_build(*(char **)mc);
        break;
    case 0x1c:
        setting_name_open(*(char **)mc, *(short *)(mc + 82));
        break;
    case 0x19:
        menu_play_sfx(6);
        choice_open_first_gtos((int)g_gtmain_mc_dialog_choices_2);
        *(int *)(mc + 1192) = (int)mc_retry_help;
        break;
    case 0x20:
        menu_play_sfx(6);
        choice_open_first_gtos((int)g_gtmain_mc_dialog_choices_2);
        *(int *)(mc + 1192) = (int)mc_resave_help;
        break;
    case 0x2f:
        menu_play_sfx(6);
        choice_open_first_gtos((int)g_gtmain_mc_dialog_choices_2);
        *(int *)(mc + 1192) = (int)mc_resave_help;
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
        choice_open_second_gtos((int)g_gtmain_mc_dialog_choices_2);
        *(int *)(mc + 1192) = (int)mc_overwrite_help;
        break;
    case 0x32:
        break;
    }
}

void mc_update_status(void)
{
    int status;
    char *mc = g_gtos_mc_op_ctx;

    mc_io_poll();
    status = g_mc_port_state;
    switch (status) {
    case 0: break;
    case 1: mc[1191] = status; break;
    case 2: mc[1191] = status; break;
    case 3: mc[1191] = status; break;
    case 4: mc[1191] = status; break;
    case 5: mc[1191] = status; break;
    }
}
#endif
