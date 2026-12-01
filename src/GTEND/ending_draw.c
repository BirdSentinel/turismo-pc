/* The ending's draw pass: the credit text, the ready movie frame as a quad that fades in
   and out with the roll, the credit rectangles; sets the done flag when the fade-out ends. */
#include "ot_layer.h"

extern OtLayer g_gtend_ending_ot_layer;
extern unsigned int g_gtend_movie_frame_count;
extern int g_gtend_ending_done;
extern int credits_fade;
void credits_draw_text();
int ending_movie_ready_frame(void);
int credits_remaining_scroll(void);
void add_textured_rect();
void credits_roll();

void ending_draw(void)
{
    int frame;
    credits_draw_text(&g_gtend_ending_ot_layer);
    frame = ending_movie_ready_frame();
    if (frame >= 0) {
        int level = credits_remaining_scroll();
        unsigned int color;
        if (level < 64) {
            level *= 2;
            goto make_col;
        } else if (g_gtend_movie_frame_count < 16) {
            level = g_gtend_movie_frame_count * 8;
            if (credits_fade != 0) {
                level -= credits_fade;
                if (level < 0) {
                    level = 0;
                }
            }
            goto make_col;
        } else if (credits_fade != 0) {
            level = 128 - credits_fade;
            if (level < 0) {
                level = 0;
            }
        make_col:
            {
                unsigned int c = (unsigned char)level;
                color = c;
                color |= c << 8;
                color |= c << 16;
                color |= 0x01000000;
            }
        } else {
            color = 0x01808080;
        }
        {
            int tpage = (frame == 0) ? 0x0a : 0x1a;
            add_textured_rect(g_gtend_ending_ot_layer.ot, 0x00300020, 0x013e01fe, 0, 0x009f00ff, tpage | 0x320, 0, color);
        }
    }
    credits_roll(&g_gtend_ending_ot_layer);
#ifdef VERSION_EU
    if (credits_fade >= 250) {
#else
    if (credits_fade >= 300) {
#endif
        g_gtend_ending_done = 1;
    }
}
