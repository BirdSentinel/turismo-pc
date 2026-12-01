#include <stdio.h>

struct ListItem {
    signed char f0;
    unsigned char f1;
    char pad[6];
};

typedef struct {
    char name[34];
    unsigned short sectors;
    unsigned short car_id;
    unsigned char exec_mode;
    unsigned char f27;
    unsigned char run_mode;
    unsigned char course;
    unsigned short pad2a;
    int time;
    int tail_padding;
} MemcardReplayDirEntry;

typedef struct {
    unsigned char count;
    unsigned char after_count_padding;
    unsigned short used_sectors;
    unsigned short total_sectors;
    unsigned short before_items_padding;
    MemcardReplayDirEntry items[1];
} MemcardReplayDirectory;

extern char g_gtmain_mc_replay_list_menu[];
extern char g_gtmain_mc_replay_list_cursor[];
extern int g_gtmain_mc_replay_list_visible;
extern int g_gtmain_mc_replay_list_items_ptr;
extern struct ListItem *g_gtmain_replay_list_items_ptr;
extern short g_gtmain_replay_need_sectors;
extern int g_gtmain_replay_title_edited_flag;
extern signed char g_gtmain_replay_list_delete_active;
extern int g_gtmain_replay_list_delete_pulse;
extern int g_gtmain_replay_list_normal_select;
extern int g_gtmain_replay_list_dim_slots;
extern char g_gtmain_replay_list_delete_timer[];
extern char *g_gtmain_mc_replay_header_ptr;
extern char *g_gtmain_mc_replay_buf_ptr;

void scroll_menu_reset_gtmain();
int scroll_menu_sync_previous_gtmain();

int mc_build_replay_list(char *buf, int size, int mode, int exec_mode, int course, int run_mode)
{
    int count = 0;
    int i = 0;
    int status = 1;
    int free_sectors;
    int n;
    int selected;
    int visible;
    MemcardReplayDirectory *directory;

    size = (size + 127) & ~127;
    g_gtmain_replay_list_delete_active = 0;
    *(signed char *)&g_gtmain_replay_list_delete_pulse = 0;
    *(signed char *)&g_gtmain_replay_list_dim_slots = 0;
    *(signed char *)&g_gtmain_replay_list_normal_select = 0;
    g_gtmain_replay_list_delete_timer[0] = 0;
    g_gtmain_mc_replay_buf_ptr = buf;
    g_gtmain_mc_replay_header_ptr = buf + 512;
    g_gtmain_replay_list_items_ptr = (struct ListItem *)(buf + 0x1e000);
    g_gtmain_replay_need_sectors = size / 128;

    directory = (MemcardReplayDirectory *)(buf + 512);
    free_sectors = directory->total_sectors - directory->used_sectors;
    n = directory->count;

    for (; i < n; i++) {
        int sectors;

        g_gtmain_replay_list_items_ptr[count].f0 = 8;
        sectors = ((MemcardReplayDirectory *)g_gtmain_mc_replay_header_ptr)->items[i].sectors;
        switch (mode) {
        case 4:
            status = (((MemcardReplayDirectory *)g_gtmain_mc_replay_header_ptr)->items[i].exec_mode != exec_mode) |
                     (((MemcardReplayDirectory *)g_gtmain_mc_replay_header_ptr)->items[i].course != course) |
                     (((MemcardReplayDirectory *)g_gtmain_mc_replay_header_ptr)->items[i].run_mode != run_mode);
            printf(" %d : exec mode %d\n", i, ((MemcardReplayDirectory *)g_gtmain_mc_replay_header_ptr)->items[i].exec_mode);
            printf("      run mode %d\n", ((MemcardReplayDirectory *)g_gtmain_mc_replay_header_ptr)->items[i].run_mode);
            printf("      course %d\n", ((MemcardReplayDirectory *)g_gtmain_mc_replay_header_ptr)->items[i].course);
            break;
        case 1:
        case 2:
        case 3:
            status = 0;
            break;
        case 0:
            if (free_sectors + sectors < g_gtmain_replay_need_sectors) {
                status = 1;
            } else {
                status = 0;
            }
            break;
        }
        g_gtmain_replay_list_items_ptr[count].f1 = status;
        count++;
    }

    selected = count - 1;
    switch (mode) {
    case 0:
        if (count < 64) {
            g_gtmain_replay_list_items_ptr[count].f0 = 8;
            status = 3;
            if (free_sectors >= g_gtmain_replay_need_sectors) {
                status = 2;
            }
            g_gtmain_replay_list_items_ptr[count].f1 = status;
            count++;
            selected++;
        }
        break;
    case 1:
    case 2:
        if (*(signed char *)&g_gtmain_replay_title_edited_flag) {
            g_gtmain_replay_list_items_ptr[count].f0 = 8;
            g_gtmain_replay_list_items_ptr[count].f1 = 5;
            count++;
        }
        selected = count;
        break;
    case 3:
    case 4:
    default:
        selected = 0;
        break;
    }

    g_gtmain_replay_list_items_ptr[count].f0 = 8;
    g_gtmain_replay_list_items_ptr[count].f1 = 4;
    count++;
    g_gtmain_mc_replay_list_menu[0] = count;
    visible = count;
    if (visible >= 4) {
        visible = 3;
    }
    *(signed char *)&g_gtmain_mc_replay_list_visible = visible;
    g_gtmain_mc_replay_list_items_ptr = (int)g_gtmain_replay_list_items_ptr;
    scroll_menu_reset_gtmain(g_gtmain_mc_replay_list_menu);
    g_gtmain_mc_replay_list_cursor[0] = selected;
    return scroll_menu_sync_previous_gtmain(g_gtmain_mc_replay_list_menu);
}
