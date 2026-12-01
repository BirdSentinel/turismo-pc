extern char blink_on;
extern unsigned char k_gtmain_replay_prompt_create_data[];
extern unsigned char k_gtmain_replay_prompt_select_blocks[];
extern signed char g_gtmain_replay_folder_blocks;
extern signed char g_gtmain_replay_folder_max_blocks;

int menu_palette_color_gtmain(int, int);
int menu_gray_color(int);
int draw_arrow_right_gtmain(int, int, int, int);
void draw_arrow_left_gtmain(int, int, int, int);
#if defined(VERSION_US) || defined(VERSION_EU)
void mc_draw_two_line_notice(void *, int, int, unsigned char *, unsigned char *, int);
#else
void mc_draw_two_line_notice(void *, int, int, unsigned char *, unsigned char *);
#endif
void font_set_face(int);
void font_set_mode(int);
int font_set_tint(int);
int font_string_width(int, char *);
int font_print_string(int, int, int, int);
void mc_replay_blocks_draw(int ot, int x, int y, int state, int fade)
{
    char text[4] = "\0\0\0";
    signed char blocks;
    int width;
    int shade;
    signed char *blocksp;

#if defined(VERSION_US) || defined(VERSION_EU)
    mc_draw_two_line_notice((void *)ot, x, y, k_gtmain_replay_prompt_create_data, k_gtmain_replay_prompt_create_data + 27, fade);
#else
    mc_draw_two_line_notice((void *)ot, x, y, k_gtmain_replay_prompt_create_data, k_gtmain_replay_prompt_select_blocks);
#endif
    blocks = g_gtmain_replay_folder_blocks;
    if (blocks >= 10) {
        text[0] = '1';
        text[1] = blocks - 10 + '0';
    } else {
        text[0] = blocks + '0';
    }
    font_set_mode(0);
    font_set_tint(menu_gray_color(fade >> 1));
    font_set_face(2);
    width = font_string_width(2, text);
    width = (width >> 1) - 160;
    font_print_string(ot, x - width, y + 150, (int)text);
    if (blink_on) {
        shade = menu_palette_color_gtmain(0, fade);
        blocksp = &g_gtmain_replay_folder_blocks;
        if (*blocksp >= 3) {
            draw_arrow_left_gtmain(ot, x + 138, y + 158, shade);
        }
        if (*blocksp < g_gtmain_replay_folder_max_blocks) {
            draw_arrow_right_gtmain(ot, x + 182, y + 158, shade);
        }
    }
}
#if !defined(VERSION_US) && !defined(VERSION_EU)
asm("\t.globl\tmc_draw_replay_blocks_jp\nmc_draw_replay_blocks_jp = mc_replay_blocks_draw\n");
#endif
