#include "race_menu_root.h"
#include <stdio.h>
#include "scroll_menu.h"
#include "result_menu.h"

extern struct GTScreenDescriptor result_screen;
extern struct GTScreenDescriptor name_entry_screen;
extern char g_gtmain_menu_work_area[];
extern char g_gtmain_menu_root_screen_desc[];
extern char g_gtmain_menu_root_ctx[];
asm("\t.extern\tresult_screen, 28\n");
asm("\t.extern\tname_entry_screen, 28\n");

int race_menu_run_loop_eu();
int race_menu_run_loop();
void xa_init_stream_sector_west();
void xa_init_stream_sector();
void xa_stop();

int arc_result_menu(int new_record, int rank, int lap_records, int total_records, int laps, int lap_count, int total, int mode, int theme_color, int give_machine)
{
    struct ResultMenu *p = (struct ResultMenu *)g_gtmain_menu_work_area;
    int i;
    int k;

    printf("arc result menu\n");
    p->new_record = new_record;
    p->rank = rank;
    p->lap_records = (char *)lap_records;
    p->total_records = (char *)total_records;
    p->color_cycle = 0;
    p->total = total;
    p->laps = (unsigned int *)laps;
    p->lap_count = lap_count;
    p->give_machine = give_machine;
    k = 8;
    for (i = 99; i >= 0; i--) {
        p->items[i].flags = k;
    }
    p->scroll.items = p->items;
    p->scroll.item_height = 13;
    p->scroll.align_flags = 0;
    p->scroll.item_gap = 2;
    race_menu_set_root(g_gtmain_menu_root_ctx, (struct GTScreenDescriptor *)g_gtmain_menu_root_screen_desc);
    p->car_yaw = 0xe00;
    p->laps_shown = 0;
    p->lap_slide = -1;
    p->total_slide = -1;
    p->rank_slide = -1;
    p->timer = 0;
    p->mode = mode;
    name_entry_screen.banner_palette = theme_color;
    result_screen.banner_palette = theme_color;
#if defined(VERSION_US) || defined(VERSION_EU)
    xa_init_stream_sector_west();
#else
    xa_init_stream_sector();
#endif
    xa_stop(1);
#ifdef VERSION_EU
    race_menu_run_loop_eu();
#else
    race_menu_run_loop();
#endif
    xa_stop(1);
    return 0;
}
