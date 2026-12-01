#include "record_entry.h"
#include "menu_scroll.h"
struct RecordsTabBarItem {
    unsigned char f0;
    unsigned char pad[11];
};
struct ListEntry {
    unsigned char count;
    const void *data;
};
struct LicenseRecordsConfig {
    unsigned char lead_padding[6];
    signed char f6;
    signed char f7;
    unsigned char before_items_padding[0x54 - 8];
    struct RecordsTabBarItem items[8];
    struct ListEntry entries[8];
};
struct LicenseRecordsTabBar {
    unsigned char count;
    unsigned char f1;
    unsigned char pad[6];
    struct RecordsTabBarItem *items;
    unsigned char f0c;
    unsigned char f0d;
};
struct LicenseRecordsScrollList {
    unsigned char count;
    const void *data;
    unsigned char f8;
    unsigned char f9;
    unsigned char fa;
};

extern char g_gtmain_quick_menu_state[];
extern char g_gtos_frontend_scroll_state[];
extern char g_gtmain_records_course_grid_state[];
extern char g_gtmain_license_record_names[];
extern char k_gtmain_empty_label_str[];
extern RecordEntry (*g_gtmain_license_records_group_ptr)[LICENSE_TEST_RANKS];
void tab_bar_reset(int);

int license_records_init(void)
{
    struct LicenseRecordsScrollList *list = (struct LicenseRecordsScrollList *)g_gtos_frontend_scroll_state;
    struct LicenseRecordsTabBar *m = (struct LicenseRecordsTabBar *)g_gtmain_records_course_grid_state;
    int n;
    struct LicenseRecordsConfig *cfg = (struct LicenseRecordsConfig *)g_gtmain_quick_menu_state;
    int i;

    n = cfg->f7;

    g_gtmain_license_records_group_ptr = (RecordEntry (*)[LICENSE_TEST_RANKS])(g_gtmain_license_record_names + cfg->f6 * 0x700);
    for (i = 0; i < 8; i++) {
        ((volatile struct RecordsTabBarItem *)cfg->items)[i].f0 = 3;
    }
    tab_bar_reset((int)m);
    m->items = cfg->items;
    m->count = 8;
    m->f1 = n;
    m->f0d = n;
    for (i = 0; i < 8; i++) {
        cfg->entries[i].count = 8;
        cfg->entries[i].data = k_gtmain_empty_label_str;
    }
    list->f9 = 18;
    list->fa = 8;
    list->count = 8;
    list->data = cfg->entries;
    scroll_menu_reset_gtmain((struct ScrollMenu *)list);
    return 0;
}
