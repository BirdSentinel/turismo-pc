/* The memory-card screen: the save, load and replay-directory state machine run each frame,
   its drawing and its entry for the chosen file category. */
#include <stdio.h>

#ifndef GTMAIN_EXTERNAL_MC_STRINGS
#define MC_CAPTION(symbol) (symbol)
#endif

#include "memory_card_state.h"

/* The memory-card screen record at g_gtos_mc_screen_desc as far as its title word.
   kept: storing through the g_gtos_mc_screen_title_ptr alias instead compiles differently; cause not established */
typedef struct {
    char flags_padding[4];
    char *title;
} McScreenTitle;

typedef struct {
    short x0, y0, x1, y1;
} __attribute__((aligned(4))) Rect;

static __inline__ Rect mc_make_rect(short x0, short y0, short x1, short y1)
{
    Rect t = { x0, y0, x1, y1 };
    return t;
}

extern char k_gtmain_mc_delete_setting_title[];
extern char k_gtmain_mc_save_setting_title[];
extern char k_gtmain_mc_load_setting_title[];
extern char k_gtmain_mc_save_game_label[];
extern char k_gtmain_mc_load_game_label[];
#ifdef VERSION_US
#define mc_choice_input_gtos mc_prompt_input_us
#define replay_load_list_input replay_load_list_input_us
#define replay_rename_list_input replay_rename_list_input_us
#define setting_load_list_input setting_load_list_input_us
#define setting_load_slot setting_load_slot_us
#define MC_DRAW_27 setting_save_list_draw_us
#define MC_DRAW_28 setting_name_draw_us
#define MC_DRAW_35 mc_setting_list_draw_us
#elif defined(VERSION_EU)
#define mc_choice_input_gtos mc_prompt_input_eu
#define replay_load_list_input replay_load_list_input_eu
#define replay_rename_list_input replay_rename_list_input_eu
#define replay_save_list_input replay_save_list_input_eu
#define setting_load_list_input setting_load_list_input_eu
#define MC_DRAW_27 setting_save_list_draw_us
#define MC_DRAW_28 setting_name_draw_eu
#define MC_DRAW_35 mc_setting_list_draw_eu
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
#define MC_STR(off) (k_gtos_mc_title_save_replay_jp + (off))
extern char k_gtos_mc_title_save_replay_jp[];
extern char k_gtmain_mc_delete_replay_title[];
extern char k_gtmain_mc_edit_replay_title[];
extern char k_gtos_mc_title_load_replay_jp[];
extern char k_gtos_mc_title_load_ghost_jp[];
void apply_volume();
int pack_gray_rgb();
int menu_pulse_channel();
void draw_kanji_string_west();
int kanji_string_width_west();
void draw_gradient_rect();
int draw_text_kerned();
int font_text_width_spaced();
void mc_call_draw_callback();
void mc_dialog_draw_line();
void mc_dialog_draw_two_lines_us();
void choice_draw();
void MC_DRAW_27();
void MC_DRAW_28();
void MC_DRAW_35();
void mc_draw_replay_blocks();
void replay_list_draw();
void mc_edit_field_draw();
void *add_draw_mode();
void add_rect_f4();
void bmp_font_select();
void font_set_code();
void bmp_font_set_color();
void crt_sprintf_gtos_alias(char *, char *, ...);
#else
#ifndef GTOS_MC_JOINED
#include "gtos_mc_strings_jp.inc"
#endif
#ifdef GTMAIN_EXTERNAL_MC_STRINGS
/* kept: the caption address as two asm halves; a plain reference compiles differently */
#define MC_CAPTION(symbol) ({ \
    char *address; \
    __asm__("lui %0, %%hi(" #symbol ")" : "=r"(address)); \
    __asm__("addiu %0, %0, %%lo(" #symbol ")" : "=r"(address) : "0"(address)); \
    address; \
})
#endif
extern char g_gtmain_mc_dialog_sel_0;
extern char g_gtmain_mc_dialog_sel_1;
extern char g_gtmain_mc_dialog_sel_2;
extern char g_gtmain_mc_dialog_sel_3;
int pack_gray_rgb();
int menu_pulse_channel();
void draw_kanji_string();
int kanji_string_width();
void draw_gradient_rect();
int draw_text_kerned();
int font_text_width_spaced();
void mc_call_draw_callback();
void mc_draw_notice();
void mc_draw_two_line_notice();
void choice_draw();
void setting_load_list_draw();
void setting_save_list_draw_us();
void mc_edit_field_draw();
void replay_list_draw();
void mc_draw_replay_blocks_jp();
void replay_name_draw();
void *add_draw_mode();
void add_rect_f4();
void bmp_font_select();
void font_set_code();
void bmp_font_set_color();
void crt_sprintf_gtos_alias(char *, char *, ...);
#endif
extern char g_gtos_mc_screen_desc[];
extern char g_gtos_mc_screen_flags_hi;
extern char *g_gtos_mc_screen_title_ptr;
extern char g_gtos_mc_screen_mode_id;
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern void *g_gtmain_mc_dialog_choices_0[];
extern void *g_gtmain_mc_dialog_choices_1[];
extern void *g_gtmain_mc_dialog_choices_2[];
extern void *g_gtmain_mc_dialog_choices_3[];
#else
extern char g_gtmain_mc_dialog_choices_0[];
extern char g_gtmain_mc_dialog_choices_1[];
extern char g_gtmain_mc_dialog_choices_2[];
extern char g_gtmain_mc_dialog_choices_3[];
#endif
extern void *k_gtos_replay_launch_screen_desc[];
extern int g_gtmain_mc_slot_change_active;
extern char *g_gtos_active_menu_ctx;
extern char g_gtos_gpu_pkt_pool1[];
extern char g_gtos_mc_op_ctx[];
extern char g_gtmain_mc_file_category;
extern char g_gtmain_mc_load_mode_flag;
extern int g_gtmain_mc_replay_submode;

int game_data_unpack();
void replay_dir_replace();
int replay_fat_nth_sector();
void replay_dir_rename();
void replay_header_set_edc();
int replay_header_verify_edc();
int menu_push_screen();
void menu_set_footer_mode();
void menu_play_sfx(int);
void kanji_cache_enable();
void mc_clear_save_buffer();
void mc_init_save_header();
void mc_disable_cancel();
void mc_enable_cancel();
int mc_choice_input_gtos();
void mc_set_state();
void mc_update_status();
int mc_handle_prompt_answer();
void setting_store_slot();
int setting_slot_valid();
int setting_load_slot();
void setting_update_edc();
int setting_verify_edc();
int setting_load_list_input();
int setting_save_list_input();
int setting_name_input();
int name_input_buffer();
int load_replay();
int mc_select_replay_blocks();
int replay_save_list_input();
void replay_list_clear_dirty();
int replay_delete_list_input();
int replay_rename_list_input();
int replay_load_list_input();
int replay_ghost_list_input();
int replay_name_input();
void mc_select_slot();
int mc_io_poll();
int mc_list_files();
int mc_read_frames();
int mc_delete_file();
int mc_read_dir_frames();
int mc_write_blocks();
int mc_resolve_sector();
int mc_write_raw_sector();
int mc_write_frames();
int mc_read_raw_sector();
int mc_read_blocks();
int mc_format_card();
int strcmp();

int mc_screen_update(void)
{
    char *menu = g_gtos_active_menu_ctx;
    struct MemoryCardState *mc = (struct MemoryCardState *)g_gtos_mc_op_ctx;
    int expected;
    int r;
    int i;
    int st;

    if (*menu == 0) {
        return 0;
    }

    kanji_cache_enable();
    mc_enable_cancel();

    switch (((struct MemoryCardState *)g_gtos_mc_op_ctx)->state) {
    case 0:
        r = mc_choice_input_gtos(menu + 2, g_gtmain_mc_dialog_choices_0);
        if (r == -2) {
            menu_play_sfx(2);
            goto L_ret1;
        }
        if (r == -1) {
            return 0;
        }
        menu_play_sfx(5);
        mc_set_state(1);
        if (r == 0) {
            mc->port = 0;
        } else {
            mc->port = 4;
        }
        mc_select_slot(mc->port);
        mc_io_poll();
        goto L_ret0;

    case 1:
        mc_update_status();
        switch (mc->status) {
        case 2:
            menu_play_sfx(2);
            mc_set_state(3);
            return 0;
        case 3:
            mc_set_state(2);
            return 0;
        case 5:
            if (mc->is_load == 0) {
                mc_set_state(5);
                return 0;
            }
            mc_set_state(6);
            return 0;
        case 1:
            mc->num_files = mc_list_files(mc->entries);
            if (mc->is_load == 0) {
                int used = 0;
                int existing_blocks = -1;
                int found = 0;

                for (i = 0; i < mc->num_files; i++) {
                    if (strcmp(mc->filename, mc->entries[i].name) != 0) {
                        used += (mc->entries[i].size + 8191) / 8192;
                        printf("       %d : %-21.21s <%d>\n", i, mc->entries[i].name, mc->entries[i].size);
                    } else {
                        existing_blocks = (mc->entries[i].size + 8191) / 8192;
                        found = 1;
                        printf("    -- %d : %-21.21s <%d>\n", i, mc->entries[i].name, mc->entries[i].size);
                    }
                }
                mc->free_blocks = 15 - used;
                printf("rest = %d\n", mc->free_blocks);

                switch (mc->mode) {
                case 0:
                    if ((unsigned int)mc->free_blocks < mc->blocks) {
                        mc_set_state(4);
                        return 0;
                    }
                    if (found == 1) {
                        mc_set_state(10);
                        return 0;
                    }
                    mc_set_state(11);
                    return 0;
                case 1:
                    if (existing_blocks > 0) {
                        mc->blocks = existing_blocks;
                    }
                    mc->has_existing_file = 0;
                    mc_init_save_header();
                    switch (mc->replay_op) {
                    case 0:
                        if (found == 1) {
                            mc_set_state(42);
                            return 0;
                        }
                        if (mc->free_blocks >= 2) {
                            mc_set_state(37);
                            return 0;
                        }
                        mc_set_state(4);
                        return 0;
                    case 1:
                    case 2:
                        if (found == 1) {
                            replay_list_clear_dirty();
                            mc_set_state(42);
                            return 0;
                        }
                        mc_set_state(22);
                        return 0;
                    }
                    goto L_ret0;
                case 2:
                default:
                    mc_init_save_header();
                    mc->has_existing_file = 0;
                    if (found == 1) {
                        mc_set_state(23);
                        return 0;
                    }
                    if ((unsigned int)mc->free_blocks < mc->blocks) {
                        mc_set_state(4);
                        return 0;
                    }
                    mc->replay_size_or_slot = 0;
                    mc_set_state(28);
                    return 0;
                }
            } else {
                for (i = 0; i < mc->num_files; i++) {
                    printf("     %d : %-21.21s <%d>\n", i, mc->entries[i].name, mc->entries[i].size);
                    if (strcmp(mc->filename, mc->entries[i].name) == 0) {
                        printf("  file found.\n");
                        mc->blocks = (mc->entries[i].size + 8191) / 8192;
                        switch (mc->mode) {
                        case 1:
                            mc->has_existing_file = 0;
                            mc_set_state(16);
                            return 0;
                        case 2:
                            mc_set_state(16);
                            return 0;
                        case 0:
                        default:
                            mc_set_state(15);
                            return 0;
                        }
                    }
                }
                printf("  file not found.\n");
                mc_set_state(22);
                return 0;
            }
        }
        goto L_ret0;

    case 3:
        expected = 2;
        goto L_check_card;

    case 4:
    case 22:
        expected = 1;
        goto L_check_card;

    case 2:
        expected = 3;
        goto L_check_card;

    case 6:
        expected = 5;
        goto L_check_card;

    case 42:
        mc_update_status();
        if (mc->status == 1) {
            mc_set_state(43);
            return 0;
        }
        mc_set_state(1);
        return 0;

    case 43:
        mc_update_status();
        if (mc->status != 1) {
            mc_set_state(1);
            return 0;
        }
        if (mc_read_frames(mc->port, mc->filename, mc->buf, 0, 47) == 0) {
            mc_set_state(25);
            return 0;
        }
        if (replay_header_verify_edc(mc->buf) != 0) {
            mc_set_state(44);
            return 0;
        }
        mc_set_state(38);
        return 0;

    case 44:
        mc_update_status();
        if (mc->status == 1) {
            if (mc_handle_prompt_answer(mc_choice_input_gtos(menu + 2, g_gtmain_mc_dialog_choices_2), 0, 3, 45, 5, 0, 5) < 0) {
                goto L_ret1;
            }
            goto L_ret0;
        }
    L_card_removed:
        menu_play_sfx(6);
        mc_set_state(1);
        return 0;

    case 45:
        mc_update_status();
        if (mc->status == 1) {
            mc_set_state(46);
            return 0;
        }
        mc_set_state(1);
        return 0;

    case 46:
        mc_update_status();
        if (mc->status != 1) {
            goto L_card_removed;
        }
        printf("delete setting file\n");
        mc_delete_file(mc->port, mc->filename);
        mc_set_state(1);
        return 0;

    case 37: {
        int sel;
        mc_update_status();
        if (mc->status != 1) {
            mc_set_state(1);
            return 0;
        }
        sel = mc_select_replay_blocks(menu + 2);
        if (sel == -2) {
            menu_play_sfx(3);
            mc_set_state(0);
            return 0;
        }
        if (sel == -1) {
            goto L_ret0;
        }
        mc->blocks = sel;
        menu_play_sfx(5);
        g_gtos_gpu_pkt_pool1[0x10003] = mc->blocks;
        mc_set_state(38);
        return 0;
    }

    case 38: {
        int sel;
        mc_update_status();
        if (mc->status == 1) {
            switch (mc->replay_op) {
            case 4:
                ((McScreenTitle *)g_gtos_mc_screen_desc)->title = k_gtos_mc_title_load_ghost_jp;
                sel = replay_ghost_list_input(menu + 2, mc->buf);
                break;
            case 3:
                ((McScreenTitle *)g_gtos_mc_screen_desc)->title = k_gtos_mc_title_load_replay_jp;
                sel = replay_load_list_input(menu + 2, mc->buf);
                break;
            case 2:
                ((McScreenTitle *)g_gtos_mc_screen_desc)->title = k_gtmain_mc_edit_replay_title;
                sel = replay_rename_list_input(menu + 2, mc->buf);
                break;
            case 1:
                ((McScreenTitle *)g_gtos_mc_screen_desc)->title = k_gtmain_mc_delete_replay_title;
                sel = replay_delete_list_input(menu + 2, mc->buf);
                break;
            case 0:
            default:
                ((McScreenTitle *)g_gtos_mc_screen_desc)->title = k_gtos_mc_title_save_replay_jp;
                sel = replay_save_list_input(menu + 2, mc->buf, mc->replay_size_or_slot);
                break;
            }
            switch (sel) {
            case -1:
                goto L_ret0;
            case -3:
                ((McScreenTitle *)g_gtos_mc_screen_desc)->title = k_gtmain_mc_delete_replay_title;
                goto L_ret0;
            case -2:
                menu_play_sfx(3);
                if (mc->has_existing_file != 0) {
                    mc_set_state(37);
                    return 0;
                }
                mc_set_state(0);
                return 0;
            case 64:
                menu_play_sfx(5);
                mc_set_state(36);
                return 0;
            case 65:
                menu_play_sfx(5);
                mc_set_state(40);
                return 0;
            default:
                mc->replay_index = sel;
                menu_play_sfx(5);
                switch (mc->replay_op) {
                case 3:
                case 4:
                    mc_set_state(49);
                    return 0;
                default:
                    mc_set_state(39);
                    return 0;
                }
            }
        } else {
            switch (mc->replay_op) {
            case 4:
                ((McScreenTitle *)g_gtos_mc_screen_desc)->title = MC_CAPTION(k_gtos_mc_title_load_ghost_jp);
                break;
            case 3:
                ((McScreenTitle *)g_gtos_mc_screen_desc)->title = MC_CAPTION(k_gtos_mc_title_load_replay_jp);
                break;
            case 2:
                ((McScreenTitle *)g_gtos_mc_screen_desc)->title = MC_CAPTION(k_gtmain_mc_edit_replay_title);
                break;
            case 1:
                ((McScreenTitle *)g_gtos_mc_screen_desc)->title = MC_CAPTION(k_gtmain_mc_delete_replay_title);
                break;
            case 0:
            default:
                ((McScreenTitle *)g_gtos_mc_screen_desc)->title = k_gtos_mc_title_save_replay_jp;
                break;
            }
            mc_set_state(1);
            return 0;
        }
    }

    case 39: {
        int sel;
        mc_update_status();
        if (mc->status != 1) {
            mc_set_state(1);
            return 0;
        }
        sel = replay_name_input(menu + 2);
        switch (sel) {
        case -2:
            menu_play_sfx(3);
            if (mc->has_existing_file != 0) {
                mc_set_state(37);
                return 0;
            }
            mc_set_state(38);
            return 0;
        case -1:
            return 0;
        default:
            if (mc->replay_op == 0) {
                menu_play_sfx(5);
                mc_set_state(40);
                replay_dir_replace(mc->buf, name_input_buffer(), mc->replay_size_or_slot, mc->replay_index,
                    mc->car_id, mc->course, mc->run_mode, mc->time,
                    mc->exec_mode, mc->mode_detail);
                goto L_ret0;
            }
            menu_play_sfx(5);
            replay_dir_rename(mc->buf, name_input_buffer(), mc->replay_index);
            mc_set_state(38);
            return 0;
        }
    }

    case 40:
        mc_update_status();
        if (mc->status == 1) {
            mc_set_state(41);
            return 0;
        }
        mc_set_state(1);
        return 0;

    case 41:
        mc_update_status();
        if (mc->status != 1) {
            goto L_card_removed;
        }
        printf("read mem card dirent.\n");
        if (mc_read_dir_frames(mc->dirent_buf) == 0) {
            mc_set_state(47);
            return 0;
        }
        printf("mem card dirent ok.\n");
        if (mc->replay_op == 0) {
            if (mc->save_progress == -1) {
                int ok;
                if (mc->has_existing_file != 0) {
                    printf("stat id<%d> name<%s> block<%d>\n", mc->port, mc->filename, mc->blocks);
                    ok = mc_write_blocks(mc->port, mc->filename, mc->buf, mc->blocks);
                    printf("saved block %d\n", (unsigned char)g_gtos_gpu_pkt_pool1[0x10003]);
                } else {
                    ok = 1;
                }
                if (ok == 0) {
                    mc_set_state(47);
                    return 0;
                }
                mc->save_progress++;
                goto L_ret0;
            }
            {
                int sec_i;
                for (sec_i = 0; ; sec_i++) {
                    int fat = replay_fat_nth_sector(mc->buf, mc->replay_index, sec_i);
                    int sec;
                    if (fat < 0) {
                        break;
                    }
                    sec = fat + 47;
                    printf("write to FAT %d (%d)\n", fat, sec);
                    if (mc_write_raw_sector(mc_resolve_sector(mc->dirent_buf, mc->filename, sec),
                            mc->buf + 0x1780 + sec_i * 0x80) == 0) {
                        goto L_st47;
                    }
                }
            }
            printf("replay save\n");
        }
        replay_header_set_edc(mc->buf);
        printf("stat id<%d> name<%s> block<%d>\n", mc->port, mc->filename, mc->blocks);
        r = mc_write_frames(mc->port, mc->filename, mc->buf, 0, 47);
        printf("saved block %d\n", (unsigned char)g_gtos_gpu_pkt_pool1[0x10003]);
        if (r == 0) {
            mc_set_state(47);
            return 0;
        }
        mc_set_state(48);
        return 0;

    case 48:
        mc_update_status();
        if (mc_handle_prompt_answer(mc_choice_input_gtos(menu + 2, g_gtmain_mc_dialog_choices_1), 0, 3, 0, 5, -1, 4) < 0) {
            goto L_ret1;
        }
        goto L_ret0;

    case 47:
        mc_update_status();
        st = mc->status;
        if (st != 1) {
        L_chk_removed:
            if (st == 3) {
                goto L_card_removed;
            }
            goto L_ret0;
        }
        mc_disable_cancel();
        if (mc_handle_prompt_answer(mc_choice_input_gtos(menu + 2, g_gtmain_mc_dialog_choices_2), 0, 3, 40, 5, 0, 5) < 0) {
            goto L_ret1;
        }
        goto L_ret0;

    case 49:
        mc_update_status();
        if (mc->status == 1) {
            mc_set_state(50);
            return 0;
        }
        mc_set_state(1);
        return 0;

    case 50:
        mc_update_status();
        if (mc->status != 1) {
            goto L_st1;
        }
        printf("read mem card dirent.\n");
        if (mc_read_dir_frames(mc->dirent_buf) == 0) {
            mc_set_state(20);
            return 0;
        }
        printf("mem card dirent ok.\n");
        {
            int sec_i;
            for (sec_i = 0; ; sec_i++) {
                int fat = replay_fat_nth_sector(mc->buf, mc->replay_index, sec_i);
                int sec;
                if (fat < 0) {
                    break;
                }
                sec = fat + 47;
                printf("read from FAT %d (%d)\n", fat, sec);
                if (mc_read_raw_sector(mc_resolve_sector(mc->dirent_buf, mc->filename, sec),
                        mc->buf + 0x1780 + sec_i * 0x80) == 0) {
                    goto L_st20;
                }
            }
        }
        printf("replay load\n");
        if (load_replay(mc->buf, mc->replay_index, mc->replay_op == 4) != 0) {
            mc_set_state(21);
            return 0;
        }
        if (mc->replay_op == 4) {
            mc_set_state(19);
            return 0;
        }
        break;

    case 23:
        mc_update_status();
        if (mc->status == 1) {
            mc_set_state(24);
            return 0;
        }
        mc_set_state(1);
        return 0;

    case 24:
        mc_update_status();
        if (mc->status != 1) {
            mc_set_state(1);
            return 0;
        }
        if (mc_read_blocks(mc->port, mc->filename, mc->buf, mc->blocks) == 0) {
            mc_set_state(25);
            return 0;
        }
        if (setting_verify_edc(mc->buf) != 0) {
            mc_set_state(26);
            return 0;
        }
        mc_set_state(27);
        return 0;

    case 26:
        mc_update_status();
        if (mc->status != 1) {
            goto L_card_removed;
        }
        if (mc_handle_prompt_answer(mc_choice_input_gtos(menu + 2, g_gtmain_mc_dialog_choices_2), 0, 3, 33, 5, 0, 5) < 0) {
            goto L_ret1;
        }
        goto L_ret0;

    case 25:
        mc_update_status();
        if (mc->status != 1) {
            goto L_card_removed;
        }
        if (mc_handle_prompt_answer(mc_choice_input_gtos(menu + 2, g_gtmain_mc_dialog_choices_2), 0, 3, 1, 5, 0, 5) < 0) {
            goto L_ret1;
        }
        goto L_ret0;

    case 33:
        mc_update_status();
        if (mc->status == 1) {
            mc_set_state(34);
            return 0;
        }
        mc_set_state(1);
        return 0;

    case 34:
        mc_update_status();
        if (mc->status != 1) {
            goto L_card_removed;
        }
        printf("MAKE new setting file\n");
        mc_init_save_header();
        mc->replay_size_or_slot = 0;
        mc->has_existing_file = 0;
        mc_set_state(28);
        return 0;

    case 27: {
        mc_update_status();
#if defined(VERSION_US) || defined(VERSION_EU)
        ((McScreenTitle *)g_gtos_mc_screen_desc)->title = k_gtmain_mc_delete_setting_title + 23;
#else
        ((McScreenTitle *)g_gtos_mc_screen_desc)->title = k_gtmain_mc_save_setting_title;
#endif
        if (mc->status != 1) {
            mc_set_state(1);
            return 0;
        }
        r = setting_save_list_input(mc->buf, menu + 2);
        switch (r) {
        case -3:
            ((McScreenTitle *)g_gtos_mc_screen_desc)->title = k_gtmain_mc_delete_setting_title;
            goto L_ret0;
        case -2:
            menu_play_sfx(3);
            mc_set_state(0);
            return 0;
        case -1:
            return 0;
        default:
            menu_play_sfx(5);
            mc->replay_size_or_slot = r;
            mc->has_existing_file = 1;
            if (setting_slot_valid(r) != 0) {
                mc_set_state(28);
                return 0;
            }
            mc_set_state(36);
            return 0;
        }
    }

    case 28: {
        int sel;
        mc_update_status();
        if (mc->status != 1) {
            mc_set_state(1);
            return 0;
        }
        menu_set_footer_mode(20);
        sel = setting_name_input(menu + 2);
        switch (sel) {
        case -2:
            menu_play_sfx(3);
            if (mc->has_existing_file == 1) {
                mc_set_state(27);
                return 0;
            }
            mc_set_state(0);
            return 0;
        case -1:
            return 0;
        default:
            menu_play_sfx(5);
            setting_store_slot(mc->buf, mc->replay_size_or_slot);
            mc_set_state(29);
            return 0;
        }
    }

    case 29:
        mc_update_status();
        if (mc->status == 1) {
            mc_set_state(30);
            return 0;
        }
        mc_set_state(1);
        return 0;

    case 30:
        mc_update_status();
        if (mc->status != 1) {
            goto L_card_removed;
        }
        setting_update_edc(mc->buf);
        printf("stat id<%d> name<%s> block<%d>\n", mc->port, mc->filename, mc->blocks);
        r = mc_write_blocks(mc->port, mc->filename, mc->buf, mc->blocks);
        printf("saved block %d\n", (unsigned char)g_gtos_gpu_pkt_pool1[0x10003]);
        if (r == 0) {
            mc_set_state(32);
            return 0;
        }
        mc_set_state(31);
        return 0;

    case 31:
        mc_update_status();
        if (mc_handle_prompt_answer(mc_choice_input_gtos(menu + 2, g_gtmain_mc_dialog_choices_1), 0, 3, 0, 5, -1, 4) < 0) {
            goto L_ret1;
        }
        goto L_ret0;

    case 32:
        mc_update_status();
        st = mc->status;
        if (st != 1) {
            goto L_chk_removed;
        }
        mc_disable_cancel();
        if (mc_handle_prompt_answer(mc_choice_input_gtos(menu + 2, g_gtmain_mc_dialog_choices_2), 0, 3, 29, 5, 0, 5) < 0) {
            goto L_ret1;
        }
        goto L_ret0;

    case 35:
        mc_update_status();
        r = setting_load_list_input(menu + 2);
        if (r == -2) {
            menu_play_sfx(3);
            mc_set_state(0);
            return 0;
        }
        if (r == -1) {
            return 0;
        }
        menu_play_sfx(5);
        if (setting_load_slot(mc->buf, r) == 1) {
            mc_set_state(19);
            return 0;
        }
        mc_set_state(36);
        return 0;

    case 36:
        mc_update_status();
        if (mc_handle_prompt_answer(mc_choice_input_gtos(menu + 2, g_gtmain_mc_dialog_choices_1), 0, 3, 0, 5, -1, 4) < 0) {
            goto L_ret1;
        }
        goto L_ret0;

    case 15:
        mc_update_status();
        if (mc->status != 1) {
            mc_set_state(1);
            return 0;
        }
        if (mc_handle_prompt_answer(mc_choice_input_gtos(menu + 2, g_gtmain_mc_dialog_choices_2), 0, 3, 16, 5, 0, 5) < 0) {
            goto L_ret1;
        }
        goto L_ret0;

    case 16:
        mc_update_status();
        if (mc->status == 1) {
            mc_set_state(17);
            return 0;
        }
        mc_set_state(1);
        return 0;

    case 17:
        mc_update_status();
        if (mc->status != 1) {
            mc_set_state(1);
            return 0;
        }
        mc_clear_save_buffer();
        if (mc->mode == 1) {
            r = mc_read_frames(mc->port, mc->filename, mc->buf, 0, 47);
        } else {
            r = mc_read_blocks(mc->port, mc->filename, mc->buf, mc->blocks);
        }
        if (r == 0) {
            mc_set_state(20);
            return 0;
        }
        switch (mc->mode) {
        case 1:
            printf("replay load\n");
            if (replay_header_verify_edc(mc->buf) != 0) {
                mc_set_state(21);
                return 0;
            }
            mc_set_state(18);
            return 0;
        case 2:
            printf("setting load\n");
            if (setting_verify_edc(mc->buf) != 0) {
                mc_set_state(21);
                return 0;
            }
            mc_set_state(18);
            return 0;
        case 0:
        default:
            printf("game load\n");
            if (game_data_unpack(mc->buf + 0x200) == 0) {
                mc_set_state(21);
                return 0;
            }
            mc_set_state(18);
#if defined(VERSION_US) || defined(VERSION_EU)
            apply_volume();
            goto L_ret0;
#else
            return 0;
#endif
        }

    case 18:
        mc_update_status();
        if (mc->status != 1) {
            mc_set_state(1);
            return 0;
        }
        switch (mc->mode) {
        case 1:
            mc_set_state(38);
            return 0;
        case 2:
            mc_set_state(35);
            return 0;
        case 0:
        default:
            mc_set_state(19);
            return 0;
        }

    case 19:
        mc_update_status();
        if (mc_handle_prompt_answer(mc_choice_input_gtos(menu + 2, g_gtmain_mc_dialog_choices_1), 0, 3, 0, 5, -1, 4) < 0) {
            goto L_ret1;
        }
        goto L_ret0;

    case 20:
    case 21:
        mc_update_status();
        if (mc->status != 1) {
            goto L_card_removed;
        }
        if (mc_handle_prompt_answer(mc_choice_input_gtos(menu + 2, g_gtmain_mc_dialog_choices_2), 0, 3, 1, 5, 0, 5) < 0) {
            goto L_ret1;
        }
        goto L_ret0;

    case 10:
        mc_update_status();
        if (mc->status != 1) {
            mc_set_state(1);
            return 0;
        }
        if (mc_handle_prompt_answer(mc_choice_input_gtos(menu + 2, g_gtmain_mc_dialog_choices_2), 0, 3, 11, 5, 0, 5) < 0) {
            goto L_ret1;
        }
        goto L_ret0;

    case 11:
        mc_update_status();
        if (mc->status == 1) {
            mc_set_state(12);
            return 0;
        }
        mc_set_state(1);
        return 0;

    case 12:
        mc_update_status();
        if (mc->status != 1) {
            goto L_card_removed;
        }
        printf("stat id<%d> name<%s> block<%d>\n", mc->port, mc->filename, mc->blocks);
        r = mc_write_blocks(mc->port, mc->filename, mc->buf, mc->blocks);
        printf("saved block %d\n", (unsigned char)g_gtos_gpu_pkt_pool1[0x10003]);
        if (r == 0) {
            mc_set_state(14);
            return 0;
        }
        mc_set_state(13);
        return 0;

    case 13:
        mc_update_status();
        if (mc_handle_prompt_answer(mc_choice_input_gtos(menu + 2, g_gtmain_mc_dialog_choices_1), 0, 3, 0, 5, -1, 4) < 0) {
            goto L_ret1;
        }
        goto L_ret0;

    case 14:
        mc_update_status();
        if (mc->status != 1) {
            goto L_card_removed;
        }
        mc_disable_cancel();
        if (mc_handle_prompt_answer(mc_choice_input_gtos(menu + 2, g_gtmain_mc_dialog_choices_2), 0, 3, 1, 5, 0, 5) < 0) {
            goto L_ret1;
        }
        goto L_ret0;

    case 5:
        mc_update_status();
        if (mc->status != 5) {
            mc_set_state(1);
            return 0;
        }
        if (mc_handle_prompt_answer(mc_choice_input_gtos(menu + 2, g_gtmain_mc_dialog_choices_3), 0, 3, 7, 5, 0, 5) < 0) {
            goto L_ret1;
        }
        goto L_ret0;

    case 7:
        mc_update_status();
        if (mc->status == 5) {
            mc_set_state(8);
            return 0;
        }
        mc_set_state(1);
        return 0;

    case 8:
        mc_update_status();
        if (mc->status == 5 && mc_format_card(mc->port) == 0) {
            mc_set_state(9);
            return 0;
        }
        mc_set_state(1);
        return 0;

    case 9:
        mc_update_status();
        if (mc->status != 5) {
            goto L_card_removed;
        }
        if (mc_handle_prompt_answer(mc_choice_input_gtos(menu + 2, g_gtmain_mc_dialog_choices_1), 0, 3, 0, 5, -1, 4) < 0) {
            goto L_ret1;
        }
        goto L_ret0;

    L_check_card:
        mc_update_status();
        if (mc->status != expected) {
            goto L_st1;
        }
        if (mc_handle_prompt_answer(mc_choice_input_gtos(menu + 2, g_gtmain_mc_dialog_choices_1), 0, 3, 0, 5, -1, 4) < 0) {
            goto L_ret1;
        }
        goto L_ret0;

    L_st47:
        mc_set_state(47);
        return 0;

    L_st20:
        mc_set_state(20);
        return 0;

    L_st1:
        mc_set_state(1);
    L_ret0:
        return 0;

    default:
    L_ret1:
        return 1;
    }

    menu_push_screen((char *)k_gtos_replay_launch_screen_desc);
    return 3;
}

#if defined(VERSION_US) || defined(VERSION_EU)
int mc_screen_draw(char *ot, int x, int y, int state, int bright)
{
    struct MemoryCardState *mc = (struct MemoryCardState *)g_gtos_mc_op_ctx;
    Rect rect;
    int help_color = 0;
    int title_x = 160;
    int title_y = 74;
    int show_slot = 1;
    int help_idx = -1;
    int fade = bright;
    int w;

    switch (((struct MemoryCardState *)g_gtos_mc_op_ctx)->state) {
    case 0:
        mc_dialog_draw_line(ot, x, y, MC_STR(0xcc), bright);
        choice_draw(ot, g_gtmain_mc_dialog_choices_0, x + 160, y + 190, bright, 1, 0, 0);
        help_idx = g_gtmain_mc_dialog_choices_0[12];
        help_color = (menu_pulse_channel(0, fade) & 0xff) << 16;
        show_slot = 0;
        break;
    case 1:
        if (mc->wait_cnt > 0) {
            mc->wait_cnt--;
            break;
        }
        mc_dialog_draw_line(ot, x, y, MC_STR(0x131), bright);
        break;
    case 3:
        mc_dialog_draw_line(ot, x, y, MC_STR(0x169), bright);
        choice_draw(ot, g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = g_gtmain_mc_dialog_choices_1[12];
        help_color = menu_pulse_channel(0, fade) & 0xff;
        break;
    case 2:
        mc_dialog_draw_line(ot, x, y, MC_STR(0x147), bright);
        choice_draw(ot, g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 1, 0, 0);
        help_idx = g_gtmain_mc_dialog_choices_1[12];
        help_color = (menu_pulse_channel(0, fade) & 0xff) << 16;
        break;
    case 4:
        mc_dialog_draw_line(ot, x, y, MC_STR(0x206), bright);
        choice_draw(ot, g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 1, 0, 0);
        help_idx = g_gtmain_mc_dialog_choices_1[12];
        help_color = (menu_pulse_channel(0, fade) & 0xff) << 16;
        break;
    case 10:
        mc_dialog_draw_two_lines_us(ot, x, y, MC_STR(0x26e), MC_STR(0x28d), bright);
        choice_draw(ot, g_gtmain_mc_dialog_choices_2, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = g_gtmain_mc_dialog_choices_2[12];
        help_color = menu_pulse_channel(0, fade) & 0xff;
        break;
    case 11:
    case 12:
        mc_dialog_draw_two_lines_us(ot, x, y, MC_STR(0x2a5), MC_STR(0x49e), bright);
        break;
    case 13:
        mc_dialog_draw_line(ot, x, y, MC_STR(0x2c0), bright);
        choice_draw(ot, g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 1, 0, 0);
        help_idx = g_gtmain_mc_dialog_choices_1[12];
        help_color = (menu_pulse_channel(0, fade) & 0xff) << 16;
        break;
    case 14:
    case 32:
    case 47:
        mc_dialog_draw_two_lines_us(ot, x, y, MC_STR(0x22d), MC_STR(0x251), bright);
        choice_draw(ot, g_gtmain_mc_dialog_choices_2, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = g_gtmain_mc_dialog_choices_2[12];
        help_color = menu_pulse_channel(0, fade) & 0xff;
        break;
    case 22: {
        char *msg;
        switch (mc->mode) {
        case 1:
            msg = MC_STR(0x339);
            break;
        case 2:
            msg = MC_STR(0x357);
            break;
        default:
            msg = MC_STR(0x379);
            break;
        }
        mc_dialog_draw_line(ot, x, y, msg, bright);
        choice_draw(ot, g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 1, 0, 0);
        help_idx = g_gtmain_mc_dialog_choices_1[12];
        help_color = (menu_pulse_channel(0, fade) & 0xff) << 16;
        break;
    }
    case 15:
        mc_dialog_draw_line(ot, x, y, MC_STR(0x31b), bright);
        choice_draw(ot, g_gtmain_mc_dialog_choices_2, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = g_gtmain_mc_dialog_choices_2[12];
        help_color = menu_pulse_channel(0, fade) & 0xff;
        break;
    case 16:
    case 17:
    case 18:
        if (mc->mode == 0) {
            mc_dialog_draw_two_lines_us(ot, x, y, MC_STR(0x430), MC_STR(0x49e), bright);
        } else {
            mc_dialog_draw_two_lines_us(ot, x, y, MC_STR(0x47e), MC_STR(0x49e), bright);
        }
        break;
    case 19:
        mc_dialog_draw_line(ot, x, y, MC_STR(0x447), bright);
        choice_draw(ot, g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 1, 0, 0);
        help_idx = g_gtmain_mc_dialog_choices_1[12];
        help_color = (menu_pulse_channel(0, fade) & 0xff) << 16;
        break;
    case 20:
        mc_dialog_draw_two_lines_us(ot, x, y, MC_STR(0x394), MC_STR(0x417), bright);
        choice_draw(ot, g_gtmain_mc_dialog_choices_2, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = g_gtmain_mc_dialog_choices_2[12];
        help_color = menu_pulse_channel(0, fade) & 0xff;
        break;
    case 21: {
        char *msg;
        switch (mc->mode) {
        case 1:
            msg = MC_STR(0x3b4);
            break;
        case 2:
            msg = MC_STR(0x3d8);
            break;
        default:
            msg = MC_STR(0x3fb);
            break;
        }
        mc_dialog_draw_two_lines_us(ot, x, y, msg, MC_STR(0x417), bright);
        choice_draw(ot, g_gtmain_mc_dialog_choices_2, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = g_gtmain_mc_dialog_choices_2[12];
        help_color = menu_pulse_channel(0, fade) & 0xff;
        break;
    }
    case 7:
    case 8:
        mc_dialog_draw_two_lines_us(ot, x, y, MC_STR(0x1c7), MC_STR(0x49e), bright);
        break;
    case 9:
        mc_dialog_draw_line(ot, x, y, MC_STR(0x1de), bright);
        choice_draw(ot, g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = g_gtmain_mc_dialog_choices_1[12];
        help_color = menu_pulse_channel(0, fade) & 0xff;
        break;
    case 5:
        mc_dialog_draw_two_lines_us(ot, x, y, MC_STR(0x186), MC_STR(0x1ab), bright);
        choice_draw(ot, g_gtmain_mc_dialog_choices_3, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = g_gtmain_mc_dialog_choices_3[12];
        help_color = menu_pulse_channel(0, fade) & 0xff;
        break;
    case 6:
        mc_dialog_draw_line(ot, x, y, MC_STR(0x186), bright);
        choice_draw(ot, g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 1, 0, 0);
        help_idx = g_gtmain_mc_dialog_choices_1[12];
        help_color = (menu_pulse_channel(0, fade) & 0xff) << 16;
        break;
    case 29:
    case 30:
    case 33:
    case 34:
        mc_dialog_draw_two_lines_us(ot, x, y, MC_STR(0x2a5), MC_STR(0x49e), bright);
        break;
    case 23:
    case 24:
        mc_dialog_draw_two_lines_us(ot, x, y, MC_STR(0x4c7), MC_STR(0x49e), bright);
        break;
    case 26:
        mc_dialog_draw_two_lines_us(ot, x, y, MC_STR(0x568), MC_STR(0x5a6), bright);
        choice_draw(ot, g_gtmain_mc_dialog_choices_2, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = g_gtmain_mc_dialog_choices_2[12];
        help_color = menu_pulse_channel(0, fade) & 0xff;
        break;
    case 25: {
        char *msg;
        switch (mc->mode) {
        case 1:
            msg = MC_STR(0x4de);
            break;
        case 2:
            msg = MC_STR(0x4f9);
            break;
        default:
            msg = MC_STR(0x51c);
            break;
        }
        mc_dialog_draw_two_lines_us(ot, x, y, msg, MC_STR(0x538), bright);
        choice_draw(ot, g_gtmain_mc_dialog_choices_2, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = g_gtmain_mc_dialog_choices_2[12];
        help_color = menu_pulse_channel(0, fade) & 0xff;
        break;
    }
    case 31:
        mc_dialog_draw_line(ot, x, y, MC_STR(0x2c0), bright);
        choice_draw(ot, g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 1, 0, 0);
        help_idx = g_gtmain_mc_dialog_choices_1[12];
        help_color = (menu_pulse_channel(0, fade) & 0xff) << 16;
        break;
    case 27:
        title_x = 160;
        title_y = -32;
        MC_DRAW_27(mc->buf, ot, x, y, state, bright);
        break;
    case 28:
        title_x = 160;
        title_y = -32;
        MC_DRAW_28(ot, x, y, state, bright);
        break;
    case 35:
        title_x = 256;
        title_y = 28;
        MC_DRAW_35(ot, x, y, state, bright);
        break;
    case 36:
        mc_dialog_draw_line(ot, x, y, MC_STR(0x472), bright);
        choice_draw(ot, g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 1, 0, 0);
        help_idx = g_gtmain_mc_dialog_choices_1[12];
        help_color = (menu_pulse_channel(0, fade) & 0xff) << 16;
        break;
    case 49:
    case 50:
        mc_dialog_draw_two_lines_us(ot, x, y, MC_STR(0x430), MC_STR(0x49e), bright);
        break;
    case 42:
    case 43:
        mc_dialog_draw_two_lines_us(ot, x, y, MC_STR(0x4c7), MC_STR(0x49e), bright);
        break;
    case 37:
        mc_draw_replay_blocks(ot + 4, x, y, state, bright);
        break;
    case 38:
        title_x = 160;
        title_y = -32;
        replay_list_draw(ot + 4, x, y, state, bright, mc->replay_op, 1);
        break;
    case 39:
        title_x = 160;
        title_y = -32;
        mc_edit_field_draw(ot + 4, x, y, state, bright);
        break;
    case 40:
    case 41:
        switch (mc->replay_op) {
        case 2:
            mc_dialog_draw_two_lines_us(ot, x, y, MC_STR(0x61b), MC_STR(0x49e), bright);
            break;
        case 1:
            mc_dialog_draw_two_lines_us(ot, x, y, MC_STR(0x603), MC_STR(0x49e), bright);
            break;
        default:
            mc_dialog_draw_two_lines_us(ot, x, y, MC_STR(0x2a5), MC_STR(0x49e), bright);
            if (mc->save_progress >= 0) {
                char buf[256];
                int w;
                bmp_font_set_color(pack_gray_rgb(bright >> 1));
                bmp_font_select(1);
                font_set_code(0);
                crt_sprintf_gtos_alias(buf, "%d sector saved.\n", mc->save_progress + 1);
                w = font_text_width_spaced(1, buf, 0);
                w = (w >> 1) - 160;
                draw_text_kerned(ot, x - w, y + 194, buf, 0);
            }
            break;
        }
        break;
    case 48:
        switch (mc->replay_op) {
        case 2:
            mc_dialog_draw_line(ot, x, y, MC_STR(0x2d8), bright);
            break;
        case 1:
            mc_dialog_draw_line(ot, x, y, MC_STR(0x2f1), bright);
            break;
        default:
            mc_dialog_draw_line(ot, x, y, MC_STR(0x2c0), bright);
            break;
        }
        choice_draw(ot, g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 1, 0, 0);
        help_idx = g_gtmain_mc_dialog_choices_1[12];
        help_color = (menu_pulse_channel(0, fade) & 0xff) << 16;
        break;
    case 44:
        mc_dialog_draw_two_lines_us(ot, x, y, MC_STR(0x58b), MC_STR(0x5a6), bright);
        choice_draw(ot, g_gtmain_mc_dialog_choices_2, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = g_gtmain_mc_dialog_choices_2[12];
        help_color = menu_pulse_channel(0, fade) & 0xff;
        break;
    case 45:
    case 46:
        mc_dialog_draw_two_lines_us(ot, x, y, MC_STR(0x5df), MC_STR(0x49e), bright);
        break;
    }

    if (show_slot) {
        char *slot_str = MC_STR(0xb7);
        if (mc->port == 0) {
            slot_str = MC_STR(0xa2);
        }
        bmp_font_select(2);
        font_set_code(2);
        bmp_font_set_color(pack_gray_rgb(bright >> 1));
        w = kanji_string_width_west(slot_str);
        draw_kanji_string_west(ot, x + title_x - (w >> 1), y + title_y, slot_str);
    }

    if (help_idx >= 0) {
        int off;
        int hx;
        bmp_font_select(2);
        font_set_code(2);
        bmp_font_set_color(pack_gray_rgb(bright >> 1));
        w = kanji_string_width_west(mc->help_msgs[help_idx]);
        off = (w >> 1) - 160;
        hx = x - off;
        draw_kanji_string_west(ot, hx, y + 171, mc->help_msgs[help_idx]);
        rect = mc_make_rect(hx, y + 175, hx + w - 1, y + 187);
        add_rect_f4(ot, &rect, help_color | 0x02000000);
        add_draw_mode(ot, 512);
    }

    mc_call_draw_callback(mc->draw_func, ot + 16, x, y, bright);
    {
        int r = 63;
        int g = 12;
        int b = 0;
        if (mc->is_load == 1) {
            r = 0;
            g = 36;
            b = 95;
        }
        draw_gradient_rect(ot + 16000, x, y, 320, 240, bright, 0, 0, 0, r, g, b);
    }
    return 0;
}
#else
int mc_screen_draw(char *ot, int x, int y, int state, int bright)
{
    struct MemoryCardState *mc = (struct MemoryCardState *)g_gtos_mc_op_ctx;
    Rect rect;
    int help_color = 0;
    int title_x = 160;
    int title_y = 74;
    int show_slot = 1;
    int help_idx = -1;
    int fade = bright;
    int w;

    switch (((struct MemoryCardState *)g_gtos_mc_op_ctx)->state) {
    case 0:
        mc_draw_notice(ot, x, y, k_gtos_mc_jp_str_select_slot_prompt);
        choice_draw(ot, g_gtmain_mc_dialog_choices_0, x + 160, y + 190, bright, 1, 0, 0);
        help_idx = g_gtmain_mc_dialog_sel_0;
        help_color = (menu_pulse_channel(0, fade) & 0xff) << 16;
        show_slot = 0;
        break;
    case 1:
        if (mc->wait_cnt > 0) {
            mc->wait_cnt--;
            break;
        }
        mc_draw_notice(ot, x, y, k_gtos_mc_jp_str_searching);
        break;
    case 3:
        mc_draw_notice(ot, x, y, k_gtos_mc_jp_str_card_corrupted);
        choice_draw(ot, g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = g_gtmain_mc_dialog_sel_1;
        help_color = menu_pulse_channel(0, fade) & 0xff;
        break;
    case 2:
        mc_draw_notice(ot, x, y, k_gtos_mc_jp_str_no_card);
        choice_draw(ot, g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 1, 0, 0);
        help_idx = g_gtmain_mc_dialog_sel_1;
        help_color = (menu_pulse_channel(0, fade) & 0xff) << 16;
        break;
    case 4:
        mc_draw_notice(ot, x, y, k_gtos_mc_jp_str_insufficient_blocks);
        choice_draw(ot, g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 1, 0, 0);
        help_idx = g_gtmain_mc_dialog_sel_1;
        help_color = (menu_pulse_channel(0, fade) & 0xff) << 16;
        break;
    case 10:
        mc_draw_two_line_notice(ot, x, y, k_gtos_mc_jp_str_game_data_exists, k_gtos_mc_jp_str_overwrite_confirm);
        choice_draw(ot, g_gtmain_mc_dialog_choices_2, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = g_gtmain_mc_dialog_sel_2;
        help_color = menu_pulse_channel(0, fade) & 0xff;
        break;
    case 11:
    case 12:
        mc_draw_two_line_notice(ot, x, y, k_gtos_mc_jp_str_saving, k_gtos_mc_jp_str_do_not_remove_card);
        break;
    case 14:
    case 32:
    case 47:
        mc_draw_two_line_notice(ot, x, y, k_gtos_mc_jp_str_save_failed, k_gtos_mc_jp_str_save_again_confirm);
        choice_draw(ot, g_gtmain_mc_dialog_choices_2, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = g_gtmain_mc_dialog_sel_2;
        help_color = menu_pulse_channel(0, fade) & 0xff;
        break;
    case 22: {
        char *msg;
        switch (mc->mode) {
        case 1:
            msg = k_gtos_mc_jp_str_no_replay_data;
            break;
        case 2:
            msg = k_gtos_mc_jp_str_no_setting_data;
            break;
        default:
            msg = k_gtos_mc_jp_str_no_game_data;
            break;
        }
        mc_draw_notice(ot, x, y, msg);
        choice_draw(ot, g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 1, 0, 0);
        help_idx = g_gtmain_mc_dialog_sel_1;
        help_color = (menu_pulse_channel(0, fade) & 0xff) << 16;
        break;
    }
    case 15:
        mc_draw_notice(ot, x, y, k_gtos_mc_jp_str_load_confirm);
        choice_draw(ot, g_gtmain_mc_dialog_choices_2, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = g_gtmain_mc_dialog_sel_2;
        help_color = menu_pulse_channel(0, fade) & 0xff;
        break;
    case 16:
    case 17:
    case 18:
        if (mc->mode == 0) {
            mc_draw_two_line_notice(ot, x, y, k_gtos_mc_jp_str_loading, k_gtos_mc_jp_str_do_not_remove_card);
        } else {
            mc_draw_two_line_notice(ot, x, y, k_gtos_mc_jp_str_checking_card, k_gtos_mc_jp_str_do_not_remove_card);
        }
        break;
    case 19:
        mc_draw_notice(ot, x, y, k_gtos_mc_jp_str_load_complete);
        choice_draw(ot, g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 1, 0, 0);
        help_idx = g_gtmain_mc_dialog_sel_1;
        help_color = (menu_pulse_channel(0, fade) & 0xff) << 16;
        break;
    case 20:
        mc_draw_two_line_notice(ot, x, y, k_gtos_mc_jp_str_load_failed, k_gtos_mc_jp_str_load_again_confirm);
        choice_draw(ot, g_gtmain_mc_dialog_choices_2, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = g_gtmain_mc_dialog_sel_2;
        help_color = menu_pulse_channel(0, fade) & 0xff;
        break;
    case 21: {
        char *msg;
        switch (mc->mode) {
        case 1:
            msg = k_gtos_mc_jp_str_replay_data_invalid;
            break;
        case 2:
            msg = k_gtos_mc_jp_str_setting_data_invalid;
            break;
        default:
            msg = k_gtos_mc_jp_str_game_data_invalid;
            break;
        }
        mc_draw_two_line_notice(ot, x, y, msg, k_gtos_mc_jp_str_load_again_confirm);
        choice_draw(ot, g_gtmain_mc_dialog_choices_2, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = g_gtmain_mc_dialog_sel_2;
        help_color = menu_pulse_channel(0, fade) & 0xff;
        break;
    }
    case 7:
    case 8:
        mc_draw_two_line_notice(ot, x, y, k_gtos_mc_jp_str_formatting, k_gtos_mc_jp_str_do_not_remove_card);
        break;
    case 9:
        mc_draw_notice(ot, x, y, k_gtos_mc_jp_str_format_failed);
        choice_draw(ot, g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = g_gtmain_mc_dialog_sel_1;
        help_color = menu_pulse_channel(0, fade) & 0xff;
        break;
    case 5:
        mc_draw_two_line_notice(ot, x, y, k_gtos_mc_jp_str_card_unformatted, k_gtos_mc_jp_str_format_confirm);
        choice_draw(ot, g_gtmain_mc_dialog_choices_3, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = g_gtmain_mc_dialog_sel_3;
        help_color = menu_pulse_channel(0, fade) & 0xff;
        break;
    case 6:
        mc_draw_notice(ot, x, y, k_gtos_mc_jp_str_card_unformatted);
        choice_draw(ot, g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 1, 0, 0);
        help_idx = g_gtmain_mc_dialog_sel_1;
        help_color = (menu_pulse_channel(0, fade) & 0xff) << 16;
        break;
    case 29:
    case 30:
    case 33:
    case 34:
        mc_draw_two_line_notice(ot, x, y, k_gtos_mc_jp_str_saving, k_gtos_mc_jp_str_do_not_remove_card);
        break;
    case 23:
    case 24:
        mc_draw_two_line_notice(ot, x, y, k_gtos_mc_jp_str_checking_data, k_gtos_mc_jp_str_do_not_remove_card);
        break;
    case 26:
        mc_draw_two_line_notice(ot, x, y, k_gtos_mc_jp_str_setting_data_corrupt, k_gtos_mc_jp_str_overwrite_as_new_confirm);
        choice_draw(ot, g_gtmain_mc_dialog_choices_2, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = g_gtmain_mc_dialog_sel_2;
        help_color = menu_pulse_channel(0, fade) & 0xff;
        break;
    case 25: {
        char *msg;
        switch (mc->mode) {
        case 1:
            msg = k_gtos_mc_jp_str_replay_data_error;
            break;
        case 2:
            msg = k_gtos_mc_jp_str_setting_data_error;
            break;
        default:
            msg = k_gtos_mc_jp_str_game_data_error;
            break;
        }
        mc_draw_two_line_notice(ot, x, y, msg, k_gtos_mc_jp_str_recheck_confirm);
        choice_draw(ot, g_gtmain_mc_dialog_choices_2, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = g_gtmain_mc_dialog_sel_2;
        help_color = menu_pulse_channel(0, fade) & 0xff;
        break;
    }
    case 27:
        title_x = 256;
        title_y = 28;
        setting_save_list_draw_us(mc->buf, ot, x, y, state, bright);
        break;
    case 28:
        title_x = 256;
        title_y = 28;
        mc_edit_field_draw(ot, x, y, state, bright);
        break;
    case 35:
        title_x = 256;
        title_y = 28;
        setting_load_list_draw(ot, x, y, state, bright);
        break;
    case 36:
        mc_draw_notice(ot, x, y, k_gtos_mc_jp_str_cancelled);
        choice_draw(ot, g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 1, 0, 0);
        help_idx = g_gtmain_mc_dialog_sel_1;
        help_color = (menu_pulse_channel(0, fade) & 0xff) << 16;
        break;
    case 49:
    case 50:
        mc_draw_two_line_notice(ot, x, y, k_gtos_mc_jp_str_loading, k_gtos_mc_jp_str_do_not_remove_card);
        break;
    case 42:
    case 43:
        mc_draw_two_line_notice(ot, x, y, k_gtos_mc_jp_str_checking_data, k_gtos_mc_jp_str_do_not_remove_card);
        break;
    case 37:
        mc_draw_replay_blocks_jp(ot + 4, x, y, state, bright);
        break;
    case 38:
        title_x = 256;
        title_y = 42;
        replay_list_draw(ot + 4, x, y, state, bright, mc->replay_op, 1);
        break;
    case 39:
        title_x = 256;
        title_y = 42;
        replay_name_draw(ot + 4, x, y, state, bright);
        break;
    case 40:
    case 41:
        switch (mc->replay_op) {
        case 2:
            mc_draw_two_line_notice(ot, x, y, k_gtos_mc_jp_str_renaming, k_gtos_mc_jp_str_do_not_remove_card);
            break;
        case 1:
            mc_draw_two_line_notice(ot, x, y, k_gtos_mc_jp_str_deleting, k_gtos_mc_jp_str_do_not_remove_card);
            break;
        default:
            mc_draw_two_line_notice(ot, x, y, k_gtos_mc_jp_str_saving, k_gtos_mc_jp_str_do_not_remove_card);
            if (mc->save_progress >= 0) {
                char buf[256];
                int w;
                bmp_font_set_color(pack_gray_rgb(bright >> 1));
                bmp_font_select(1);
                font_set_code(0);
                crt_sprintf_gtos_alias(buf, "%d sector saved.\n", mc->save_progress + 1);
                w = font_text_width_spaced(1, buf, 0);
                w = (w >> 1) - 160;
                draw_text_kerned(ot, x - w, y + 194, buf, 0);
            }
            break;
        }
        break;
    case 48:
        switch (mc->replay_op) {
        case 2:
            mc_draw_notice(ot, x, y, k_gtos_mc_rename_complete_status_jp);
            break;
        case 1:
            mc_draw_notice(ot, x, y, k_gtos_mc_jp_str_delete_complete);
            break;
        default:
            mc_draw_notice(ot, x, y, k_gtos_mc_jp_str_save_complete);
            break;
        }
        choice_draw(ot, g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 1, 0, 0);
        help_idx = g_gtmain_mc_dialog_sel_1;
        help_color = (menu_pulse_channel(0, fade) & 0xff) << 16;
        break;
    case 13:
    case 31:
        mc_draw_notice(ot, x, y, k_gtos_mc_jp_str_save_complete);
        choice_draw(ot, g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 1, 0, 0);
        help_idx = g_gtmain_mc_dialog_sel_1;
        help_color = (menu_pulse_channel(0, fade) & 0xff) << 16;
        break;
    case 44:
        mc_draw_two_line_notice(ot, x, y, k_gtos_mc_jp_str_replay_data_corrupt, k_gtos_mc_jp_str_overwrite_as_new_confirm);
        choice_draw(ot, g_gtmain_mc_dialog_choices_2, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = g_gtmain_mc_dialog_sel_2;
        help_color = menu_pulse_channel(0, fade) & 0xff;
        break;
    case 45:
    case 46:
        mc_draw_two_line_notice(ot, x, y, k_gtos_mc_jp_str_deleting_corrupt_data, k_gtos_mc_jp_str_do_not_remove_card);
        break;
    }

    if (show_slot) {
#ifdef GTMAIN_EXTERNAL_MC_STRINGS
        int port = mc->port;
        char *slot_str;
        __asm__("lui %0, %%hi(k_gtos_mc_jp_str_card2)" : "=r"(slot_str) : "r"(port));
        __asm__("addiu %0, %0, %%lo(k_gtos_mc_jp_str_card2)" : "=r"(slot_str) : "0"(slot_str));
        if (port == 0) {
#else
        char *slot_str = k_gtos_mc_jp_str_card2;
        if (mc->port == 0) {
#endif
            slot_str = k_gtos_mc_jp_str_card1;
        }
        w = kanji_string_width(slot_str);
        draw_kanji_string(ot, x + title_x - (w >> 1), y + title_y, slot_str);
    }

    if (help_idx >= 0) {
        int off;
        int hx;
        w = kanji_string_width(mc->help_msgs[help_idx]);
        off = (w >> 1) - 160;
        hx = x - off;
        draw_kanji_string(ot, hx, y + 176, mc->help_msgs[help_idx]);
        rect = mc_make_rect(hx, y + 176, hx + w - 1, y + 187);
        add_rect_f4(ot, &rect, help_color | 0x02000000);
        add_draw_mode(ot, 512);
    }

    mc_call_draw_callback(mc->draw_func, ot + 16, x, y, bright);
    {
        int r = 63;
        int g = 12;
        int b = 0;
        if (mc->is_load == 1) {
            r = 0;
            g = 36;
            b = 95;
        }
        draw_gradient_rect(ot + 16000, x, y, 320, 240, bright, 0, 0, 0, r, g, b);
    }
    return 0;
}
#endif

int mc_screen_enter_us(void)
{
    *(char *)&g_gtmain_mc_slot_change_active = 0;
    mc_init_save_header();
    if (g_gtmain_mc_load_mode_flag == 0) {
        printf("===SAVE==================================================================\n");
        switch (g_gtmain_mc_file_category) {
        case 2:
            printf("---- setting ----\n");
            g_gtos_mc_screen_title_ptr = k_gtmain_mc_save_setting_title;
            g_gtos_mc_screen_flags_hi = 0;
            g_gtos_mc_screen_mode_id = 5;
            break;
        case 1:
            printf("---- replay ----\n");
            switch (*(char *)&g_gtmain_mc_replay_submode) {
            case 2:
                g_gtos_mc_screen_title_ptr = MC_CAPTION(k_gtmain_mc_edit_replay_title);
                break;
            case 1:
                g_gtos_mc_screen_title_ptr = MC_CAPTION(k_gtmain_mc_delete_replay_title);
                break;
            case 0:
                g_gtos_mc_screen_title_ptr = k_gtos_mc_title_save_replay_jp;
                break;
            }
            g_gtos_mc_screen_flags_hi = 2;
            g_gtos_mc_screen_mode_id = 15;
            break;
        case 0:
        default:
            printf("---- game ----\n");
            g_gtos_mc_screen_title_ptr = k_gtmain_mc_save_game_label;
            g_gtos_mc_screen_flags_hi = 2;
            g_gtos_mc_screen_mode_id = 5;
            break;
        }
    } else {
        printf("===LOAD===================================================================\n");
        switch (g_gtmain_mc_file_category) {
        case 1:
            switch (*(char *)&g_gtmain_mc_replay_submode) {
            case 4:
                printf("---- replay ----\n");
                g_gtos_mc_screen_title_ptr = k_gtos_mc_title_load_ghost_jp;
                g_gtos_mc_screen_flags_hi = 2;
                g_gtos_mc_screen_mode_id = 15;
                break;
            case 3:
            default:
                printf("---- replay ----\n");
                g_gtos_mc_screen_title_ptr = k_gtos_mc_title_load_replay_jp;
                g_gtos_mc_screen_flags_hi = 2;
                g_gtos_mc_screen_mode_id = 15;
                break;
            }
            break;
        case 2:
            printf("---- setting ----\n");
            g_gtos_mc_screen_title_ptr = k_gtmain_mc_load_setting_title;
            g_gtos_mc_screen_flags_hi = 0;
            g_gtos_mc_screen_mode_id = 5;
            break;
        case 0:
        default:
            printf("---- game ----\n");
            g_gtos_mc_screen_title_ptr = k_gtmain_mc_load_game_label;
            g_gtos_mc_screen_flags_hi = 2;
            g_gtos_mc_screen_mode_id = 5;
            break;
        }
    }
    mc_set_state(0);
    return 0;
}
