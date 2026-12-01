/* Tune part list screen entry: on the dyno screens, the chart starts from the
 * car's own curve and every listed part not flagged 0x40 is queued to measure. */
#include "scroll_menu.h"
#include "tune_part_list.h"

#if defined(VERSION_US)
#define g_gtmain_tune_part_category_id g_gtmain_us_tune_category_idx
#define g_gtmain_car_specs g_gtmain_us_car_specs
#define g_gtmain_menu_work_area g_gtmain_us_menu_work_area
#elif defined(VERSION_EU)
#define g_gtmain_tune_part_category_id g_gtmain_eu_tune_category_idx
#define g_gtmain_car_specs g_gtmain_eu_car_specs
#define g_gtmain_menu_work_area g_gtmain_eu_menu_work_area
#endif

#define STR(x) #x
#define XSTR(x) STR(x)
/* kept: the plain form compiles differently */
asm(".extern " XSTR(g_gtmain_menu_work_area) ", 1644");

struct TunePartListMenu;
extern struct TunePartListMenu g_gtmain_tune_part_list_menu;
extern unsigned char g_gtmain_tune_part_category_id;
extern char g_gtmain_car_specs[];
extern struct TunePartList g_gtmain_menu_work_area;
void scroll_menu_reset_gtmain();
void dyno_bounds_update();
void dyno_bounds_reset();
int car_measure_dyno();
int tune_part_list_init(void)
{
    struct TunePartList *list;
    int i;
    int n;

    list = &g_gtmain_menu_work_area;
    if (g_gtmain_tune_part_category_id == 27 || g_gtmain_tune_part_category_id == 35) {
        n = ((struct ScrollMenu *)&g_gtmain_tune_part_list_menu)->count;
        g_gtmain_menu_work_area.count = n;
        for (i = 0; i < n; i++) {
            list->measured[i] = 0;
            /* kept: the plain form compiles differently; cause not established */
            if (!((*(struct ScrollMenuItem **)((char *)&g_gtmain_tune_part_list_menu + 4))[i].flags & 0x40)) {
                list->measured[i] = 1;
            }
        }
        list->pending = 0;
        dyno_bounds_reset(&list->dyno);
        car_measure_dyno(g_gtmain_car_specs, list->base_engine, &list->base_curve);
        dyno_bounds_update(&list->dyno, list->base_engine, &list->base_curve);
    } else {
        list->pending = -1;
    }
    scroll_menu_reset_gtmain(&g_gtmain_tune_part_list_menu);
    return 0;
}
