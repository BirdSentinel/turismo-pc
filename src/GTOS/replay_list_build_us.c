#ifdef VERSION_US
#include <stdio.h>

struct ReplayRecord {
    char pad[36];
    unsigned short blocks;
    char alignment_gap[2];
    unsigned char execMode;
    char between_modes_padding;
    unsigned char runMode;
    unsigned char course;
    char tail_padding[8];
};

struct ReplayHeader {
    unsigned char count;
    char pad;
    unsigned short used;
    unsigned short capacity;
    struct ReplayRecord records[1];
};

struct ListItem {
    signed char f0;
    unsigned char f1;
    char pad[6];
};

struct ReplayMenu {
    signed char count;
    signed char cursor;
    signed char visibleCount;
    signed char extra_y;
    struct ListItem *entries;
};

extern char g_gtos_replay_list_menu_us[];
extern int g_gtos_opt_flags_or_replay_entries;
extern short g_gtos_replay_need_sectors;
extern signed char g_gtos_replay_has_new_slot_us;
extern int g_gtos_replay_delete_mode_us;
extern int g_gtos_replay_delete_tint_us;
extern int g_gtos_replay_delete_confirm_us;
extern int g_gtos_replay_dim_ineligible_us;
extern unsigned char g_gtos_replay_delete_anim_us;
extern char *g_gtos_us_replay_work_buf_ptr;
extern struct ReplayHeader *g_gtos_us_replay_header_ptr;
void scroll_menu_reset_gtos(int);
int scroll_menu_sync_previous_gtos(int);

int replay_list_build(char *buffer, int size, int mode, int execMode, int course, int runMode)
{
    int n = 0;
    int i = 0;
    int kind = 1;
    int count, freeBlocks, blocks, total, cursor;
    struct ReplayHeader *header;

    size = (size + 127) & -128;
    *(char *)&g_gtos_replay_delete_mode_us = 0;
    *(char *)&g_gtos_replay_delete_tint_us = 0;
    *(char *)&g_gtos_replay_dim_ineligible_us = 0;
    *(char *)&g_gtos_replay_delete_confirm_us = 0;
    g_gtos_replay_delete_anim_us = 0;
    g_gtos_us_replay_work_buf_ptr = buffer;
    g_gtos_us_replay_header_ptr = (struct ReplayHeader *)(buffer + 512);
    g_gtos_opt_flags_or_replay_entries = (int)(buffer + 0x1e000);
    g_gtos_replay_need_sectors = size / 128;
    header = (struct ReplayHeader *)(buffer + 512);
    freeBlocks = header->capacity - header->used;
    count = header->count;
    for (; i < count; ++i) {
        ((struct ListItem *)g_gtos_opt_flags_or_replay_entries)[n].f0 = 8;
        blocks = g_gtos_us_replay_header_ptr->records[i].blocks;
        switch (mode) {
        case 4:
            kind = (g_gtos_us_replay_header_ptr->records[i].execMode != execMode) | (g_gtos_us_replay_header_ptr->records[i].course != course) | (g_gtos_us_replay_header_ptr->records[i].runMode != runMode);
            printf(" %d : exec mode %d\n", i, g_gtos_us_replay_header_ptr->records[i].execMode);
            printf("      run mode %d\n", g_gtos_us_replay_header_ptr->records[i].runMode);
            printf("      course %d\n", g_gtos_us_replay_header_ptr->records[i].course);
            break;
        case 1:
        case 2:
        case 3:
            kind = 0;
            break;
        case 0:
            total = freeBlocks + blocks;
            kind = total < g_gtos_replay_need_sectors;
            break;
        }
        ((struct ListItem *)g_gtos_opt_flags_or_replay_entries)[n].f1 = kind;
        ++n;
    }
    cursor = n - 1;
    switch (mode) {
    case 0:
        if (n < 64) {
            ((struct ListItem *)g_gtos_opt_flags_or_replay_entries)[n].f0 = 8;
            if (freeBlocks >= g_gtos_replay_need_sectors) {
                kind = 2;
            } else {
                kind = 3;
            }
            ((struct ListItem *)g_gtos_opt_flags_or_replay_entries)[n++].f1 = kind;
            ++cursor;
        }
        break;
    case 1:
    case 2:
        if (g_gtos_replay_has_new_slot_us) {
            ((struct ListItem *)g_gtos_opt_flags_or_replay_entries)[n].f0 = 8;
            ((struct ListItem *)g_gtos_opt_flags_or_replay_entries)[n++].f1 = 5;
        }
        cursor = n;
        break;
    case 3:
    case 4:
    default:
        cursor = 0;
        break;
    }
    ((struct ListItem *)g_gtos_opt_flags_or_replay_entries)[n].f0 = 8;
    ((struct ListItem *)g_gtos_opt_flags_or_replay_entries)[n++].f1 = 4;
    ((struct ReplayMenu *)g_gtos_replay_list_menu_us)->count = n;
    ((struct ReplayMenu *)g_gtos_replay_list_menu_us)->visibleCount = n < 4 ? n : 3;
    ((struct ReplayMenu *)g_gtos_replay_list_menu_us)->entries = (struct ListItem *)g_gtos_opt_flags_or_replay_entries;
    scroll_menu_reset_gtos((int)g_gtos_replay_list_menu_us);
    ((struct ReplayMenu *)g_gtos_replay_list_menu_us)->cursor = cursor;
    return scroll_menu_sync_previous_gtos((int)g_gtos_replay_list_menu_us);
}
#endif
