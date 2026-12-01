#include <sys/types.h>
#include <stdio.h>
#include <string.h>

extern char *g_gtmain_menu_runner_ptr;
struct GTScreenDescriptor;
extern struct GTScreenDescriptor tuning_screen;
extern char g_gtmain_mc_replay_block_map[];
extern char g_gtmain_mc_replay_contents_buf[];
extern char g_gtmain_menu_work_area[];

void load_replay_buffer();
int mc_replay_get_block(char *, int, int);
int menu_stack_push(int);
void menu_play_sfx_gtmain(int);
void kanji_enable(void);
void menu_bgm_poll(void);
int mc_replay_select_input();
unsigned int compute_edc_checksum(unsigned char *, unsigned int);

struct SaveEntry4D {
    char name_and_first_block[34];
    unsigned short blocks;
    char metadata_before_edc[12];
    int edc;
};

struct CardContents4D {
    char header[8];
    struct SaveEntry4D entries[64];
    char fat_and_header_tail[2168];
    char blocks[1024][128];
};

#if defined(VERSION_US)
#elif defined(VERSION_EU)
#else
#endif
int demo_replay_input(void)
{
    char *p = g_gtmain_menu_runner_ptr;
    struct CardContents4D *card;
    int result;
    int sound;
    int slot;
    int i;
    char *dest;
    char *data;
    int size;
    int edc;

    menu_bgm_poll();
    result = 0;
    if (p[0] != 0) {
            kanji_enable();
            card = (struct CardContents4D *)g_gtmain_mc_replay_contents_buf;
            slot = mc_replay_select_input(p + 2, (char *)card - 512);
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
                menu_play_sfx_gtmain(sound);
                goto done;
            default:
                menu_play_sfx_gtmain(5);
                i = 0;
                dest = g_gtmain_menu_work_area;
                for (;;) {
                    int block = mc_replay_get_block(g_gtmain_mc_replay_block_map, slot, i);
                    printf("%d ", block);
                    result = block;
                    if (result < 0)
                        break;
                    memcpy(dest, card->blocks[result], 128);
                    dest += 128;
                    ++i;
                }
                size = card->entries[slot].blocks * 128;
                edc = card->entries[slot].edc;
                data = g_gtmain_menu_work_area;
                if (edc != (int)compute_edc_checksum((unsigned char *)data, (unsigned int)size)) {
                    printf("    edc error.\n");
                    return 0;
                }
                load_replay_buffer(data, size);
                menu_stack_push((int)&tuning_screen);
                return 3;
            }
    }
    done:
    return result;
}
