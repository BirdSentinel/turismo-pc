typedef struct {
    short x, y;
} __attribute__((aligned(4))) Pt80025920;

typedef struct {
    signed char state;
    signed char flag;
    short timer;
} MenuBgFadeState;

extern MenuBgFadeState g_gtmenu_bg_fade_state;
int get_ot(void);
void draw_background_sprite(void *, int, Pt80025920, Pt80025920);

void draw_background_tiles(int a0, short a1)
{
    void *ot;
    Pt80025920 xy;
    Pt80025920 wh;

    wh.x = 256;
    wh.y = 256;
    xy.x = 0;
    xy.y = a1;
    ot = (void *)get_ot();
    draw_background_sprite(ot, 10, xy, wh);
    xy.x = 256;
    draw_background_sprite(ot, 11, xy, wh);
    xy.x = 512;
    wh.x = 128;
    draw_background_sprite(ot, 12, xy, wh);
    wh.x = 256;
    wh.y = 224;
    xy.x = 0;
    xy.y = a1 + 256;
    draw_background_sprite(ot, 26, xy, wh);
    xy.x = 256;
    draw_background_sprite(ot, 27, xy, wh);
    xy.x = 512;
    wh.x = 128;
    draw_background_sprite(ot, 28, xy, wh);
    if (g_gtmenu_bg_fade_state.state == 1) {
        if (--g_gtmenu_bg_fade_state.timer == 0) {
            g_gtmenu_bg_fade_state.flag = 0;
        }
    }
}
