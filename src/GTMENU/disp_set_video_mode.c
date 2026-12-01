#include <sys/types.h>
#include <libetc.h>
#include <libgte.h>
#include <libgpu.h>
extern char g_gtmenu_disp_state[];

typedef struct MenuVideoMode {
    unsigned short mode;
    short width, height, second_x, second_y;
    short unused_columns[5];
} MenuVideoMode;

extern MenuVideoMode k_gtmenu_video_modes[];


typedef struct MenuVideoState {
    int mode_index;
    int mode;
    RECT rect[2];
    DISPENV disp[2];
    DRAWENV draw[2];
    int buffer_index;
    int next_buffer_index;
    int disp_mask;
    int vsync_mode;
} MenuVideoState;


#define MENU_VIDEO_STATE (*(MenuVideoState *)g_gtmenu_disp_state)

void disp_set_video_mode(int flags)
{
    MenuVideoState *video;
    int mode;
    MenuVideoMode *entry;
    int i;
    unsigned int mode_value;

    mode = flags & 7;
    entry = &((MenuVideoMode *)k_gtmenu_video_modes)[mode];
    video = &MENU_VIDEO_STATE;
    video->mode_index = mode;
    mode_value = entry->mode;
    MENU_VIDEO_STATE.rect[0].x = 0;
    MENU_VIDEO_STATE.rect[0].y = 0;
    MENU_VIDEO_STATE.mode = mode_value;
    MENU_VIDEO_STATE.rect[0].w = entry->width;
    MENU_VIDEO_STATE.rect[0].h = entry->height;
    MENU_VIDEO_STATE.rect[1].x = entry->second_x;
    MENU_VIDEO_STATE.rect[1].y = entry->second_y;
    MENU_VIDEO_STATE.rect[1].w = entry->width;
    MENU_VIDEO_STATE.rect[1].h = entry->height;

    if (flags & 0x20)
        SetVideoMode(1);

    i = 0;
    do {
        SetDefDispEnv(&video->disp[i], video->rect[i].x, video->rect[i].y,
                      video->rect[i].w, video->rect[i].h);
        SetDefDrawEnv(&video->draw[i], video->rect[i].x, video->rect[i].y,
                      video->rect[i].w, video->rect[i].h);
        if (flags & 0x10)
            video->disp[i].isrgb24 = 1;
        if (flags & 8)
            video->disp[i].isinter = 1;
        if (flags & 0x20) {
#if defined(VERSION_US) || defined(VERSION_EU)
            if (mode == 7 || mode == 37)
#else
            if (mode == 6)
#endif
                video->disp[i].screen.y = 16;
            else
                video->disp[i].screen.y = 24;
        }
    } while (++i < 2);

    if (!(flags & 0x40)) {
        video->buffer_index = 0;
        video->next_buffer_index = 1;
    }
    video->vsync_mode = 1;
}
