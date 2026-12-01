#include "record_entry.h"
#include "menu_scroll.h"

struct ChallengeRecordListEntry {
    unsigned char count;
    const void *data;
};

extern char g_gtmain_menu_work_area[];
extern char g_gtmain_quick_menu_kind;
extern char g_gtos_frontend_scroll_state[];
extern const char k_gtmain_empty_label_str[];


struct ChallengeRecordsLayout {
    short width;
    signed char index[24];
    unsigned char scale[24];
    short x[24];
    short y[24];
};

void scroll_menu_draw(void *, void *, int, int, int, int, int, void *);
void font_set_mode(int);
int draw_record_row();
void draw_backdrop(int, int, int, int);

int challenge_records_draw(int ot, int base_x, int base_y, int state, int fade)
{
    struct ChallengeRecordsLayout layout;
    struct ChallengeRecordsLayout *lp;
    RecordEntry *entries;
    signed char *pi;
    unsigned char *ps;
    int kind;
    int i;
    int index;
    int y;
    int scale;
    int flag;

    kind = 1;
    entries = (RecordEntry *)((struct ChallengeRecordListEntry *)g_gtmain_menu_work_area)->data;
    if (g_gtmain_quick_menu_kind == SPEED_TEST_MAX_SPEED) {
        kind = 5;
    }
    lp = &layout;
    scroll_menu_draw((void *)ot, g_gtos_frontend_scroll_state, base_x + 160, base_y + 72, state, fade, 1, lp);
    font_set_mode(2);
    index = layout.index[0];
    if (index >= 0) {
        flag = 1;
        pi = layout.index;
        ps = layout.scale;
        i = 0;
        do {
            RecordEntry *entry;
            entry = &entries[index];
            y = lp->y[i];
            scale = *ps;
            draw_record_row(ot, index, ((struct ChallengeRecordListEntry *)g_gtmain_menu_work_area)->count, base_x + 38, y, scale, entry, entry->time, entry->id, kind, flag);
            pi++;
            ps++;
            i++;
            index = *pi;
        } while (index >= 0);
    }
    draw_backdrop(ot, base_x, base_y, fade);
    return 0;
}

int challenge_records_init(void)
{
    struct ChallengeRecordListEntry *entries = (struct ChallengeRecordListEntry *)g_gtmain_menu_work_area;
    struct ChallengeRecordListEntry *list = (struct ChallengeRecordListEntry *)g_gtos_frontend_scroll_state;
    const void *data;
    int count;
    int i;

    switch (g_gtmain_quick_menu_kind) {
    case SPEED_TEST_400M:
        count = SPEED_TEST_RANKS;
        data = speed_test_400m_records;
        break;
    case SPEED_TEST_1000M:
        count = SPEED_TEST_RANKS;
        data = speed_test_1000m_records;
        break;
    default:
        count = SPEED_TEST_RANKS;
        data = speed_test_max_speed_records;
        break;
    }
    entries->count = count;
    entries->data = data;
    for (i = 0; i < count; i++) {
        entries[i + 1].count = 8;
        entries[i + 1].data = k_gtmain_empty_label_str;
    }
    list->data = entries + 1;
    list->count = count;
    scroll_menu_reset_gtmain((struct ScrollMenu *)list);
    return 0;
}
