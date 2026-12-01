struct FrameEv {
    int type;
    int ot;
    int before_cursor_pos_reserved;
    short x;
    short y;
};
struct MenuHandler {
    short settle_frames;
    short before_cb_padding;
    void (*cb)(struct FrameEv *);
};
extern int g_gtmenu_pad0_reset_pending;
extern int g_gtmenu_pad1_port_cached;
extern int g_gtmenu_idle_input_ticks;
extern char g_gtmenu_pad1_input_enabled;
extern int pad_delay;
static int g_gtmenu_cursor_idle_armed = 1;
extern unsigned char g_gtmenu_cursor_visible;
extern struct FrameEv g_gtmenu_frame_draw_event;
extern int g_gtmenu_pad_state_port0;
extern int g_gtmenu_pad_state_port1;
extern int g_gtmenu_cursor_cur_x;
extern int g_gtmenu_cursor_cur_y;
extern struct MenuHandler g_gtmenu_cursor_settle_frames;
int get_front_ot(void);
void reset_pad_state(void *);
int pad_is_mouse(int);
int pad_get_raw_buf(int);
void pad_update_buttons(void *, int);
int send_pad_event(void *, int);
int hit_test_cursor(void);
void draw_cursor(int, short, short, int, int);
void store_cursor_pos(int, int, int);
void set_cursor_visibility(int, int);

void menu_dispatch_frame(void)
{
    int ot = get_front_ot();
    void *primary_ctrl = &g_gtmenu_pad_state_port0;
    void *secondary_ctrl = &g_gtmenu_pad_state_port1;
    int p0 = 0;
    int p1 = 4;
    int visible = g_gtmenu_cursor_visible;
    int active;

    if (g_gtmenu_pad0_reset_pending != 0) {
        g_gtmenu_pad0_reset_pending = 0;
        reset_pad_state(primary_ctrl);
    }
    if (p1 != g_gtmenu_pad1_port_cached) {
        g_gtmenu_pad1_port_cached = p1;
        reset_pad_state(secondary_ctrl);
    }
    if (pad_is_mouse(p0) == 0) {
        pad_update_buttons(primary_ctrl, pad_get_raw_buf(p0));
    }
    if (pad_is_mouse(p1) == 0) {
        pad_update_buttons(secondary_ctrl, pad_get_raw_buf(p1));
    }
    if (pad_delay == 0) {
        if (send_pad_event(primary_ctrl, 0) != 0) {
            g_gtmenu_idle_input_ticks = 0;
        }
        if (g_gtmenu_pad1_input_enabled != 0) {
            if (send_pad_event(secondary_ctrl, 1) != 0) {
                g_gtmenu_idle_input_ticks = 0;
            }
        }
        if (hit_test_cursor() != 0) {
            g_gtmenu_idle_input_ticks = 0;
        }
    } else {
        pad_delay--;
    }
    active = 1;
    draw_cursor(ot, (short)g_gtmenu_cursor_cur_x, (short)g_gtmenu_cursor_cur_y, visible, active);
    g_gtmenu_frame_draw_event.type = 3;
    g_gtmenu_frame_draw_event.ot = ot;
    g_gtmenu_frame_draw_event.x = (short)g_gtmenu_cursor_cur_x;
    g_gtmenu_frame_draw_event.y = (short)g_gtmenu_cursor_cur_y;
    g_gtmenu_cursor_settle_frames.cb(&g_gtmenu_frame_draw_event);
    store_cursor_pos(g_gtmenu_cursor_cur_x, g_gtmenu_cursor_cur_y, 1);
    if (visible != 0) {
        if (g_gtmenu_cursor_settle_frames.settle_frames > 0) {
            g_gtmenu_cursor_settle_frames.settle_frames--;
            g_gtmenu_cursor_idle_armed = active;
        } else if (g_gtmenu_cursor_idle_armed != 0) {
            set_cursor_visibility(1, 0);
            g_gtmenu_cursor_idle_armed = 0;
        }
    }
}
