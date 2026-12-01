typedef struct {
    unsigned short event_edge_mask;
    unsigned short held;
    unsigned short trig;
    unsigned short rel;
    unsigned short rep;
} PadState;

typedef struct {
    int type;
    int port;
    int before_buttons_reserved;
    int buttons;
    short x;
    short y;
} PadEvent;

extern PadEvent g_gtmenu_pad_input_event;
asm("\t.extern\tg_gtmenu_pad_input_event, 20\n");
static signed char g_gtmenu_pad_init_guard_frames = 3;
extern int g_gtmenu_cursor_gliding;
extern int g_gtmenu_cursor_cur_x;
extern int g_gtmenu_cursor_cur_y;
extern int g_gtmenu_active_event_handler;
void cursor_update_glide(void);
int cursor_navigate_dir_gtmenu(int);
void menu_play_sfx_gtmenu(int);
int scroll_list_is_active_gtmenu(void);
int pad_buttons_to_dir9(int);

int send_pad_event(PadState *pad, int port)
{
    int sent = 0;
    unsigned short mask;
    unsigned short dir;

    if (g_gtmenu_pad_init_guard_frames != 0) {
        g_gtmenu_pad_init_guard_frames--;
        return 0;
    }
    if (g_gtmenu_cursor_gliding != 0) {
        cursor_update_glide();
    }
    g_gtmenu_pad_input_event.x = g_gtmenu_cursor_cur_x;
    g_gtmenu_pad_input_event.y = g_gtmenu_cursor_cur_y;
    g_gtmenu_pad_input_event.port = port;
    mask = pad->held;
    dir = (mask & 0xf0) | (pad->trig & 0xf00);
    if (g_gtmenu_cursor_gliding == 0 && dir != 0) {
        if (scroll_list_is_active_gtmenu() == 0 && port == 0) {
            if (cursor_navigate_dir_gtmenu(pad_buttons_to_dir9(dir)) >= 0) {
                menu_play_sfx_gtmenu(0);
            }
        }
        sent = 1;
        g_gtmenu_pad_input_event.type = 27;
        g_gtmenu_pad_input_event.buttons = mask;
    }
    if ((mask = pad->trig) != 0) {
        sent = 1;
        g_gtmenu_pad_input_event.type = 24;
        g_gtmenu_pad_input_event.buttons = mask;
    } else if ((mask = pad->rel) != 0) {
        sent = 1;
        g_gtmenu_pad_input_event.type = 25;
        g_gtmenu_pad_input_event.buttons = mask;
    } else if ((mask = pad->trig | pad->rep) != 0) {
        sent = 1;
        g_gtmenu_pad_input_event.type = 26;
        g_gtmenu_pad_input_event.buttons = mask;
    }
    if (sent != 0) {
        ((void (*)(PadEvent *))g_gtmenu_active_event_handler)(&g_gtmenu_pad_input_event);
    }
    return sent;
}
