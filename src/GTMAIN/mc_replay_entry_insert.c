/* Inserts a replay of size bytes into the memory-card replay directory at idx: shifts the later
 * entries up, chains free blocks for it, saves the replay and stores its EDC checksum. */
extern void save_replay_buffer();
extern int mc_replay_find_free_block();
extern void mc_replay_entry_set();
extern int compute_edc_checksum();
extern int printf();
/* Directory entry i as seen from dir + i * 52, 8 bytes (the directory head) before it:
 * its 32-byte name precedes these fields. */
struct ReplayDirSlot {
    char before_blocks_padding[40];
    unsigned short first_block;
    unsigned short block_count;
    unsigned short car_id;
    unsigned char exec_mode;
    unsigned char mode_detail;
    unsigned char run_mode;
    unsigned char course;
    short before_time_padding;
    int time;
    int checksum;
};
void mc_replay_entry_insert(char *card_buf, int size, char *name, int p_idx, int car_id, int course, int run_mode, int time, int exec_mode, int mode_detail)
{
    register int sz __asm__("$5");
    register int idx __asm__("$21") = p_idx;
    char *dir = card_buf + 512;
    register int blocks __asm__("$22");
    register int i __asm__("$16");
    int first, cur, rem;

    sz = size + 127;
    sz &= -128;
    __asm__("" : "=r"(sz) : "0"(sz));
    if (sz < 0) sz += 127;
    i = *(unsigned char *)(card_buf + 512);
    blocks = sz >> 7;
    {
        register int prev __asm__("$5");
        if (i <= idx) {
            goto loop_done;
        }
        prev = i;
    do {
        i = prev - 1;
        {
            struct ReplayDirSlot *e = (struct ReplayDirSlot *)(dir + i * 52);
            mc_replay_entry_set(card_buf, prev, e->first_block, e->block_count, dir + (prev * 52 - 44), e->car_id, e->run_mode, e->course, e->time, e->exec_mode, e->mode_detail, e->checksum);
        }
        prev = i;
        __asm__("" : "=r"(prev) : "0"(prev));
    } while (prev > idx);
    loop_done:;
    }
    first = mc_replay_find_free_block(card_buf, 0);
    cur = first;
    rem = blocks;
    if (blocks > 0) {
        do {
            int next = mc_replay_find_free_block(card_buf, cur + 1);
            printf("next found %d\n", next);
            if (rem == 1) {
                *(short *)(dir + cur * 2 + 3336) = -1;
            } else {
                *(short *)(dir + cur * 2 + 3336) = next;
            }
            cur = next;
            rem--;
        } while (rem > 0);
    }
    mc_replay_entry_set(card_buf, idx, first, blocks, name, car_id, run_mode, course, time, exec_mode, mode_detail, 0);
    *(unsigned char *)dir += 1;
    *(unsigned short *)(dir + 2) += blocks;
    save_replay_buffer(card_buf + 6016);
    {
        int sum = compute_edc_checksum(card_buf + 6016, blocks << 7);
        int off = idx * 52;
        __asm__("addu %0, %1, %0" : "=r"(off) : "r"(dir), "0"(off));
        *(int *)(off + 56) = sum;
    }
}
