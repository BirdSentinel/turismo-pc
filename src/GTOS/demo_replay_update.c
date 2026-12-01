/* Demo replay screen: picks a replay from the card's replay file, gathers its
   blocks into the save area, checks its EDC and starts it. */
#include <sys/types.h>
#include <stdio.h>
#include <string.h>
#include "replay_file.h"

extern char *g_gtos_active_menu_ctx;
extern void *k_gtos_replay_launch_screen_desc[];
extern char g_gtos_arcade_archive_buf[];
extern ReplayDir g_gtos_demo_replay_dir;
extern char g_gtos_mc_save_area[];

void load_as_replay();
int replay_fat_nth_sector(char *, int, int);
int menu_push_screen(int);
void menu_play_sfx(int);
void kanji_cache_enable(void);
void shell_xa_poll(void);
#ifdef VERSION_US
#define replay_load_list_input replay_load_list_input_us
#elif defined(VERSION_EU)
#define replay_load_list_input replay_load_list_input_eu
#endif
int replay_load_list_input();
int calc_edc(char *, int);

static int demo_replay_update(void)
{
    char *menu = g_gtos_active_menu_ctx;
    ReplayDir *dir;
    int result;
    int sound;
    int slot;
    int i;
    char *dest;
    char *data;
    int size;
    int edc;

    shell_xa_poll();
    result = 0;
    if (menu[0] != 0) {
            kanji_cache_enable();
            dir = &g_gtos_demo_replay_dir;
            slot = replay_load_list_input(menu + 2, (char *)dir - 0x200);
            switch (slot) {
            case -1:
                break;
            case -2:
                sound = 2;
                goto notify;
            case 64:
                sound = 4;
        notify:
                result = 1;
                menu_play_sfx(sound);
                goto done;
            default:
                menu_play_sfx(5);
                i = 0;
                dest = g_gtos_mc_save_area;
                for (;;) {
                    int block = replay_fat_nth_sector(g_gtos_arcade_archive_buf, slot, i);
                    printf("%d ", block);
                    result = block;
                    if (result < 0)
                        break;
                    memcpy(dest, (char *)dir - 0x200 + sizeof(ReplayFileHeader) + result * 128, 128);
                    dest += 128;
                    ++i;
                }
                size = dir->entries[slot].blocks * 128;
                edc = dir->entries[slot].edc;
                data = g_gtos_mc_save_area;
                if (edc != calc_edc(data, size)) {
                    printf("    edc error.\n");
                    return 0;
                }
                load_as_replay(data, size);
                menu_push_screen((int)k_gtos_replay_launch_screen_desc);
                return 3;
            }
    }
    done:
    return result;
}

extern int demo_replay_draw(int, int, int, int, int);
extern int demo_replay_enter(void);
extern char g_demo_title_str[];

void *k_gtos_demo_replay_screen_desc[7] = {
    (void *)0x200,
    (void *)g_demo_title_str,
    (void *)demo_replay_update,
    (void *)demo_replay_draw,
    (void *)demo_replay_enter,
    (void *)demo_replay_enter,
    (void *)0x13,
};
