/* Replay directory: inserts a replay at one slot, chaining free blocks for its data. */
#include "replay_file.h"

void replay_dir_set_entry(char *, int, int, int, char *, int, int, int, int, int, int, int);
int replay_fat_find_free(char *, int);
int printf();
void replay_copy_out(char *);
int calc_edc(char *, int);

void replay_dir_insert(char *card_buf, int size, char *name, int p_slot, int car_id, int course, int run_mode,
                       int time, int exec_mode, int mode_detail)
{
    register int rounded __asm__("$5");
    register int slot __asm__("$21") = p_slot;
    ReplayDir *dir = &((ReplayFileHeader *)card_buf)->dir;
    register int blocks __asm__("$22");
    register int i __asm__("$16");
    int first, cur, rem;

    rounded = size + 127;
    rounded &= -128;
    __asm__("" : "=r"(rounded) : "0"(rounded));
    if (rounded < 0) rounded += 127;
    i = dir->count;
    blocks = rounded >> 7;
    {
        register int prev __asm__("$5");
        if (i <= slot) {
            goto loop_done;
        }
        prev = i;
    do {
        i = prev - 1;
        replay_dir_set_entry(card_buf, prev, dir->entries[i].first_block, dir->entries[i].blocks,
                             dir->entries[prev - 1].name, dir->entries[i].car_id, dir->entries[i].run_mode,
                             dir->entries[i].course, dir->entries[i].time, dir->entries[i].exec_mode,
                             dir->entries[i].mode_detail, dir->entries[i].edc);
        prev = i;
        __asm__("" : "=r"(prev) : "0"(prev));
    } while (prev > slot);
    loop_done:;
    }
    first = replay_fat_find_free(card_buf, 0);
    cur = first;
    rem = blocks;
    if (blocks > 0) {
        do {
            int next = replay_fat_find_free(card_buf, cur + 1);
            printf("next found %d\n", next);
            if (rem == 1) {
                dir->fat[cur] = -1;
            } else {
                dir->fat[cur] = next;
            }
            cur = next;
            rem--;
        } while (rem > 0);
    }
    replay_dir_set_entry(card_buf, slot, first, blocks, name, car_id, run_mode, course, time, exec_mode,
                         mode_detail, 0);
    dir->count += 1;
    dir->used_blocks += blocks;
    replay_copy_out(card_buf + sizeof(ReplayFileHeader));
    {
        int edc = calc_edc(card_buf + sizeof(ReplayFileHeader), blocks << 7);
        dir->entries[slot].edc = edc;
    }
}
