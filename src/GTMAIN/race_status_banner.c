#include "race_timing.h"

extern char g_gtmain_track_banner_labels[];
extern int g_gtmain_track_banner_text_base;
int font_set_face();
int font_set_tint();
int font_print_string();

typedef struct {
    unsigned char pad[0x7d4];
    unsigned char type;
} RenderContext;


#if defined(VERSION_US) || defined(VERSION_EU)
extern short g_gtmain_finish_phase;
#endif

void draw_race_status_banner(int ot, int y, RenderContext *context)
{
    int index;
    int color;
    int offset;

#if defined(VERSION_US) || defined(VERSION_EU)
    if (g_gtmain_finish_phase != 0)
        return;
#endif
    color = 0x808080;
    index = -1;
    switch (context->type) {
    case 1:
        color = 0x80;
        index = 4;
        break;
    case 11:
        color = 0x808080;
        index = 5;
        break;
    case 4:
        color = 0x8080;
        index = 6;
        break;
    case 5:
        color = 0x8000;
        index = 7;
        break;
    case 6:
        color = 0x8000;
        index = 8;
        break;
    }
    if (index >= 0) {
        font_set_face(2);
        font_set_tint(color);
        offset = index * 8;
        font_print_string(ot, *(short *)(g_gtmain_track_banner_labels + offset), y,
                     *(int *)((char *)&g_gtmain_track_banner_text_base + offset));
#if defined(VERSION_US) || defined(VERSION_EU)
        hide_lap_checkpoint_time();
#endif
    }
}
