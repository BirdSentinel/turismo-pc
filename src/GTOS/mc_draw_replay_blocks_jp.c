/* Memory card: draws the replay-save prompt with the chosen block count and
   left/right arrows while more or fewer blocks can be chosen. */
extern char k_gtos_replay_blocks_text_zero_init[];
asm("\t.rdata\n\t.align\t2\n\t.globl\tk_gtos_replay_blocks_text_zero_init\nk_gtos_replay_blocks_text_zero_init:\n\t.word\t0\n\t.text\n");
extern signed char blink_on;
extern char k_gtos_jp_replay_create_prompt[];
extern char k_gtos_jp_replay_select_blocks_prompt[];
extern signed char g_gtos_replay_alloc_blocks;
extern signed char g_gtos_replay_max_blocks;
int menu_palette_color();
int pack_gray_rgb();
int draw_arrow_right();
void draw_arrow_left();
void mc_draw_two_line_notice();
int bmp_font_select();
void font_set_code();
void bmp_font_set_color();
int font_string_width_gtos();
int bmp_font_draw_string();

void mc_draw_replay_blocks_jp(int ot, int x, int y, int screen_state, int fade)
{
    struct Four { char text[4]; } text;
    char blocks;
    int offset;
    int color;

    text = *(const struct Four *)k_gtos_replay_blocks_text_zero_init;
    mc_draw_two_line_notice(ot, x, y, k_gtos_jp_replay_create_prompt, k_gtos_jp_replay_select_blocks_prompt);
    blocks = g_gtos_replay_alloc_blocks;
    if (blocks >= 10) {
        text.text[0] = '1';
        text.text[1] = blocks + '0' - 10;
    } else {
        text.text[0] = blocks + '0';
    }
    font_set_code(0);
    bmp_font_set_color(pack_gray_rgb(fade >> 1));
    bmp_font_select(2);
    offset = (font_string_width_gtos(2, text.text) >> 1) - 160;
    bmp_font_draw_string(ot, x - offset, y + 150, text.text);
    if (blink_on) {
        signed char *chosen;

        color = menu_palette_color(0, fade);
        chosen = &g_gtos_replay_alloc_blocks;
        if (*chosen >= 3) {
            draw_arrow_left(ot, x + 138, y + 158, color);
        }
        if (*chosen < g_gtos_replay_max_blocks) {
            draw_arrow_right(ot, x + 182, y + 158, color);
        }
    }
}
