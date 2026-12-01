/* Init of the Records screen showing course rankings: the course grid and its empty scroll rows. */
#include "arcade_unlock.h"
#include "menu_scroll.h"
#include "scroll_menu.h"
#include "quick_menu.h"

struct RecordsMenuItem {
    volatile unsigned char flags;
    unsigned char pad[11];
};

struct RankingRecordsWork {
    struct ScrollMenuItem rows[65];
    struct RecordsMenuItem items[8];
};

struct RecordsMenu {
    unsigned char count;
    unsigned char selected;
    unsigned char pad[6];
    struct RecordsMenuItem *items;
    unsigned char nav_flags;
    unsigned char prev_selected;
};

extern char g_gtmain_menu_work_area[];
extern char g_gtmain_records_course_grid_state[];
extern char g_gtos_frontend_scroll_state[];
extern char k_gtmain_empty_label_str[];
void tab_bar_reset(int);

int ranking_records_init(void)
{
    struct ScrollMenu *list = (struct ScrollMenu *)g_gtos_frontend_scroll_state;
    struct RecordsMenu *menu = (struct RecordsMenu *)g_gtmain_records_course_grid_state;
    struct RankingRecordsWork *work = (struct RankingRecordsWork *)g_gtmain_menu_work_area;
    struct QuickMenuState *state = &g_gtmain_quick_menu_state;
    int item_count;
    int row_count;
    int i;

    if (state->kind == 8) {
        item_count = 3;
        for (i = 0; i < 3; i++) {
            work->items[i].flags = 3;
        }
        row_count = 8;
    } else {
        item_count = 8;
        for (i = 0; i < 8; i++) {
            work->items[i].flags = 0x43;
            if (arcade_entry_unlocked(i)) {
                work->items[i].flags &= 0x3f;
            }
        }
        row_count = 8;
    }
    tab_bar_reset((int)menu);
    menu->items = work->items;
    menu->count = item_count;
    menu->selected = state->course;
    menu->prev_selected = state->course;
    {
        struct ScrollMenuItem *p = work->rows;
        for (i = 0; i < row_count; i++) {
            (p + i)[1].flags = 8;
            (p + i)[1].data = k_gtmain_empty_label_str;
        }
    }
    list->count = row_count;
    list->items = work->rows + 1;
    scroll_menu_reset_gtmain(list);
    return 0;
}
