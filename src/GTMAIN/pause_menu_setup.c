#include "pause_menu.h"
#if defined(VERSION_US) || defined(VERSION_EU)
extern signed char g_gtmain_us_pad1_unplug_frames;
extern signed char g_gtmain_us_pad2_unplug_frames;
extern char *g_gtmain_us_pause_label_table[8];
#else
extern char k_gtmain_pause_game_end_label[];
extern char k_gtmain_pause_continue_label[];
#endif
extern unsigned char g_gtmain_pause_active;
int crt_strlen();

extern struct MenuBox g_gtmain_pause_menu_box;

#if defined(VERSION_US) || defined(VERSION_EU)
unsigned char g_gtmain_default_pause_items[] = { 1, 3, 0 };
#ifdef VERSION_EU
signed char g_gtmain_eu_pad1_unplug_frames = 0;
signed char g_gtmain_eu_pad2_unplug_frames = 0;
#else
signed char g_gtmain_us_pad1_unplug_frames = 0;
signed char g_gtmain_us_pad2_unplug_frames = 0;
#endif
#else
char *g_gtmain_default_pause_items[] = { k_gtmain_pause_continue_label, k_gtmain_pause_game_end_label, 0 };
#endif
char g_gtmain_pause_selected_idx = 0;
char g_gtmain_pause_item_count = 0;
char g_gtmain_pause_blink_frame = 0;
#if defined(VERSION_US) || defined(VERSION_EU)
unsigned char *g_gtmain_pause_active_list_ptr = g_gtmain_default_pause_items;
extern char g_gtmain_str_pause_continue[];
extern char g_gtmain_str_pause_pit_in[];
#ifdef VERSION_EU
#define MODE3_TEXT (g_gtmain_str_pause_ghost - 0x10)
#else
extern char g_gtmain_str_pause_exit[];
#define MODE3_TEXT g_gtmain_str_pause_exit
#endif
extern char g_gtmain_str_pause_start_qualify[];
extern char g_gtmain_str_pause_start_finals[];
extern char g_gtmain_str_pause_skip_qualify[];
extern char g_gtmain_str_pause_ghost[];
char *g_gtmain_us_pause_label_table[8] = {
    0, (void *)&g_gtmain_str_pause_continue, (void *)&g_gtmain_str_pause_pit_in, MODE3_TEXT,
    (void *)&g_gtmain_str_pause_start_qualify, (void *)&g_gtmain_str_pause_start_finals, (void *)&g_gtmain_str_pause_skip_qualify, (void *)&g_gtmain_str_pause_ghost,
};


#ifdef VERSION_EU
asm("\t.globl g_gtmain_eu_pause_selected_idx\ng_gtmain_eu_pause_selected_idx = g_gtmain_pause_selected_idx\n"
    "\t.globl g_gtmain_eu_pause_item_count\ng_gtmain_eu_pause_item_count = g_gtmain_pause_item_count\n"
    "\t.globl g_gtmain_eu_pause_blink_frame\ng_gtmain_eu_pause_blink_frame = g_gtmain_pause_blink_frame\n"
    "\t.globl g_gtmain_eu_pause_active_list\ng_gtmain_eu_pause_active_list = g_gtmain_pause_active_list_ptr\n"
    "\t.globl g_gtmain_eu_pause_label_table\ng_gtmain_eu_pause_label_table = g_gtmain_us_pause_label_table\n");
#endif

#ifdef VERSION_US
extern signed char g_gtmain_us_pad1_unplug_frames, g_gtmain_us_pad2_unplug_frames;
extern int g_gtmain_us_replay_flag;
extern char g_gtmain_us_pause_active;
extern int g_gtmain_us_active_event_kind;
int pad_connected(int);

int pause_check_pads_us(void)
{
    if (g_gtmain_us_replay_flag == 1) {
        g_gtmain_us_pad1_unplug_frames = 0;
        g_gtmain_us_pad2_unplug_frames = 0;
        return 1;
    }
    if (pad_connected(0) == 0) {
        if (++g_gtmain_us_pad1_unplug_frames >= 3) {
            g_gtmain_us_pad1_unplug_frames = 3;
            g_gtmain_us_pause_active = 1;
            return 0;
        }
    } else {
        g_gtmain_us_pad1_unplug_frames = 0;
    }
    if (*(unsigned char *)&g_gtmain_us_active_event_kind == 2) {
        if (pad_connected(1) == 0) {
            if (++g_gtmain_us_pad2_unplug_frames >= 3) {
                g_gtmain_us_pad2_unplug_frames = 3;
                g_gtmain_us_pause_active = 1;
                return 0;
            }
        } else {
            g_gtmain_us_pad2_unplug_frames = 0;
        }
    }
    return 1;
}
#endif

#ifdef VERSION_EU
extern signed char g_gtmain_eu_pad1_unplug_frames, g_gtmain_eu_pad2_unplug_frames;
extern int g_gtmain_eu_replay_flag;
extern char g_gtmain_eu_pause_active;
extern int g_gtmain_eu_active_event_kind;
int pad_connected(int);

int pause_check_pads_eu(void)
{
    if (g_gtmain_eu_replay_flag == 1) {
        g_gtmain_eu_pad1_unplug_frames = 0;
        g_gtmain_eu_pad2_unplug_frames = 0;
        return 1;
    }
    if (!pad_connected(0)) {
        if (++g_gtmain_eu_pad1_unplug_frames >= 3) {
            g_gtmain_eu_pad1_unplug_frames = 3;
            g_gtmain_eu_pause_active = 1;
            return 0;
        }
    } else {
        g_gtmain_eu_pad1_unplug_frames = 0;
    }
    if (*(unsigned char *)&g_gtmain_eu_active_event_kind != 2) {
        return 1;
    }
    if (!pad_connected(1)) {
        if (++g_gtmain_eu_pad2_unplug_frames < 3) {
            return 1;
        }
        g_gtmain_eu_pad2_unplug_frames = 3;
        g_gtmain_eu_pause_active = 1;
        return 0;
    }
    g_gtmain_eu_pad2_unplug_frames = 0;
    return 1;
}
#endif

void set_pause_menu_items(unsigned char *table)
#else
char **g_gtmain_pause_active_list_ptr = g_gtmain_default_pause_items;

void set_pause_menu_items(char **table)
#endif
{
    if (table == 0) {
        table = g_gtmain_default_pause_items;
    }
    g_gtmain_pause_active_list_ptr = table;
}

#ifndef VERSION_EU
void init_pause_menu(void)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    int item;
#else
    char *item;
#endif
    int max;
    int count;
    int len;

#if defined(VERSION_US) || defined(VERSION_EU)
    max = 0;
    g_gtmain_pause_active = 0;
    g_gtmain_us_pad1_unplug_frames = 0;
    g_gtmain_us_pad2_unplug_frames = 0;
    g_gtmain_pause_selected_idx = 0;
    count = 0;
    item = g_gtmain_pause_active_list_ptr[0];
#else
    item = g_gtmain_pause_active_list_ptr[0];
    max = 0;
    g_gtmain_pause_active = 0;
    g_gtmain_pause_selected_idx = 0;
    count = 0;
#endif
    while (item != 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        len = crt_strlen(g_gtmain_us_pause_label_table[item]);
#else
        len = crt_strlen(item);
#endif
        if (max < len) {
            max = len - 1;
        }
        count++;
        item = g_gtmain_pause_active_list_ptr[count];
    }
    g_gtmain_pause_menu_box.w = max * 9 + 4;
    g_gtmain_pause_menu_box.h = count * 10 + 4;
    g_gtmain_pause_menu_box.x = (320 - g_gtmain_pause_menu_box.w) >> 1;
    g_gtmain_pause_item_count = count;
    g_gtmain_pause_menu_box.y = (240 - g_gtmain_pause_menu_box.h) >> 1;
}
#endif
