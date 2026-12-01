#include "page_draw.h"

typedef struct {
    int items_head;
    int stride_flags;
    int count;
} ScrollListData;

typedef struct {
    int widget_type;
    short x, y, w, h;
    int draw_callback;
    ScrollListData *list;
    short sel;
    short scroll_y;
} ScrollListWidget;

typedef struct {
    unsigned int type;
    int ot;
    int data_hi;
    int buttons;
} ScrollListEvent;

int g_gtmenu_scroll_list_primary = 0;
int g_gtmenu_scroll_list_secondary = 0;
char g_gtmenu_scroll_list_price_mode = 0;
char g_gtmenu_scroll_list_focused = 0;
short g_gtmenu_scroll_list_input_mode = 0;
short g_gtmenu_scroll_list_saved_sel = 0;
short g_gtmenu_scroll_list_reserved = 0;
int g_gtmenu_text_brightness_scale = 7;
#if defined(VERSION_US) || defined(VERSION_EU)
int g_gtmenu_scroll_list_align_padding = 0;
#endif
extern int g_gtmenu_scroll_list_prev_handler;
extern int g_gtmenu_active_event_handler;

struct ScrollListRect {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
} __attribute__((aligned(4)));
struct ScrollListObject {
    int type;
    struct ScrollListRect r;
    int draw_callback;
    int list_ptr;
    short selection;
    unsigned short scroll_y;
};

#if defined(VERSION_US)
#define ALLOC_RECT_OBJECT alloc_scroll_list_us_gtmenu_us
#elif defined(VERSION_EU)
#define ALLOC_RECT_OBJECT alloc_scroll_list_eu
#else
#define ALLOC_RECT_OBJECT scroll_list_alloc_gtmenu
#endif
int ALLOC_RECT_OBJECT(void);
int scroll_list_draw_gtmenu();
int heap_free();

void car_list_select_item();
int menu_play_sfx_gtmenu();
int scroll_list_deactivate();
void load_menu_page();
int on_menu_page_enter();
char *get_back_page();

void scroll_list_event_gtmenu(ScrollListEvent *event)
{
    int step = 30;
    int page = ((ScrollListWidget *)g_gtmenu_scroll_list_primary)->h / step;

    switch (event->type) {
    case 3:
        draw_menu_page(event->ot);
        break;
    case 0x18:
    case 0x1a:
        if (event->buttons & 0xf0) {
            if (event->buttons & 0x10) {
                if (((ScrollListWidget *)g_gtmenu_scroll_list_primary)->sel > 0) {
                    ((ScrollListWidget *)g_gtmenu_scroll_list_primary)->sel--;
                    menu_play_sfx_gtmenu(0);
                } else {
                    menu_play_sfx_gtmenu(6);
                }
            } else if (event->buttons & 0x40) {
                if (((ScrollListWidget *)g_gtmenu_scroll_list_primary)->sel < ((ScrollListWidget *)g_gtmenu_scroll_list_primary)->list->count - 1) {
                    ((ScrollListWidget *)g_gtmenu_scroll_list_primary)->sel++;
                    menu_play_sfx_gtmenu(0);
                } else {
                    menu_play_sfx_gtmenu(6);
                }
            } else if (event->buttons & 0x80) {
                if (*(signed char *)&g_gtmenu_scroll_list_input_mode == 2) {
                    menu_play_sfx_gtmenu(0);
                    scroll_list_deactivate();
                }
            }
        } else if (event->buttons & 0xa00) {
            ((ScrollListWidget *)g_gtmenu_scroll_list_primary)->sel += page;
            if (((ScrollListWidget *)g_gtmenu_scroll_list_primary)->sel >= ((ScrollListWidget *)g_gtmenu_scroll_list_primary)->list->count) {
                menu_play_sfx_gtmenu(6);
                ((ScrollListWidget *)g_gtmenu_scroll_list_primary)->sel = ((ScrollListWidget *)g_gtmenu_scroll_list_primary)->list->count - 1;
            } else {
                menu_play_sfx_gtmenu(0);
            }
        } else if (event->buttons & 0x500) {
            ((ScrollListWidget *)g_gtmenu_scroll_list_primary)->sel -= page;
            if (((ScrollListWidget *)g_gtmenu_scroll_list_primary)->sel < 0) {
                menu_play_sfx_gtmenu(6);
                ((ScrollListWidget *)g_gtmenu_scroll_list_primary)->sel = 0;
            } else {
                menu_play_sfx_gtmenu(0);
            }
        } else if (event->buttons & 0x9000) {
            if (*(signed char *)&g_gtmenu_scroll_list_input_mode != 2) {
                menu_play_sfx_gtmenu(3);
                scroll_list_deactivate();
            } else {
                menu_play_sfx_gtmenu(3);
                scroll_list_deactivate();
                on_menu_page_enter(get_back_page());
                load_menu_page(get_back_page());
            }
        } else if (event->buttons & 0x6000) {
            ScrollListWidget *m;
            scroll_list_deactivate();
            m = (ScrollListWidget *)g_gtmenu_scroll_list_primary;
            g_gtmenu_scroll_list_saved_sel = m->sel;
            car_list_select_item(m->sel);
        }
        break;
    }
}

void scroll_list_activate_gtmenu(int input_mode)
{
    int previous_handler;

    previous_handler = *(int *)(char *)&g_gtmenu_active_event_handler;
    *(int *)(char *)&g_gtmenu_active_event_handler = (int)scroll_list_event_gtmenu;
    *(char *)&g_gtmenu_scroll_list_input_mode = input_mode;
    *(char *)&g_gtmenu_scroll_list_focused = 1;
    g_gtmenu_scroll_list_prev_handler = previous_handler;
}

int scroll_list_render_gtmenu(int ot, int widget)
{
    int draw_fn;
    int result;

    draw_fn = *(int *)(widget + 0xc);
    if (draw_fn != 0) {
        result = ((int (*)())draw_fn)(ot, widget);
    } else {
        result = scroll_list_draw_gtmenu(ot, widget);
    }
    return result;
}

struct ScrollListObject *scroll_list_create_gtmenu(struct ScrollListRect *r, int list_ptr, char price_mode)
{
    struct ScrollListObject *p = (struct ScrollListObject *)ALLOC_RECT_OBJECT();

    if (p == 0) {
        return 0;
    }
    g_gtmenu_scroll_list_price_mode = price_mode;
    p->type = 3;
    p->r = *r;
    p->list_ptr = list_ptr;
    p->scroll_y = r->y;
    p->draw_callback = 0;
    return p;
}

void scroll_list_free_gtmenu(void)
{
    heap_free();
}

int scroll_list_is_active_gtmenu(void)
{
    int focused;

    focused = *(char *)&g_gtmenu_scroll_list_focused;
    return focused;
}

void scroll_list_set_active_gtmenu(int focused)
{
    g_gtmenu_scroll_list_focused = focused;
}

int scroll_list_has_items_gtmenu(int slot_index)
{
    int widget_ptr;

    if (slot_index != 0) {
        widget_ptr = g_gtmenu_scroll_list_secondary;
    } else {
        widget_ptr = g_gtmenu_scroll_list_primary;
    }
    return (unsigned char)(*(int *)*(int *)(widget_ptr + 0x10) != 0);
}

void scroll_list_set_slot_gtmenu(int widget_ptr, int slot_index)
{
    if (slot_index == 0) {
        g_gtmenu_scroll_list_primary = widget_ptr;
    } else {
        g_gtmenu_scroll_list_secondary = widget_ptr;
    }
}
