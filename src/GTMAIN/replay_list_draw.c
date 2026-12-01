#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_jp_str_800932FC[];
extern char g_jp_str_8009331C[];
#endif
typedef struct {
    short count;
    signed char id[24];
    unsigned char kind[24];
    short x[24];
    short y[24];
} Panel;

extern char g_gtmain_mc_replay_list_menu[];
extern signed char g_gtmain_replay_list_delete_active;
extern int g_gtmain_menu_runner_ptr;
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_loc_string_block[];
#endif
void scroll_menu_draw();
int menu_gray_color();
int menu_pulse_channel_gtmain();
int draw_spaced_text(int, int, int, int, int);
void gtmain_replay_usage_bar_draw();
void mc_replay_entry_draw();
void mc_replay_action_draw();
void font_set_face();
void font_set_mode();
void font_set_tint();

void mc_draw_replay_list(int ot, int x, int y, int state, int fade, int replay_op, int show_size)
{
    Panel layout;
    signed char *idx;
#if !defined(VERSION_US) && !defined(VERSION_EU)
    unsigned char *alpha;
#endif
    Panel *lp;
    int i;
    int pad;
    int show_delete_prompt;
    char *prompt;

#if defined(VERSION_US) || defined(VERSION_EU)
    prompt = g_gtmain_loc_string_block + 0x135c;
#else
    prompt = g_jp_str_800932FC;
#endif
    pad = g_gtmain_menu_runner_ptr;
    show_delete_prompt = 0;
    lp = &layout;
    scroll_menu_draw(ot, g_gtmain_mc_replay_list_menu, x + 160, y + 62, state, fade, 1, lp);
    font_set_mode(2);
#if defined(VERSION_US) || defined(VERSION_EU)
    i = 0;
    idx = layout.id;
#else
    idx = layout.id;
    alpha = layout.kind;
    i = 0;
#endif
    for (;;) {
        int selected;
        if (*idx < 0)
            break;
        if (*idx == g_gtmain_mc_replay_list_menu[1]) {
            selected = 1;
#if defined(VERSION_US) || defined(VERSION_EU)
            font_set_mode(2);
            font_set_face(2);
            font_set_tint(menu_gray_color(fade >> 1));
#endif
            mc_replay_action_draw(ot, x + 160, y + 210, *idx, replay_op);
        } else {
            selected = 0;
        }
#if !defined(VERSION_US) && !defined(VERSION_EU)
        mc_replay_entry_draw(ot + 4, lp->x[i], lp->y[i], *alpha, *idx, selected, replay_op, show_size);
        idx++;
        alpha++;
#else
        mc_replay_entry_draw(ot + 4, layout.x[i], layout.y[i], layout.kind[i], *idx, selected, replay_op, show_size);
        idx++;
#endif
        i++;
    }
    if ((replay_op == 0) & (g_gtmain_replay_list_delete_active != 1)) {
        unsigned char *raw_pad;

        font_set_mode(0);
        font_set_tint(menu_gray_color(menu_pulse_channel_gtmain(0, fade >> 1)));
        font_set_face(1);
        show_delete_prompt = 1;
        raw_pad = *(unsigned char **)(pad + 0x98);
        if ((raw_pad[1] & 0xf0) == 0x20) {
#if defined(VERSION_US) || defined(VERSION_EU)
            prompt = g_gtmain_loc_string_block + 0x137b;
#else
            prompt = g_jp_str_8009331C;
#endif
        }
        draw_spaced_text(ot, x + 24, y + 44, (int)prompt, 0);
    }
    if (show_size != 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        gtmain_replay_usage_bar_draw(ot, x + 160, y + 190, fade, g_gtmain_mc_replay_list_menu[1], show_delete_prompt);
#else
        gtmain_replay_usage_bar_draw(ot, x + 160, y + 186, fade, g_gtmain_mc_replay_list_menu[1], show_delete_prompt);
#endif
    }
}
#ifndef VERSION_EU
asm("\t.globl\treplay_list_draw\nreplay_list_draw = mc_draw_replay_list\n");
#endif
#ifdef VERSION_EU
asm("\t.globl\treplay_list_draw\nreplay_list_draw = mc_draw_replay_list\n");
#endif
