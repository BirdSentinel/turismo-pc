extern signed char g_gtmenu_scroll_list_focused;
#ifdef VERSION_US
extern char g_gtmenu_us_loc_nothing_label[];
#elif defined(VERSION_EU)
extern char g_gtmenu_eu_loc_nothing_label[];
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
int get_racing_mod_color(void);
#define GET_COLOR_199CC get_racing_mod_color
#else
int get_menu_accent_color(void);
#define GET_COLOR_199CC get_menu_accent_color
#endif
void scroll_list_draw_car_row();
void scroll_list_draw_part_row();
void menu_font_select(int);
void menu_font_set_color(int);
int menu_font_measure_text(int, const char *);
int menu_font_draw_text();
void add_draw_area();
void draw_selection_bar(int, int, int, int, int);
void *draw_filled_rect();

typedef union {
    struct {
        short x;
        short y;
        short w;
        short h;
    } s;
    int w[2];
} ScrollListViewRect;

typedef struct ScrollListNode {
    int f0;
    struct ScrollListNode *next;
    unsigned char type;
} ScrollListNode;

typedef struct {
    int f0;
    ScrollListViewRect box;
    int f0c;
    ScrollListNode **head;
    short sel;
    short scroll_y;
} ScrollListMenu;

int scroll_list_draw_gtmenu(int ot, ScrollListMenu *menu)
{
    ScrollListViewRect box = menu->box;
    ScrollListViewRect full;
    ScrollListViewRect r;
    int step = 30;
    int sel_y = menu->scroll_y + menu->sel * step;
    int bx = box.s.x;
    int y;
    ScrollListNode *head;

    {
        ScrollListViewRect t0, t1, t2, t3;
        unsigned int x0, y0;

        t0.s.x = menu->box.s.x;
        t0.s.y = menu->box.s.y;
        t0.s.w = menu->box.s.x + menu->box.s.w - 1;
        t0.s.h = menu->box.s.y + 1;
        r = t0;
        draw_filled_rect(ot, &r, 0x8080);

        t1.s.x = menu->box.s.x;
        t1.s.y = menu->box.s.y;
        t1.s.w = menu->box.s.x + 1;
        t1.s.h = menu->box.s.y + menu->box.s.h - 1;
        r = t1;
        draw_filled_rect(ot, &r, 0x8080);

        x0 = (unsigned short)menu->box.s.x;
        t2.s.x = menu->box.s.w + x0;
        t2.s.y = menu->box.s.y;
        t2.s.w = menu->box.s.x + menu->box.s.w + 1;
        t2.s.h = menu->box.s.y + menu->box.s.h + 1;
        r = t2;
        draw_filled_rect(ot, &r, 0x8080);

        sel_y += 30;
        t3.s.x = menu->box.s.x;
        y0 = (unsigned short)menu->box.s.y;
        t3.s.y = menu->box.s.h + y0;
        t3.s.w = menu->box.s.x + menu->box.s.w - 1;
        t3.s.h = menu->box.s.y + menu->box.s.h + 1;
        r = t3;
        draw_filled_rect(ot, &r, 0x8080);
    }

    full.w[0] = 0;
    full.s.w = 0x27f;
    full.s.h = 0x1df;
    add_draw_area(ot, &full);

    if (box.s.y + box.s.h < sel_y) {
        menu->scroll_y -= sel_y - (box.s.y + box.s.h);
    } else if (sel_y - step < box.s.y) {
        menu->scroll_y += box.s.y - (sel_y - step);
    }

    head = *menu->head;
    y = menu->scroll_y;
    if (head != 0) {
        ScrollListNode *node = head;
        int idx = 0;
        int one = 1;
        do {
            int t = node->type;
            if (t == 0) {
                scroll_list_draw_car_row(ot, bx, y, box.w[1], node);
            } else if (t == one) {
                scroll_list_draw_part_row(ot, bx, y, box.w[1], node);
            }
            if (g_gtmenu_scroll_list_focused != 0) {
                if (idx == menu->sel) {
                    draw_selection_bar(ot, bx + 2, y + 1, box.w[1], GET_COLOR_199CC());
                }
            }
            y += step;
            node = node->next;
            bx = box.s.x;
            idx++;
        } while (node != 0);
    } else {
#ifdef VERSION_US
        const char *msg = g_gtmenu_us_loc_nothing_label;
#elif defined(VERSION_EU)
        const char *msg = g_gtmenu_eu_loc_nothing_label;
#else
        char msg[] = "Nothing!";
#endif
        int w = menu_font_measure_text(1, msg);
        int mx = menu->box.s.x + (menu->box.s.w - w) / 2;
        int my = menu->box.s.y + menu->box.s.h / 2 - 20;
        menu_font_set_color(0x808080);
        menu_font_select(1);
        menu_font_draw_text(ot, mx, my, msg);
    }
    add_draw_area(ot, &menu->box);
}
