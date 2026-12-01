/* Race title caption (time trial, speed test) above the start countdown. */
#include "race_font.h"

extern char g_gtmain_race_caption_labels[16];
extern int g_gtmain_race_caption_text_base;
extern short start_countdown_seconds;
void draw_start_countdown();
int font_set_face();
int font_set_tint();
int font_print_string();

void draw_race_title_countdown(int ot, int y, int caption)
{
    if (caption >= 0 && start_countdown_seconds != 0) {
        int x;
        int text;

        font_set_face(RACE_FONT_24);
        font_set_tint(0x808080);
        x = *(short *)(g_gtmain_race_caption_labels + caption * 8);
        text = *(int *)((char *)&g_gtmain_race_caption_text_base + caption * 8);
        font_print_string(ot, x, y, text);
        y += 44;
    } else {
        y += 28;
    }
    draw_start_countdown(ot, y);
}
