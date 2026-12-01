typedef struct {
    unsigned char header_padding[4];
    unsigned short pressed;
} GtosControllerInputState;

#if defined(VERSION_US)
#define IDLE_TIMEOUT_FRAMES (30 * 60)
#elif defined(VERSION_EU)
#define IDLE_TIMEOUT_FRAMES (30 * 50)
#else
#define IDLE_TIMEOUT_FRAMES (15 * 60)
#endif

int g_gtos_title_cursor_blink_frame = 0;
int g_gtos_title_cursor_index = 0;
int g_gtos_title_idle_demo_timer = 0;
int g_gtos_title_exit_flag = 0;
int read_pad0_state(void);
void play_sfx_centred(int);
void title_show_items(int);
int gtos_pad_update(void);

void title_screen_update(void)
{
    unsigned short buttons;

    gtos_pad_update();
    if (++g_gtos_title_cursor_blink_frame >= 12) {
        g_gtos_title_cursor_blink_frame = 0;
    }
    buttons = ((GtosControllerInputState *)read_pad0_state())->pressed;
    if (buttons != 0) {
        g_gtos_title_idle_demo_timer = IDLE_TIMEOUT_FRAMES;
    }
    switch (buttons & 0xf0) {
    case 0:
        if (buttons & 0x6008) {
            g_gtos_title_exit_flag = 1;
            play_sfx_centred(4);
            title_show_items(1 << g_gtos_title_cursor_index);
        }
        break;
    case 0x10:
    case 0x40:
        play_sfx_centred(0);
        g_gtos_title_cursor_index ^= 2;
        break;
    case 0x20:
    case 0x80:
        play_sfx_centred(0);
        g_gtos_title_cursor_index ^= 1;
        break;
    }
    if (--g_gtos_title_idle_demo_timer == 0) {
        title_show_items(0);
        g_gtos_title_exit_flag = 1;
    }
}

#if defined(VERSION_US) || defined(VERSION_EU)
asm(
    "\t.globl\tg_gtos_title_cursor_index_us\ng_gtos_title_cursor_index_us = g_gtos_title_cursor_index\n"
#ifdef VERSION_EU
    "\t.globl\tg_gtos_title_cursor_index_eu\ng_gtos_title_cursor_index_eu = g_gtos_title_cursor_index\n"
#endif
);
#endif
